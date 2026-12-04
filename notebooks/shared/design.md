# Design decisions, calculations and firmware review

Source: [Notebook review, pages 25–32](../../evidence/notebook-review.pdf#page=25). Preserved from the November 29 retrospective; no new measurements are claimed.

## Source page 25

![Figure 1, extracted from the notebook review](figures/figure-1.png)

Design decisions, calculations and code review Recorded 2026-11-29. This section is a reconstruction and fresh source review of [S3]-[S5]. Calculations are nominal predictions, not measured circuit performance. Diagrams are redrawn explanations; verify them against the manufactured revision before rework. The older PCB archive contains legacy MCU labels and is not an as-built release.

System interfaces

Figure 1. One controller coordinates three locally sampled targets. The two-target integration logs precede the November 29 confirmation that T3 works. The drawing describes the intended complete system; it is not a performance result. Sources: team architecture and v1.1 source [S3], [S5].

Table 1. Physical identity and configuration evidence. C and T2 roles are established by supplied TARGET/CONTROLLER logs. The T1 association should be checked against its physical label; its preserved info log was LOCAL_TEST. A role field of target_id=1 on C does not make C target 1.

| Board | STA MAC in record | Detected flash | Most specific evidence |
| --- | --- | --- | --- |
| C | 10:20:BA:1D:F6:C4 | 4,194,304 bytes (4 MiB) | CONTROLLER, targets=2 in Nov. 27 build log |
| T1 / original local board | 10:20:BA:10:54:80 | 4,194,304 bytes (4 MiB) | LOCAL_TEST info; subsequent T1 peer/hit reports |
| T2 | 70:04:1D:AF:6C:38 | 16,777,216 bytes (16 MiB) | TARGET, target_id=2 in later info |
| T3 | Not supplied | Not supplied | User confirmed working Nov. 29 |

Table 2. Current application pin map. GPIO values come from v1.1 Config.h and matching runtime logs. Connector signal order comes from the supplied connector table. Physical pin 1 is identified by the board’s pad/silkscreen, not by assuming left/right orientation. Older net-name suffixes in the PCB archive are not the

current GPIO numbers.

## Source page 26

![Figure 2, extracted from the notebook review](figures/figure-2.png)

| Function | Interface | Current assignment / constraint |
| --- | --- | --- |
| Power | J1.1 / J1.2 | Regulated 5 V input / GND |
| Piezo | J2.1 / J2.2 | PIEZO_RAW / GND; conditioned ADC at GPIO1 |
| External LED | J3.1 / J3.2 | Protected positive rail / switched return; externally current limited |
| UART | J4.1 / J4.2 / J4.3 | GND / board TX GPIO43 / board RX GPIO44 |
| UART auxiliary | J4.4 / J4.5 / J4.6 | EN / BOOT function / 3.3 V sense; no adapter VCC |
| OLED | J5.1 / .2 / .3 / .4 | GND / 3.3 V / SCL GPIO5 / SDA GPIO4 |
| Buttons | J6.1 / .2 / .3 / .4 | GND / START GPIO10 / MODE GPIO9 / MISS GPIO8 |
| Timing | J7.4 | GPIO7 output; probe only, no external driver |
| Status indicator | GPIO11 | On-board status LED |

Figure 2. Programming setup and power domains. USB-UART TX connects to board RX, and adapter RX to board TX. The adapter must provide compatible 3.3 V logic. Wire colors are not standardized proof of function. Separate J1 power is required with this connection. Sources: [S4]-[S8].

Alternatives and decisions Table 3. Decision register. "Reconstructed rationale" is a present explanation of the design tradeoff, not a fabricated contemporaneous quotation.

ID         Alternatives                         Decision and reasoning                       Evidence / limitation

```text
 D01        Long analog wires vs local           Local piezo/AFE/ADC at each target;          Design document; reduces sensitive
            processing                           send digital events                          analog cable length
```

```text
 D02        Several PCB variants vs              Common PCB, role-specific firmware           Design and assembly history; each unit
            one universal board                                                               still needs testing
```

```text
 D03        ESP32, Mega, Nucleo demo             Nucleo used for breadboard stage;            User requests/results; availability
            hardware                             ESP32-S3 for final PCB                       motivated investigation
```

## Source page 27

ID         Alternatives                    Decision and reasoning                      Evidence / limitation

```text
 D04        Keyboard input vs physical      Serial simulation for software isolation;   Simulation explicitly marked in v1.1
            sensing                         physical sensing for performance
                                            verification
```

```text
 D05        Direct sensor-to-ADC vs         Bias, clamp/current limit, gain and         Nominal circuit; transient safety still
            conditioned signal              attenuation                                 requires scope evidence
```

```text
 D06        Gain 6.7 vs gain 2              Low gain is the documented bring-up         JP1 state on each built board has not
                                            starting point                              been recorded
```

```text
 D07        Infrared/cabled/router link     ESP-NOW in selected architecture; no        Alternative comparison is reconstructed;
            vs peer radio                   access point required                       do not claim an unrecorded prototype
```

```text
 D08        Thin rigid plate                Experimentally select impact plate and      Planning only; actual material and
            materials/attachment            secure removable mounting                   rebound data pending
            options
```

```text
 D09        Display-only vs serial          Core flow remains usable without an         Display.cpp checks presence and returns
            fallback                        OLED                                        on absence
```

```text
 D10        Full network immediately        LOCAL_TEST, then C/T1/T2, then working      Chronology E11-E20; full quantitative
            vs staged integration           T3 confirmation                             acceptance remains
```

Nominal analog calculations Let V_AFE be the op-amp output, V_ADC the filtered ADC voltage, R24=6,800 ohm, R25=15,000 ohm and C12=4.7 nF. Treat the op-amp as a low-impedance source and ADC as an ideal high-impedance load for this first-order model. Values originate in the supplied BOM and design document [S3], [S4].

Equation 1 - DC attenuation. By voltage division,

k = R25 / (R24 + R25) = 15,000 / (6,800 + 15,000) = 0.688073 V_ADC,quiet = k * V_AFE,quiet = 0.688073 * 1.65 V = 1.13532 V

This is a nominal expected baseline. It is not a measured board voltage, and raw ADC count 200 is a threshold deviation, not 200 mV.

Equation 2 - Filter pole. With the ideal source set to zero, the capacitor sees R24 and R25 in parallel. Then tau=R_TH*C12 and f_c=1/(2*pi*tau).

R_TH = (6,800 * 15,000) / (6,800 + 15,000) ohm = 4,678.90 ohm tau = 4,678.90 ohm * 4.7e-9 F = 21.9908 microseconds f_c = 1 / (2*pi*21.9908e-6 s) = 7,237.33 Hz |H(f)| / k = 1 / sqrt(1 + (f/f_c)^2)

At 3.6 kHz the normalized amplitude is about 0.895, or -0.96 dB. At 10 kHz it is about 0.586, or -4.64 dB. This single-pole filter is not proof of adequate rejection of all content above Nyquist. Source derivation: parallel impedance and the first-order RC transfer function applied to the supplied circuit.

## Source page 28

![Figure 3, extracted from the notebook review](figures/figure-3.png)

Figure 3. Ideal ADC RC response normalized to its DC divider gain, calculated November 29. No experimental waveform was used. Axes are frequency in kHz and amplitude in dB. CSV data and generation code were described in the original review; the separate original files are not available in this conversion.

Equation 3 - Tolerance/headroom check. For R24/R25 at +/-1% and C12 at +/-10%, the smallest pole uses the largest R_TH and C; the largest pole uses their smallest values. This gives approximately 6.51 to 8.12 kHz. The maximum divider ratio uses R25 high and R24 low:

k_max = 15,150 / (6,732 + 15,150) = 0.692350 V_ADC,max(static) = 3.465 V * 0.692350 = 2.39900 V

The 2.5 V value in the design document is a selected measurement-range design target, not a universal ESP32 ADC accuracy specification. This calculation assumes a rail-limited AFE output and excludes piezo transients, clamp overvoltage, loading and ADC nonlinearity. Measure the actual configured range and waveform.

Equation 4 - Selectable gain. For the non-inverting stage referenced to V_REF, V_out-V_REF = (1+R_f/R_g)(V_in-V_REF). With the documented feedback network, R_g=10 kohm and R_f=10 kohm or 57 kohm, giving gains of 2 or 6.7. Record the solder jumper state and observed peak before changing gain [S3], [S4].

LED load and power calculations

## Source page 29

![Figure 4, extracted from the notebook review](figures/figure-4.png)

Figure 4. Simplified external LED current path: protected supply, external current limiter and LED, then Q1 to ground. R7 is 100 ohm in the gate path; R8 is a 100 kohm gate pull-down. J3.2 floats/switches with the load and is not a ground connector. This redrawn functional schematic comes from [S4]; confirm board continuity before applying it to a repaired PCB.

Equation 5 - Example through-hole LED resistor. For one branch, R=(V_PROT-V_F-V_DS)/I_LED. As an illustrative check only, V_PROT=4.7 V, V_F=2.0 V, negligible V_DS and R=330 ohm give I_LED=8.18 mA and resistor dissipation I^2 R=22.1 mW. Use the actual LED forward voltage, desired rated current and measured supply; each parallel bare-LED branch needs its own limiter. The PCB design ceiling for the total J3 assembly is 200 mA [S3], [S4]. The chosen device’s ratings, wiring and resistor dissipation still apply.

Equation 6 - Three different performance quantities. Define N_physical as an independent count of ball impacts, N_detected as impacts producing exactly one eligible sensor event, N_classified_correctly as decisions matching ground truth, and C/W/M/T as displayed correct/wrong/manual-miss/timeout totals.

Detection percentage = 100 * N_detected / N_physical Classification agreement = 100 * N_classified_correctly / N_labelled_events Game accuracy = 100 * C / (C + W + M + T), denominator > 0

The reported C=10, W=M=T=0 produces 100.0% game accuracy. Without an independent physical tally it does not establish 100% detection or classification. These definitions are derived here from the stated metrics; the source implementation uses integer tenths of a percent [S3], [S5].

Equation 7 - Shared supply budget and LDO loss. Total input current is the sum of board and external-load currents. Using the connector file’s conservative 0.65 A per-board design ceiling, three boards total 1.95 A; four total 2.60 A. These are budget figures, not observed currents. A 5 V / 2 A label alone cannot establish transient headroom. Actual radio, LED and cable-drop measurements decide suitability. LDO dissipation is approximately (V_IN,LDO-3.3 V)*I_3V3; an illustrative 4.8 V input and 0.30 A load gives 0.45 W. Thermal resistance depends on package and PCB; no junction temperature is claimed [S4], [S8].

## Source page 30

![Figure 5, extracted from the notebook review](figures/figure-5.png)

Firmware review and annotations The source archive [S5] is the generated v1.1 release; its default Config.h is LOCAL_TEST with a zero MAC table and target count 3. The run logs used board-specific configurations, including targets=2. The exact configured source for those uploads has not been attached. Keep the archive immutable and add the final board sketches separately. The older PCB Bringup.ino has a C3 compile guard and must not be confused with this S3 application.

C01 - Controller/game state. Game.h is hardware-independent scoring logic. It permits a hit only in Active, with the current trial and a valid source; Rapid also enforces its deadline. A resolved event increments exactly one outcome and moves to Gap or Finished. Stop retains statistics; a new start clears statistics, while a full controller restart also recreates volatile state. Serve rotates enabled locations, while Rapid excludes the immediately previous target. With only two targets, that no-repeat rule forces alternation; it is not a meaningful demonstration of three-way randomness.

Figure 5. State transitions summarized from Game.h and App.cpp. Faults are not scored as player misses. The illustration documents source behavior; hardware transition tests remain separate.

C02 - Sampling and detector. Sensor.cpp configures continuous ADC at 20,000 samples/s and tracks overflow and dropped events. ImpactDetector.h uses the mean of 40,000 samples for nominal two-second calibration. It requires 200 < baseline < 3800 counts, minimum >32, maximum <4060 and noise peak < threshold/2. At threshold 200, noise peak must be less than 100 counts. Two consecutive threshold-exceeding samples qualify an event; 200 ms lockout and 20 ms quiet rearm reject ringing. Slow baseline tracking is allowed only while quiet. ADC discontinuity invalidates readiness. These conditions explain what to record, not why a particular historical failure occurred.

Annotated design summary, not uploadable code: if calibrating: accumulate baseline, extrema and noise; publish readiness if not ready: reject detection if ready and two consecutive abs(sample-baseline) >= threshold: emit one detection and latch rearm only after lockout elapsed AND quiet interval satisfied score only if controller state, source, epoch and trial are eligible

## Source page 31

![Figure 6, extracted from the notebook review](figures/figure-6.png)

Equation 8 - Sample-domain timing. At configured f_s=20,000/s, T_s=50 microseconds; 2 s contains 40,000 samples, 200 ms contains 4,000 samples and 20 ms contains 400 samples. Two adjacent samples are 50 microseconds apart; phase and buffering add delay, so this qualification rule is not a measured end-to-end latency guarantee. Verify effective sample progress and use a common measurement clock.

C03 - Radio and readiness. App.cpp requires recent HELLO, ready, no fault and matching controller epoch before start. It performs PREPARE then ACTIVATE with acknowledgements, identifies events by boot/trial/sequence and retries pending messages. Source review shows a 250 ms heartbeat and 1,500 ms timeout. Espressif distinguishes MAC delivery from application receipt; the application protocol must verify its own acknowledgements [S7]. A round-trip linktest number is not one-way sensor-to-controller latency.

C04 - UI and diagnostics. Display.cpp scans 0x3C/0x3D and continues through serial if absent. Buttons are active-low and debounced for 25 ms in the source. Local LED override expires after two seconds and is blocked while armed. A newly handled control command can also clear manualLed; record such messages during local tests before attributing every short pulse to a solder fault. This is a source-review hypothesis, not a demonstrated historical fix.

C05 - Origin, modifications and validation. The firmware was produced with ChatGPT assistance. The visible project changes include MCU-platform migration, correct S3 GPIO mapping, local versus controller/target roles, physical MAC/ID configuration, two-target operation and explicit simulation labeling. Exact human-edited diffs are not available. BUILD_VERIFICATION.txt records software compilation and mocked regressions on November 17; it explicitly states no hardware was present. That report is archived as a prior generated result and was not rerun for this notebook. Add final Git commits, source hashes and physical validation before claiming the implementation is fully verified.

OLED evidence and harness

Figure 6. Original user-supplied OLED photograph. Photo capture date is unknown; archived November 29. Eight header positions are visible. This is a component-identification photo, not evidence of a powered display.

## Source page 32

![Figure 7, extracted from the notebook review](figures/figure-7.png)

Figure 7. Original back photograph identifies a 0.96-inch 128x64 SSD1306 STEMMA QT board with default I2C. The label shows address 0x3D; the actual response must be confirmed by scan. Adafruit documents auto-reset for this revision [S9].

Table 4. Four-wire harness mapping. Match signals regardless of where the holes fall along the display. The loose-contact and housing part numbers remain to be recorded.

PCB end                                      Wire signal                         Display end

J5.1                                         Ground                              GND

J5.2                                         3.3 V supply                        VIN

J5.3                                         SCL, GPIO5                          CLK

J5.4                                         SDA, GPIO4                          DATA

Leave 3Vo unused in this supply arrangement. Keep the display in I2C mode. Power off before assembly/continuity checks; confirm matched crimp contacts, retention and strain relief. Record a photo of the completed cable and pin-by-pin continuity results before powering it.
