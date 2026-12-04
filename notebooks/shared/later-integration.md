# Later integration observations

**Compiled:** December 4, 2026. **Session dates:** Not independently established for every observation. These are shared conversation reports after the November 29 reconstruction, not contemporaneous individual entries. Operators and exact measurements should be confirmed before attribution.

## External buttons and OLED integration

**Objective:** Operate the controller without a PC.

**Reported observations:** The user reported that the button voltage dropped to zero when pressed, that a physical MODE press appeared in Serial Monitor but the OLED did not update, and that the OLED and buttons worked only when connected to the computer and Serial Monitor. These reports do not establish a final repair or root cause.

**Next test:** Verify J1 input, J5 supply and I2C signals, J6 input states, startup logs and normal RESET behavior with J4 disconnected. Record the controller state and OLED output for each button.

**Evidence:** User-supplied PCB layout, assembled controller, and physical button assembly photographs (capture dates unconfirmed).

![PCB layout](../../evidence/photos/pcb-layout.jpeg)

![Controller PCB](../../evidence/photos/controller-pcb.jpeg)

![External button assembly](../../evidence/photos/button-assembly.jpeg)

## Shared target power supply planning

**Objective:** Power all three target PCBs from a portable 5 V source.

**Reported design question:** The team considered a Promate Blade-10 power bank for all three target PCBs and asked whether a USB-C 5 V breakout was needed.

**Planned approach:** Verify 5 V output and distribute power and ground in parallel to the three J1 inputs. No completed power-bank endurance or voltage-drop measurements were supplied in this record.

**Next test:** Record output voltage with one, two and three targets connected, under representative radio and LED activity. Record current, resets and automatic shutoff behavior.
