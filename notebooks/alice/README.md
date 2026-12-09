# Alice Xu — Individual lab notebook
ECE 445 · Team 22 · Fall 2026 · alicex2

My main responsibilities are parts procurement, Arduino sensor firmware, ADC sampling, calibration and piezo impact detection. I work with Ben on the analog hardware and with Brandon on the hit-event interface to the controller.

## E01 | Project concept and scope

**Date:** 2026-09-06

**Objective:** Define how ball impacts will enter the scoring system.

**Work and observations:** We chose a trainer with three illuminated targets and one controller. My part of the project is the sensor firmware, including acquiring the piezo signal and determining when an impact has occurred. We also shared the parts-ordering work.

**Engineering reasoning:** I want each target to process its own sensor signal so that the weak, high-impedance analog signal does not need to travel across the table. The sensor must detect either pulse polarity, reject ringing and produce only one hit per physical impact.

![Figure 1. System architecture (design diagram).](figures/architecture.png)

*Figure 1. System architecture (design diagram).*

**Next step:** Identify a practical sensor interface and define how I will test impacts.

## E02 | Analog front end and detection requirements

**Date:** 2026-10-02 / 2026-10-07

**Objective:** Connect the analog design to my detection firmware.

**Work and observations:** Our design uses an MCP6002 amplifier with a buffered reference, selectable gain, input clamping and a 6.8 kΩ / 15 kΩ divider followed by a 4.7 nF capacitor. We set a requirement of at least 27 detected impacts out of 30 per target.

**Engineering reasoning:** For my ADC interface, the nominal divider ratio is 15/(6.8+15) = 0.688. A 1.65 V reference gives a nominal ADC baseline of 1.65 × 0.688 = 1.135 V. The equivalent resistance is 6.8 kΩ || 15 kΩ = 4.68 kΩ. Therefore, the calculated cutoff is f_c = 1/(2πRC) ≈ 7.24 kHz. These are calculated values, not measured voltages or frequency response.

![Figure 2. PCB layout showing the board used for the sensing circuit.](figures/pcb-layout.png)

*Figure 2. PCB layout showing the board used for the sensing circuit.*

**Next step:** Measure the baseline and impact signal at the ADC before adjusting gain or threshold.

## E03 | Breadboard input debugging

**Date:** 2026-10-11

**Objective:** Separate simulated inputs from actual sensor detections.

**Work and observations:** During our breadboard tests, the serial output was responding but LEDs initially did not light. A button press produced `pressed mask = 1` and was ignored when there was no active target. We considered typing 1, 2 or 3 through the serial terminal to simulate hits. The issue was resolved.

**Engineering reasoning:** I need to distinguish a valid sensor event from whether the controller is in a state where it accepts that event. A simulated input helps test scoring, but it does not count as a detected physical ball impact.

**Next step:** Use actual ball impacts for sensor verification and keep simulated tests separate.

## E04 | First working sensor PCB

**Date:** 2026-11-04

**Objective:** Establish our sensor bring-up progress.

**Work and observations:** We got one PCB working with the piezo sensor. My work included ordering parts and Arduino programming. Ben was responsible for soldering and hardware debugging, and Brandon worked on the controller and integration.

**Engineering reasoning:** I now have an initial functional sensor path to build on. One responsive PCB is not enough to demonstrate that all three targets reliably detect impacts at different locations on their plates.

**Next step:** Check center, edge and corner impacts on each assembled target.

## E05 | Firmware dependencies and programming

**Date:** 2026-11-20; subsequent upload recorded 2026-11-24

**Objective:** Get the Arduino program ready for sensor tests.

**Work and observations:** We encountered missing `Adafruit_GFX.h` and `Adafruit_SSD1306.h` dependencies. A later upload to an ESP32-S3 completed and verified the flash hashes. The application write was 453,952 bytes (273,266 bytes compressed) in 24.4 s. After resetting with BOOT held, the board stayed in `DOWNLOAD(USB/UART0)` mode.

**Engineering reasoning:** I need the correct ESP32-S3 configuration and libraries even when testing only the sensor. A successful flash upload confirms transfer, not that ADC sampling or detection is working. BOOT must be released for normal execution after programming.

![Figure 3. UART programming and power connections (wiring diagram).](figures/programming.png)

*Figure 3. UART programming and power connections (wiring diagram).*

**Next step:** Check normal boot and ADC diagnostics after each upload.

## E06 | Local firmware and board identity

**Date:** 2026-11-25

**Objective:** Check the settings on the sensor boards before connecting them to the controller.

**Work and observations:** The local firmware reported a threshold of 200 ADC counts and GPIO1 for the ADC. One board reported MAC `10:20:BA:10:54:80`, 4,194,304 flash bytes and zero PSRAM. The second reported MAC `70:04:1D:AF:6C:38`, 16,777,216 flash bytes and zero PSRAM, but still had `LOCAL_TEST` and target ID 1 even though it was intended to be T2.

**Engineering reasoning:** I need the board role and ID to match the physical target. The threshold of 200 is a raw ADC-count deviation, not a voltage or an impact force. The same detector code can be used on each target.

**Next step:** Set the intended role/ID and check the serial `info` output and calibration for each board.

## E07 | Sensor mounting and integration

**Date:** 2026-11-26 to 2026-11-28 (exact mounting session date not recorded)

**Objective:** Make the sensor work with the final target plate.

**Work and observations:** We planned a removable target plate with a piezo bonded underneath and protected wiring. During integration, the third target was temporarily deferred because of a programming issue while we continued work on the controller and other targets. The final plate material, adhesive and installed dimensions are not recorded in these notes.

**Engineering reasoning:** A bonded sensor receives vibration through the plate, so I cannot assume that calibration on a loose piezo will transfer unchanged to the mounted sensor. Impact location, bonding and mechanical vibration affect the measured signal.

![Figure 4. Assembled controller PCB used in system integration.](figures/controller-pcb.jpeg)

*Figure 4. Assembled controller PCB used in system integration.*

**Next step:** Check calibration and distributed impact detection after the sensor is mounted.

## E08 | ADC calibration and readiness

**Date:** 2026-11-27

**Objective:** Investigate why a connected target was not ready.

**Work and observations:** T1 was ready while T2 showed `ready=0`, `fault=0`, and `synced=1` at the controller. I saw a local calibration-ready message, but the controller still showed T2 as not ready. Both targets later reported `ADC ready=1`.

**Engineering reasoning:** I need to distinguish ADC readiness from radio connectivity. At 20,000 samples/s and a 2 s calibration interval, the detector nominally uses 40,000 samples. The firmware checks the baseline, rail limits and noise; acquisition discontinuities can also invalidate readiness.

**Next step:** Capture local calibration and ADC diagnostics together with the controller peer status if this occurs again.

## E09 | Session results and detection accuracy

**Date:** 2026-11-28

**Objective:** Interpret the score without confusing it with sensor accuracy.

**Work and observations:** We observed a Serve session with `C=10, W=0, MISS=0, TIMEOUT=0, TOTAL=10, ACC=100.0%, STREAK=10, BEST=10` and `simulation=0`. Later, the controller showed RAPID/IDLE with cleared counters and reset reason 1. The shared supply was labeled 5 V / 2 A.

**Engineering reasoning:** For my sensor work, detection rate = detected physical impacts / actual physical impacts × 100%. The displayed 10/10 score is a player/session result, not an independent measurement of sensor detection rate. I need a manual tally of physical impacts to verify the latter.

**Next step:** Record detected, missed and duplicate events against a physical impact count for each target.

## E10 | Impact detection firmware and timing

**Date:** 2026-11-29

**Objective:** Document the ADC and detector behavior used in our system.

**Work and observations:** The sensor firmware uses continuous ADC acquisition at a configured 20 ksample/s, a two-second baseline calibration, a 200-count threshold on the absolute deviation, two consecutive above-threshold samples, a 200 ms lockout and 20 ms quiet rearm. The sensor code and configuration are linked below.

**Engineering reasoning:** I use the absolute deviation |ADC − baseline| because a piezo can produce both positive and negative pulses. Two consecutive samples help reject brief noise, and the lockout/rearm logic helps prevent ringing from producing repeated events. The nominal sample interval is 1/20,000 = 50 µs; adjacent samples are 50 µs apart. This setting alone does not prove measured end-to-end latency.

![Figure 5. Calculated ADC low-pass response, normalized to DC gain; not measured data.](figures/adc-filter.png)

*Figure 5. Calculated ADC low-pass response, normalized to DC gain; not measured data.*

[ImpactDetector.h](evidence/ImpactDetector.h) — sample qualification and rearm. · [Sensor.cpp](evidence/Sensor.cpp) — ADC acquisition. · [Sensor.h](evidence/Sensor.h) — interface. · [Config.h](evidence/Config.h) — sampling, threshold, role and pin settings.

**Next step:** Measure ADC behavior and use GPIO7 timing markers with a shared instrument clock for sensing and communication latency tests.

## E11 | Third target working

**Date:** 2026-11-29

**Objective:** Update the integration status.

**Work and observations:** Our third target was confirmed working. All three target IDs are included in the configured firmware archive. The specific repair or programming change that resolved T3 was not recorded in my notes.

**Engineering reasoning:** I can now plan verification using the complete three-target configuration rather than the earlier two-target setup. Functional operation alone is not a quantified detection-rate test.

**Next step:** Run the per-target acceptance test using independent physical ground truth.

## E12 | Demo readiness

**Date:** 2026-11-30

**Objective:** Confirm that the complete product is ready for demonstration.

**Work and observations:** Our team recorded that the high-level requirements had been met. The original entry does not include the individual impact tallies, test locations or complete raw logs.

**Engineering reasoning:** My verification criterion is at least 27 detections in 30 physical impacts on each target. I also need to distinguish repeated events, false triggers and detection latency from simple session scores.

**Next step:** Retain the final per-target test counts and instrument records when available.

## References and source code

- [Team design document](../../evidence/design-document.pdf), §§1.3, 2.4 and 2.9 — sensing requirements, analog circuit and software design.
- [Configured firmware archive](../../evidence/configured-firmware.zip) — common source and individual board configurations.
- [Code origin and shared references](../../evidence/README.md#firmware-origin-and-references).

[Session template](../../templates/session.md) · [All three notebooks](../../README.md)
