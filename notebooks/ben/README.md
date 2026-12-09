# Ben Seo — Individual lab notebook
ECE 445 · Team 22 · Fall 2026 · seo58

My main responsibilities are parts procurement, PCB assembly and soldering, hardware bring-up, power and LED circuitry, and hardware debugging. I work with Alice on the sensor hardware and with Brandon on the controller connections and integration.

## E01 | PCB drafts and component review

**Date:** 2026-09-24 to 2026-09-25

**Objective:** Check our PCB design and prepare for fabrication.

**Work and observations:** We completed the schematic and passed ERC/DRC in the project record. My responsibilities include procurement and hardware assembly. The parts list includes the regulator, op amp, MOSFET, diodes, capacitors and piezos; final Gerber checks were still needed.

**Engineering reasoning:** Before ordering or fitting a part, I need to verify more than the manufacturer part number: package, pinout, polarity, fuse behavior, capacitance and regulator loading also matter.

![Figure 1. KiCad PCB layout.](figures/pcb-layout.jpeg)

*Figure 1. KiCad PCB layout.*

**Next step:** Check the final component footprints and fabrication files.

## E02 | Design review and fabrication

**Date:** 2026-10-02 / 2026-10-07

**Objective:** Finalize routing and place the PCB order.

**Work and observations:** We completed the KiCad layout, generated the Gerbers and placed our PCB order. The design review established the performance requirements for sensing, classification and the two training modes.

**Engineering reasoning:** I need the manufactured board to correspond to the final fabrication revision. If we change a trace, part or connector after fabrication, the hardware and firmware pin maps must remain consistent.

**Next step:** Keep the fabrication revision and record any rework during assembly.

## E03 | Development-board hardware planning

**Date:** 2026-10-10

**Objective:** Find hardware for early subsystem testing while the custom boards are unavailable.

**Work and observations:** We considered parts from ECE 110/120/210 kits and student inventory, including different development boards (ESP32-S3, Mega2560 and Nucleo-F446RE) and LED/button interfaces.

**Engineering reasoning:** I need to check the voltage domains and pin mappings when switching development boards. A prototype is useful for testing behavior, but does not verify the final PCB.

**Next step:** Select available parts for bring-up and keep the final custom PCB interfaces separate.

## E04 | Soldering and staged bring-up

**Date:** 2026-10-21 / 2026-10-28

**Objective:** Populate and inspect the universal board.

**Work and observations:** I was the soldering lead. We received AP2112M-3.3TRG1, MCP6002-I/SN, AO3400A, SS14, BAT54S, the resettable fuse, ceramic capacitors and AB2036B piezos. During partial assembly, SW1/SW2, R24/R25/R16/R23/R7, JP1, J1–J7 and test points were not all fitted. We placed and received orders for missing components and connectors.

**Engineering reasoning:** I need to check each functional block before power-up. R16 (10 Ω) feeds the analog rail; missing R24/R25 changes the ADC network and missing R7 (100 Ω) interrupts the LED gate drive. C2/C4 are listed as 100 nF. An MCU boot does not prove the analog and LED stages are functional.

![Figure 2. Assembled controller PCB with OLED and button connections.](figures/controller-pcb.jpeg)

*Figure 2. Assembled controller PCB with OLED and button connections.*

**Next step:** Inspect orientation, solder bridges, continuity and the power rails on each board.

## E05 | 5 V and 3.3 V programming connections

**Date:** 2026-10-30

**Objective:** Resolve an unexpected voltage on the board.

**Work and observations:** We initially thought U2 was outputting 5 V instead of 3.3 V. The regulator worked; the unexpected 5 V came from the computer/USB-UART connection on a line intended for 3.3 V. The issue was resolved. Exact probe readings and the adapter model were not retained.

**Engineering reasoning:** I need to keep J1 (5 V power) separate from J4 (3.3 V serial logic). A 5 V USB-UART VCC lead must not be connected to the 3.3 V rail, and a series resistor is not a voltage level shifter. Power is supplied separately and the serial connection needs a common ground.

![Figure 3. Separate PCB power and UART connections (wiring diagram).](figures/programming.png)

*Figure 3. Separate PCB power and UART connections (wiring diagram).*

**Next step:** Check the adapter logic voltage, pin connections and local rail before reconnecting.

## E06 | First working PCB

**Date:** 2026-11-04

**Objective:** Review hardware progress.

**Work and observations:** We had one working PCB with a piezo sensor. I worked on soldering, ordering and debugging; Alice and Brandon worked on Arduino programming and integration.

**Engineering reasoning:** I can use this board as a known-good comparison for subsequent assembly. Each remaining board still needs its own power, UART, analog and LED checks.

**Next step:** Compare the other boards with the working one using the same supply and peripherals.

## E07 | Target LED driver debugging

**Date:** 2026-11-26

**Objective:** Isolate an LED that does not light even when the target detects impacts.

**Work and observations:** T1 detected piezo hits but initially did not illuminate. After T1 worked, T2 failed to light on its turn. T2 reported the correct TARGET/ID=2 configuration; the local `led on` command returned `J3 LED ON (2-second auto-off)` but the light was initially not visible. Resetting the PCB was followed by working illumination.

**Engineering reasoning:** I need to separate the software command from the physical LED path. J3.2 is a switched MOSFET return, not a permanent ground. When GPIO6 drives the gate high, the AO3400A completes the path to ground; the external supply provides the LED current. The external load needs current limiting.

![Figure 4. LED current path and MOSFET driver (design schematic).](figures/led-driver.png)

*Figure 4. LED current path and MOSFET driver (design schematic).*

**Next step:** Measure the gate, switched return and supply with a known-good LED load during a command.

## E08 | Target construction planning

**Date:** 2026-11-26

**Objective:** Prepare a removable, protected target assembly.

**Work and observations:** During fall break we planned the target plates, attachment, piezo and LED mounting, wire protection and electronics enclosures. We considered a low-profile plate with suction cups so it can be repositioned without permanently modifying the table.

**Engineering reasoning:** I want the target to stay in place while transmitting impacts to the bonded piezo. The mounting must also avoid exposing wires or electronics to the ball. The design limits the usable target height to 12.7 mm and movement to 20 mm during 20 representative impacts.

**Next step:** Check the installed height, movement, attachment and wiring; the retained notes do not contain numerical mounting measurements.

## E09 | Shared supply and unexpected restart

**Date:** 2026-11-27; later session status 2026-11-28

**Objective:** Evaluate whether power is contributing to multi-board interruptions.

**Work and observations:** The shared supply was labeled 5 V / 2 A. We observed a Serve session with ten correct results, followed later by RAPID/IDLE and zeroed counters; the controller reported reset reason 1.

**Engineering reasoning:** For an illustrative three-board budget of 0.65 A per board, total current would be 3 × 0.65 A = 1.95 A, close to the supply rating. This is a budget, not a current measurement. Supply capacity, wire resistance and contact drops are possible factors; the retained record does not establish a brownout. LEDs bypass the LDO to reduce heating, where P_loss = (V_in − 3.3 V)I_LDO.

**Next step:** Measure supply current and rail minima during active LED and radio operation, and compare them with the boot log.

## E10 | OLED and button harness

**Date:** 2026-11-28

**Objective:** Connect the UI to the controller board.

**Work and observations:** We had a four-position 2.54 mm receptacle housing and socket contacts. The SSD1306 display had eight labeled positions, so we needed a four-wire fanout to match the J5 signals. T3 was temporarily deferred after upload error `invalid packet 0x68` while the fourth PCB was used as the controller.

**Engineering reasoning:** I need to connect by signal name rather than assuming the connector order: J5 GND, VIN, SCL and SDA map to the corresponding display GND, VIN, CLK and DATA pins. The 3Vo pin is not the supply input for this connection. I want the harness to have reliable contacts and strain relief.

![Figure 5. OLED module front.](figures/oled-front.png)

*Figure 5. OLED module front.*

![Figure 6. OLED module back and pin identification.](figures/oled-back.png)

*Figure 6. OLED module back and pin identification.*

![Figure 7. External button assembly.](figures/button-assembly.jpeg)

*Figure 7. External button assembly.*

![Figure 8. Powered OLED showing idle session information; not a complete acceptance test.](figures/powered-oled.jpeg)

*Figure 8. Powered OLED showing idle session information; not a complete acceptance test.*

**Next step:** Continuity-check the harness with power removed, then verify the display and buttons.

## E11 | T1 LED voltage anomaly

**Date:** 2026-11-29

**Objective:** Investigate the abnormal LED reading.

**Work and observations:** We observed an approximately −8 V reading near the T1 LED.Resoldering the part resolved the issue.

**Next step:** If it recurs, record probe locations, meter mode, voltage readings and before/after rework measurements.

## E12 | Third target working

**Date:** 2026-11-29

**Objective:** Update our full-system hardware status.

**Work and observations:** T3 was confirmed working after the earlier programming problem.

**Engineering reasoning:** The working third target allows us to test the intended four-board system. I still need separate power, illumination and mounting measurements to demonstrate the hardware acceptance criteria.

**Next step:** Check the final cables, mounts and power rails with all devices connected.

## References and source code

- [Team design document](../../evidence/design-document.pdf), §§2.1, 2.3, 2.6–2.8 — mechanical design, power, LED driver and controller interfaces.
- [Config.h](evidence/Config.h) — board roles and GPIO connections used when checking the hardware.
- [Configured firmware archive](../../evidence/configured-firmware.zip) and [shared references](../../evidence/README.md#firmware-origin-and-references).

[Session template](../../templates/session.md) · [All three notebooks](../../README.md)
