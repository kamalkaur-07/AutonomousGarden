// Autonomous solar garden controller
// ESP32 (LILYGO T-Display), 2 plant zones.
// Each wake up: read the soil, water if it's dry, show it on screen, go back to sleep.

#include <TFT_eSPI.h>
#include <Preferences.h>     // saves stuff to flash so a reset doesn't erase it
#include <sys/time.h>
#include "driver/gpio.h"
#include "esp_sleep.h"

// ---- settings ----
#define DEMO_MODE 1          // 1 = time runs 60x faster so I'm not waiting forever
#define SHOW_ON_TIMER_WAKE 1 // 0 = screen only turns on for a reset or button press (saves power)
#define USB_TEST 0           // set to 1 ONLY when on USB with no battery, skips the battery check

// ---- pins ----
#define ZONES 2
const uint8_t SOIL_PIN[ZONES] = {32, 33};
const uint8_t PUMP_PIN[ZONES] = {26, 27};
#define PIN_SENSOR_PWR 25    // turns the soil sensors on and off
#define PIN_BAT_ADC    36    // battery voltage, through a divider
#define BAT_DIV_RATIO  2.0f
#define PIN_BTN_R      35    // right button on the board
#define PIN_BL          4    // screen backlight

// Raw readings in dry air and in water. Placeholders until I can calibrate real sensors.
int calDry[ZONES] = {3000, 3000};
int calWet[ZONES] = {1300, 1300};

// ---- watering rules ----
const int      MOIST_ON_PCT   = 35;         // start watering below this
const int      MOIST_OFF_PCT  = 55;         // stop once it gets up to this
const uint32_t PULSE_MS       = 5000;       // one pump burst
const uint32_t SOAK_SLEEP_S   = 5 * 60;     // let the water sink in before checking again
const uint32_t MAX_PUMP_MS_PER_DAY = 60000; // per zone, so a bad sensor can't flood anything

// ---- timing and power ----
const uint32_t SLEEP_S          = 30 * 60;  // normal gap between checks
const uint32_t DAY_S            = 86400;
const uint16_t BAT_LOCKOUT_MV   = 3600;     // below this: no pumping, no screen
const uint32_t SENSOR_SETTLE_MS = 200;

#if DEMO_MODE
  const uint32_t TIME_SCALE = 60;
#else
  const uint32_t TIME_SCALE = 1;
#endif

TFT_eSPI tft = TFT_eSPI();
Preferences prefs;
bool displayOn = false;

// RTC memory survives deep sleep (but not a reset)
RTC_DATA_ATTR uint32_t dayStartS = 0;       // when the current "day" started
RTC_DATA_ATTR uint32_t nextCheckS = 0;      // when the next watering check is due
RTC_DATA_ATTR uint32_t pumpMsToday[ZONES];
RTC_DATA_ATTR bool     watering[ZONES];
RTC_DATA_ATTR bool     pumpedLastCheck[ZONES];

// fresh every wake up
int   raw[ZONES];
float pct[ZONES];
bool  fault[ZONES];
bool  batOK = true;
int   batMv = 0;
uint32_t sleepPlanS = 0;

// ---- helpers ----

// The ESP32 clock keeps counting during deep sleep, so this tells me how much time really passed
uint32_t nowS() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (uint32_t)tv.tv_sec;
}

// save today's pump time to flash. returns false if the write failed
bool savePumpTime() {
  return prefs.putBytes("used", pumpMsToday, sizeof pumpMsToday) == sizeof pumpMsToday;
}

void loadPumpTime() {
  if (prefs.getBytesLength("used") == sizeof pumpMsToday)
    prefs.getBytes("used", pumpMsToday, sizeof pumpMsToday);
  else
    for (int z = 0; z < ZONES; z++) pumpMsToday[z] = 0;   // first ever boot
}

// no room left today for another pulse
bool outOfBudget(int z) { return pumpMsToday[z] + PULSE_MS > MAX_PUMP_MS_PER_DAY; }

int batteryMv() { return (int)(analogReadMilliVolts(PIN_BAT_ADC) * BAT_DIV_RATIO); }

// take 9 readings and use the middle one, so one weird spike doesn't matter
int readMedian(uint8_t pin) {
  int s[9];
  for (int i = 0; i < 9; i++) { s[i] = analogRead(pin); delay(4); }
  for (int i = 1; i < 9; i++) {             // insertion sort
    int k = s[i], j = i - 1;
    while (j >= 0 && s[j] > k) { s[j + 1] = s[j]; j--; }
    s[j + 1] = k;
  }
  return s[4];
}

// turn raw readings into 0-100% moisture
void computePct() {
  for (int z = 0; z < ZONES; z++) {
    fault[z] = (raw[z] < 150 || raw[z] > 4000);   // probably unplugged or shorted
    int span = calDry[z] - calWet[z];
    if (span < 100) span = 100;                   // avoids dividing by ~0 with bad calibration
    float p = (float)(calDry[z] - raw[z]) * 100.0f / span;
    pct[z] = constrain(p, 0.0f, 100.0f);
  }
}

// sensors are only powered while I'm reading them, to save battery
void readAllSensors() {
  digitalWrite(PIN_SENSOR_PWR, HIGH);
  delay(SENSOR_SETTLE_MS);
  for (int z = 0; z < ZONES; z++) raw[z] = readMedian(SOIL_PIN[z]);
  digitalWrite(PIN_SENSOR_PWR, LOW);
  computePct();
}

void pulsePump(int z, uint32_t ms) {
  digitalWrite(PUMP_PIN[z], HIGH);
  delay(ms);
  digitalWrite(PUMP_PIN[z], LOW);
}

// ---- deciding when to water ----
void runControl() {
  for (int z = 0; z < ZONES; z++) {
    pumpedLastCheck[z] = false;

    // never pump on bad data
    if (fault[z]) {
      watering[z] = false;
      continue;
    }

    // two thresholds so the pump doesn't flip on and off around one number
    if (pct[z] < MOIST_ON_PCT)
      watering[z] = true;
    if (pct[z] >= MOIST_OFF_PCT)
      watering[z] = false;

    if (watering[z] && batOK && !outOfBudget(z)) {
      // count it BEFORE pumping. if the pump browns out the board, it's already saved
      pumpMsToday[z] += PULSE_MS;
      if (!savePumpTime()) continue;          // can't save it, so don't pump
      pulsePump(z, PULSE_MS);
      pumpedLastCheck[z] = true;
    }
  }
}

// how long until the next check
uint32_t computeSleepS() {
  uint32_t s = SLEEP_S;
  for (int z = 0; z < ZONES; z++)
    if (watering[z] && !fault[z] && !outOfBudget(z)) s = SOAK_SLEEP_S;  // mid watering, check sooner
  if (!batOK) s = SLEEP_S;                                              // low battery, wake less
  s /= TIME_SCALE;
  return max(s, (uint32_t)5);
}

// ---- screen ----
void displayInit() {
  tft.init();
  tft.setRotation(1);                       // 240 x 135 landscape
  tft.fillScreen(TFT_BLACK);
  digitalWrite(PIN_BL, HIGH);
  displayOn = true;
}

uint16_t moistColor(float p) {
  if (p < MOIST_ON_PCT) return TFT_RED;
  if (p < MOIST_OFF_PCT) return TFT_YELLOW;
  return TFT_GREEN;
}

const char* zoneStatus(int z) {
  if (fault[z]) return "SENSOR ERR";
  if (!batOK && watering[z]) return "LOW BATT";
  if (pumpedLastCheck[z]) return "SOAKING";
  if (watering[z] && outOfBudget(z)) return "DAILY CAP";
  if (watering[z]) return "NEEDS WATER";
  return "OK";
}

// moisture bar with tick marks at the on and off thresholds
void drawBar(int x, int y, int w, int h, int p, uint16_t col) {
  tft.drawRoundRect(x, y, w, h, 3, TFT_DARKGREY);
  tft.fillRoundRect(x + 2, y + 2, (w - 4) * p / 100, h - 4, 2, col);
  int xOn  = x + 2 + (w - 4) * MOIST_ON_PCT / 100;
  int xOff = x + 2 + (w - 4) * MOIST_OFF_PCT / 100;
  tft.drawFastVLine(xOn,  y - 2, h + 4, TFT_WHITE);
  tft.drawFastVLine(xOff, y - 2, h + 4, TFT_CYAN);
}

void drawDashboard() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString("AUTO GARDEN", 4, 2, 2);

  // battery voltage in the top right
  char b[24];
  if (USB_TEST) snprintf(b, sizeof b, "USB");
  else snprintf(b, sizeof b, "%.2fV", batMv / 1000.0);
  tft.setTextColor(batOK ? TFT_WHITE : TFT_RED, TFT_BLACK);
  tft.setTextDatum(TR_DATUM);
  tft.drawString(b, 236, 2, 2);
  tft.setTextDatum(TL_DATUM);

  // one row per zone
  for (int z = 0; z < ZONES; z++) {
    int y = 22 + z * 42;
    tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    tft.drawString("Z" + String(z + 1), 4, y, 2);
    tft.setTextColor(fault[z] ? TFT_RED : moistColor(pct[z]), TFT_BLACK);
    if (fault[z]) snprintf(b, sizeof b, "--");
    else snprintf(b, sizeof b, "%d%%", (int)pct[z]);
    tft.drawString(b, 4, y + 16, 4);
    drawBar(70, y + 4, 166, 16, fault[z] ? 0 : (int)pct[z], moistColor(pct[z]));
    tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    tft.drawString(zoneStatus(z), 70, y + 24, 2);
  }

  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  if (sleepPlanS >= 120) snprintf(b, sizeof b, "next check %lum", (unsigned long)(sleepPlanS / 60));
  else snprintf(b, sizeof b, "next check %lus", (unsigned long)sleepPlanS);
  tft.drawString(b, 4, 116, 2);
}

// ---- sleep ----
void goToSleep(uint32_t s) {
  // hold the outputs low so nothing turns on by itself while asleep
  for (int z = 0; z < ZONES; z++) {
    digitalWrite(PUMP_PIN[z], LOW);
    gpio_hold_en((gpio_num_t)PUMP_PIN[z]);
  }
  digitalWrite(PIN_SENSOR_PWR, LOW);
  gpio_hold_en((gpio_num_t)PIN_SENSOR_PWR);
  if (displayOn) { tft.writecommand(TFT_DISPOFF); tft.writecommand(TFT_SLPIN); }
  digitalWrite(PIN_BL, LOW);
  gpio_hold_en((gpio_num_t)PIN_BL);
  gpio_deep_sleep_hold_en();

  esp_sleep_enable_timer_wakeup((uint64_t)s * 1000000ULL);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_35, 0);   // right button also wakes it
  Serial.printf("sleep %lus\n", (unsigned long)s);
  Serial.flush();
  esp_deep_sleep_start();
}

// everything happens in setup() because waking from deep sleep restarts the program
void setup() {
  // 1) pumps and sensors off before doing anything else
  for (int z = 0; z < ZONES; z++) {
    gpio_hold_dis((gpio_num_t)PUMP_PIN[z]);
    pinMode(PUMP_PIN[z], OUTPUT);
    digitalWrite(PUMP_PIN[z], LOW);
  }
  gpio_hold_dis((gpio_num_t)PIN_SENSOR_PWR);
  pinMode(PIN_SENSOR_PWR, OUTPUT);
  digitalWrite(PIN_SENSOR_PWR, LOW);
  gpio_hold_dis((gpio_num_t)PIN_BL);
  pinMode(PIN_BL, OUTPUT);
  digitalWrite(PIN_BL, LOW);
  pinMode(PIN_BTN_R, INPUT);

  Serial.begin(115200);
  prefs.begin("garden", false);

  // 2) why did we wake up?
  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  bool coldBoot = (cause == ESP_SLEEP_WAKEUP_UNDEFINED);   // power on or reset
  uint32_t now = nowS();

  if (coldBoot) {
    // keep today's pump time from before the reset. I don't know how long we were off,
    // so start a full new day to be safe
    loadPumpTime();
    dayStartS = now;
    for (int z = 0; z < ZONES; z++) { watering[z] = false; pumpedLastCheck[z] = false; }
  } else if (now - dayStartS >= DAY_S / TIME_SCALE) {
    // new day, reset the limit
    dayStartS = now;
    for (int z = 0; z < ZONES; z++) pumpMsToday[z] = 0;
    savePumpTime();
  }

  // 3) battery and soil
  analogReadResolution(12);
  for (int z = 0; z < ZONES; z++) analogSetPinAttenuation(SOIL_PIN[z], ADC_11db);
  batMv = batteryMv();
  batOK = USB_TEST || (batMv >= BAT_LOCKOUT_MV);
  readAllSensors();

  // 4) only water when a check is actually due. pressing the button early just shows
  //    the screen, and after a reset it waits one soak period first
  bool checkDue = !coldBoot && (cause == ESP_SLEEP_WAKEUP_TIMER || now >= nextCheckS);
  if (checkDue) {
    runControl();
    sleepPlanS = computeSleepS();
  } else if (coldBoot) {
    sleepPlanS = max(SOAK_SLEEP_S / TIME_SCALE, (uint32_t)5);
  } else {
    sleepPlanS = nextCheckS - now;            // finish the sleep we interrupted
  }

  Serial.printf("bat=%dmV  Z1 raw=%d %.0f%% | Z2 raw=%d %.0f%% | water=%d/%d pumpMs=%lu/%lu\n",
                batMv, raw[0], pct[0], raw[1], pct[1],
                watering[0], watering[1], (unsigned long)pumpMsToday[0], (unsigned long)pumpMsToday[1]);

  // 5) screen
  bool manual = coldBoot || cause == ESP_SLEEP_WAKEUP_EXT0;
  if (batOK && (manual || SHOW_ON_TIMER_WAKE)) {
    displayInit();
    drawDashboard();
    delay(manual ? 10000 : 3000);             // stays on longer if a person is looking
  }

  // 6) back to sleep
  if (checkDue || coldBoot) nextCheckS = nowS() + sleepPlanS;
  uint32_t t = nowS();
  goToSleep(nextCheckS > t ? nextCheckS - t : 1);
}

void loop() {}   // never runs
