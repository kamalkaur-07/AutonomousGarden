# System block diagram

Renders in VS Code with the Markdown Mermaid extension, and on GitHub.

```mermaid
flowchart LR
    SOLAR["Solar panel<br/>5 V, 5 W"] --> CHG["TP4056<br/>charger"]
    CHG --> BAT["LiPo<br/>3.7 V 3000 mAh"]
    BAT --> REG["MCP1700<br/>3.3 V regulator"]
    REG --> MCU["ESP32<br/>LILYGO T-Display"]

    BAT --> DIV["Resistor divider"]
    DIV -- "GPIO 36" --> MCU

    MCU -- "GPIO 25 (power gate)" --> SENS["Capacitive soil sensors x2"]
    SENS -- "GPIO 32, 33" --> MCU

    MCU -- "GPIO 26, 27" --> FET["MOSFET switches x2"]
    BAT --> FET
    FET --> PUMP["Pumps x2"]

    MCU --> LCD["On-board display"]
```

## Design decisions

| Decision | Reason |
| --- | --- |
| Deep sleep between checks | Lets the system run continuously on a small battery and panel |
| Power-gate the soil sensors | Reduces corrosion of the sensor traces and saves battery |
| MOSFET between GPIO and pump | The GPIO cannot supply pump current |
| LiPo + TP4056 instead of AA cells | Flat, rechargeable, simpler charging from solar |
| Daily pump-time cap per zone | A bad sensor reading cannot flood the bed |
| Pump time saved before pumping | A brownout cannot erase the cap |
| Median of 9 sensor samples | One noisy reading does not trigger watering |

## Open design items

See [`../docs/open-questions.md`](../docs/open-questions.md).
