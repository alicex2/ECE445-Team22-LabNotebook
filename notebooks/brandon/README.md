# Brandon Dang — Individual lab notebook
ECE 445 · Team 22 · Fall 2026 · bd16

My main responsibilities are parts procurement, controller firmware, game logic, scoring, the OLED/button interface and system integration. I work with Alice on sensor events and Ben on PCB, power and external connections.

## E01 | Project concept and controller scope

**Date:** 2026-09-06

**Objective:** Define how the system selects targets and scores a session.

**Work and observations:** We chose three target nodes and a central controller for independent table tennis practice. My main software responsibilities are the training modes, target selection, game state, scoring and user interface. We also shared parts procurement.

**Engineering reasoning:** I want one central game state rather than independent scoring at each target. The target handles local sensing; the controller uses target identity and trial identity to distinguish correct and wrong-target hits.

![Figure 1. System architecture (design diagram).](figures/architecture.png)

*Figure 1. System architecture (design diagram).*

**Next step:** Define the interface for target commands and returned impact events.

## E02 | Prototype platform planning

**Date:** 2026-10-10

**Objective:** Test game logic with available hardware before PCB assembly.

**Work and observations:** While waiting for the final hardware, we considered development-board options, including ESP32-S3, Mega2560 and Nucleo-F446RE, along with LEDs and start/mode controls.

**Engineering reasoning:** I can exercise the trial-state transitions using simulated hits even before the actual piezo circuit works. If the development board changes, its pin definitions and electrical interfaces need to change as well.

**Next step:** Keep simulated inputs separate from physical impact testing.

## E03 | Simulated hit and LED debugging

**Date:** 2026-10-11

**Objective:** Make game state and input recognition agree.

**Work and observations:** We had correct serial outputs but LEDs did not light. Later, a button press returned `pressed mask = 1` and was ignored because there was no active target. We considered serial commands 1, 2 or 3 as simulated hits while keeping the start/mode buttons. We resolved the issue in the code.

**Engineering reasoning:** A received button press does not automatically mean it should be counted. I need the controller to accept an event only in an active trial and to reject stale or duplicate events. Simulated hits test logic but cannot verify physical sensor detection.

**Next step:** Test idle, active and stale-hit cases with known expected outcomes.

## E04 | UART programming errors

**Date:** 2026-11-03

**Objective:** Connect the custom PCB to the ESP32-S3 bootloader.

**Work and observations:** The upload initially failed with `No serial data received`. After TX/RX were swapped during team debugging, the error changed to `Invalid head of packet (0x61)`. This showed a change in behavior but not a successful upload.

**Engineering reasoning:** I need to distinguish compilation, serial bootloader communication, flash writing and application startup. UART uses GPIO43 TX and GPIO44 RX, common ground and compatible 3.3 V logic. A received byte alone does not establish a reliable connection.

![Figure 2. UART programming and power connections (wiring diagram).](figures/programming.png)

*Figure 2. UART programming and power connections (wiring diagram).*

**Next step:** Verify TX/RX, BOOT/RESET and power, then save a successful upload log.

## E05 | Initial integration progress

**Date:** 2026-11-04

**Objective:** Review the first working hardware and divide firmware responsibilities.

**Work and observations:** We had one PCB working with a piezo sensor. I was responsible for Arduino work, ordering and debugging, with the controller, scoring and integration as my main firmware areas.

**Engineering reasoning:** I can test game logic independently of sensor development, but I need Alice’s qualified hit messages and Ben’s working hardware to verify the integrated system.

**Next step:** Continue programming and connecting the controller and target boards.

## E06 | Libraries, flash upload and normal boot

**Date:** 2026-11-24

**Objective:** Compile and run the application on the custom board.

**Work and observations:** We encountered missing Adafruit GFX and SSD1306 headers. A later upload connected to the ESP32-S3, wrote the bootloader, partitions and application, and verified the hashes. The application write was 453,952 bytes (273,266 bytes compressed) in 24.4 s. Resetting with BOOT held left the chip waiting for download.

**Engineering reasoning:** I need both graphics libraries for the OLED code. A verified flash transfer is separate from normal operation. Releasing BOOT and resetting is necessary to run the program rather than stay in the downloader.

**Next step:** Save the normal boot output and check the role/configuration after programming.

## E07 | Two-target wireless integration

**Date:** 2026-11-27

**Objective:** Connect the controller to T1 and T2.

**Work and observations:** Our controller reported `role=CONTROLLER`, `targets=2` and MAC `10:20:BA:1D:F6:C4`. T1 initially showed `boot=0`, `synced=0` and no recent HELLO, so linktest refused to run. We found T1 was not powered. After applying power/resetting, both targets appeared online, initially with ADC ready=0.

**Engineering reasoning:** I want the game to start only when all configured peers are present, ready, synchronized to the controller and free of faults. A recent HELLO proves communication, not sensor readiness.

**Next step:** Check the peer status and run link tests with both targets ready.

## E08 | Readiness and synchronization mismatch

**Date:** 2026-11-27

**Objective:** Diagnose why the controller would not start.

**Work and observations:** T2 showed `ready=0`, `fault=0`, `synced=1` despite recent communication and a local calibration-ready report. Both targets later showed ready status. The full calibration diagnostics were not retained.

**Engineering reasoning:** I need to check peer boot/epoch, heartbeat freshness, readiness and fault flags separately. Alice’s ADC diagnostics and my controller status need to refer to the same boot and trial so we can identify whether an ADC or communication issue is involved.

**Next step:** Capture local and controller status together if readiness is lost again.

## E09 | Scoring session and interruption

**Date:** 2026-11-28

**Objective:** Check whether the displayed score agrees with the session.

**Work and observations:** One Serve status showed `C=10, W=0, MISS=0, TIMEOUT=0, TOTAL=10, ACC=100.0%, STREAK=10, BEST=10` and `simulation=0`. Later we saw RAPID/IDLE, trial=0, zero counters and reset reason 1. The supply was labeled 5 V / 2 A.

**Engineering reasoning:** I calculate player accuracy as correct hits / completed trials × 100%. The ten correct results are a session snapshot; they do not independently prove classification accuracy or detection rate. The firmware keeps volatile counters, so a restart can clear them. I cannot establish the cause of the interruption from these snapshots.

**Next step:** Compare the serial and OLED counters to a manual truth table and record the boot ID before and after a repeat run.

## E10 | Controller display and physical controls

**Date:** 2026-11-28 to 2026-11-29

**Objective:** Integrate the OLED and buttons while debugging T3.

**Work and observations:** T3 initially failed to program with `invalid packet 0x68`, so we continued with the two targets and used the fourth PCB as C. Our display was identified as a 0.96-inch 128×64 SSD1306 with I²C. We needed a four-wire harness that mapped J5 to the display by signal name. The source scans addresses 0x3C and 0x3D; START, MODE and MISS use active-low GPIO10, GPIO9 and GPIO8.

**Engineering reasoning:** I want serial diagnostics available even if the display is not connected. The button logic should register one action per press; the UI must agree with the controller’s recorded score. Photos of a powered display establish operation, not a full quantitative UI test.

![Figure 3. OLED module front.](figures/oled-front.png)

*Figure 3. OLED module front.*

![Figure 4. OLED module back.](figures/oled-back.png)

*Figure 4. OLED module back.*

![Figure 5. Assembled controller PCB.](figures/controller-pcb.jpeg)

*Figure 5. Assembled controller PCB.*

![Figure 6. External button assembly.](figures/button-assembly.jpeg)

*Figure 6. External button assembly.*

![Figure 7. Powered display showing idle session information.](figures/powered-oled.jpeg)

*Figure 7. Powered display showing idle session information.*

**Next step:** Compare serial and OLED statistics and check repeated button presses against the expected number of actions.

## E11 | Controller and target firmware configuration

**Date:** 2026-11-29

**Objective:** Document the game and wireless logic for the integrated system.

**Work and observations:** The configured archive uses common firmware source with board-specific `TT_APP_ROLE` and `TT_TARGET_ID` settings. The controller has role 1; T1–T3 have role 2 and IDs 1–3. The controller manages trials and scoring while targets accept commands and send qualified hit events. Rapid Fire is configured for 20 trials with a 3 s response window; Serve Accuracy has 10 trials and uses a manual MISS action when needed. The configured inter-trial gap is 600 ms.

**Engineering reasoning:** I use target/trial/event identities and acknowledgments to avoid scoring an old or duplicate event. The controller selects the illuminated target but all targets can detect hits. The firmware uses common packet definitions so a wrong-target hit can be distinguished from a miss. Source configuration documents intended behavior; physical timing and wireless performance still require measurement.

![Figure 8. Game state transitions derived from the firmware; not a hardware test.](figures/game-state.png)

*Figure 8. Game state transitions derived from the firmware; not a hardware test.*

[App.cpp](evidence/App.cpp) — role-dependent application and trial handling. · [Game.h](evidence/Game.h) — scoring and game state. · [Display.cpp](evidence/Display.cpp) — OLED output. · [Radio.cpp](evidence/Radio.cpp) / [Radio.h](evidence/Radio.h) — wireless messages. · [Config.h](evidence/Config.h) — identities, timings and pin settings.

**Next step:** Test correct/wrong/missed outcomes and duplicate messages against expected results.

## E12 | Third target working

**Date:** 2026-11-29

**Objective:** Move from the two-target prototype to the intended configuration.

**Work and observations:** T3 was confirmed working after the earlier programming difficulty. The retained record does not specify the exact repair. Our final configuration contains the controller and three targets.

**Engineering reasoning:** I can now exercise scoring and target selection across all three locations. A working system is distinct from the complete acceptance test.

**Next step:** Verify at least 30 controlled classifications, 20 Rapid Fire activations and 10 serves across at least three target locations, with the expected outcomes and automatic advancement.

## References and source code

- [Team design document](../../evidence/design-document.pdf), §§1.3, 2.5, 2.7 and 2.9 — acceptance criteria, radio, user interface and software design.
- [Configured firmware archive](../../evidence/configured-firmware.zip) — final board configurations and common source.
- [Code origin and shared references](../../evidence/README.md#firmware-origin-and-references).

[Session template](../../templates/session.md) · [All three notebooks](../../README.md)
