# Open questions

Things noticed while reorganizing the repo from the code and the project notes. Treat each as "verify", not as a confirmed bug.

## Electrical

| # | Question | Why it matters |
| --- | --- | --- |
| 1 | **MOSFET:** the plan lists an IRF520 module. The IRF520 is not a logic-level part and normally wants far more than 3.3 V on the gate. | It may not switch the pump fully on from a 3.3 V GPIO, and could run hot. The README already says to choose a logic-level MOSFET. |
| 2 | **Battery divider ratio:** the firmware uses `BAT_DIV_RATIO 2.0`, but the Fritzing drawing shows 27 kOhm and 100 kOhm. Those do not give a 2:1 divider. | Battery voltage readings (and the 3.6 V lockout) would be wrong. Recompute the ratio from the real resistors and measure it. |
| 3 | **Divider current:** a divider across the battery draws current all the time, even in deep sleep. | It counts against the sleep budget. Consider larger values, or switching it with a GPIO. |
| 4 | **Regulator rating:** check the MCP1700's output current limit against measured peaks from the board, display backlight and sensors. | A regulator that is undersized causes brownouts when loads switch on. |
| 5 | **Pump supply voltage:** the Fritzing drawing includes a 3.7 V to 5 V booster, but pump voltage is not stated elsewhere. | Decide whether the pump runs from the battery directly or from a boosted rail, and size the MOSFET accordingly. |
| 6 | **Flyback diodes:** needed across each pump. Not yet on the BOM beyond a placeholder row. | Protects the MOSFET and board from inductive spikes. |
| 7 | **Battery protection:** does the TP4056 module include over-discharge and short-circuit protection for the LiPo? | The firmware lockout at 3.6 V is software only. |

## Project

| # | Question |
| --- | --- |
| 8 | ~~Which plant is the trial using?~~ Resolved: marigold (switched from dahlia/zinnia because it grows faster). Remove any leftover zinnia/dahlia entries from the older BOM. |
| 9 | The experimental plan mentions a 9 V version of the circuit, but the revised design is LiPo-based. Is the 9 V version dropped? |
| 10 | Where will the garden go, and who approves the site? (Presentation is still in progress.) |
| 11 | Is rainwater harvesting legal here? |
| 12 | Where will the frame be stored, and can it live outside once built? |

## Firmware

| # | Question |
| --- | --- |
| 13 | `DEMO_MODE` is on by default. Add a note or compile-time check so it cannot ship on by accident. |
| 14 | The pump runs in a blocking `delay()` for 5 s. That is fine now, but think about it if the loop ever has to do other work. |
| 15 | Add voltage reporting over serial, as the test plan suggests, to log battery behaviour during the 4-week trial. |
