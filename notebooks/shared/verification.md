# Verification procedures and results register

Source: [Notebook review, pages 33–36](../../evidence/notebook-review.pdf#page=33). Preserved from the November 29 retrospective; no new measurements are claimed.

## Source page 33

Verification procedures and results register Recorded 2026-11-29. Status: procedures prepared; unmeasured rows remain open. Team requirements below come from the October 2 design document [S3]. The source package’s independent checks and software tests are not physical verification. User-confirmed T3 operation is recorded in E20; final performance evidence still needs collection.

Common setup record For every test, record date/time and operator; board label/MAC/revision; firmware source hash and Config.h; mode/target count; supply model, rating and wire arrangement; sensor mounting, gain jumper and threshold; instrument model, channel/range/sample rate and exact probe nodes; environment/distance; raw filename; result and next action. Keep failed trials and reruns. Name files with actual time, board and purpose, for example 2026-11-30_T1_adc_calibration.txt only if that is when the test occurred.

Use measurement_session.md for notes. CSVs in records/ are header-only forms, not fabricated measurements. For digital submission, attach figures beside the relevant Markdown entry; the physical left/right-page instruction is specific to paper notebooks.

## V01 | Identity, firmware and programming

Owners: Brandon (configuration), Ben (hardware), Alice (sensor settings). Setup: one labeled PCB at a time, known-good 5 V J1 supply and 3.3 V logic UART on J4. Record adapter model and final sketch hash. Procedure: compile/upload; save all esptool output; release BOOT and reset; capture info/status. Confirm role, target ID, enabled count, MAC table, channel, actual flash and no unexpected restart. Repeat for C, T1, T2 and T3. Do not upload the archive’s zero-MAC default as the final network configuration.

Acceptance: distinct physical identities, matching peer tables/channel, correct roles and verified flash write followed by normal execution. Existing result: successful upload excerpt; C/T2 info; T1-related local info; T3 user confirmation. Missing: final configured files and complete T3 info. Save board_inventory.csv and one log per board.

## V02 | Power rails, LED switching and reset investigation

Owner: Ben, with Brandon capturing logs. Setup: fully assembled board and actual external LED load; current-limited supply where available, DMM and oscilloscope. Black/reference connection at J1.2 GND; record red-probe node and scope ground placement. Never use current mode across a rail.

Procedure: check unpowered shorts first. Apply 4.75, 5.00 and 5.25 V at J1 with an adjustable supply, 60 s per point, while radio and LED loads operate. Record 3.3 V minimum/maximum and peak-to-peak ripple. Capture at least 20 radio/LED events. Then test the actual shared adapter/harness on all four boards; measure J1 voltage at the farthest board, input current and reset logs. A fixed wall adapter only provides the measured operating point, not the three-point sweep.

Acceptance from PWR-1/2: 3.135-3.465 V logic rail and no more than 100 mV peak-to-peak transient ripple. PWR-4: run the final enclosure/load for 20 min and document temperature/current with a justified package/board thermal model against the 125 C junction design budget; case temperature is not junction temperature. Existing result: user said voltages looked okay; supply label 5 V/2 A; no numeric trace. Status: not quantitatively verified. Save power_measurements.csv and scope captures.

## Source page 34

## V03 | Local LED output and active-target selection

Owners: Ben (driver/load), Brandon (selection). Procedure: stop the controller/session, connect one known-good externally current-limited LED assembly to J3, then issue the local led on command. Within its two-second window record J1.1, 3.3 V, TP9 gate, J3.1 and J3.2 against GND, plus current through the load using a correct series method. Record control traffic because source commands can end an override. Repeat on every board and with the final cable/load. Recheck T1’s reported negative reading with units and lead positions recorded.

Next run 30 commanded selections with all three targets. Independently record which LED physically lights; require exactly the commanded target. Deliver impacts to selected and unselected targets to check event identity. Acceptance: correct cue in every COM-3 selection; external LED load within the 200 mA design ceiling; no intermittent response. Existing result: intermittent T1/T2 success/failure and command acknowledgement. Status: unresolved reliability. Save led_selection.csv and before/after photos for any repair.

## V04 | Calibration, ADC range and continuity

Owner: Alice, with Ben probing the AFE. Procedure: record fitted gain/threshold; keep final mounted target still; capture cal output and at least 30 s of adc on diagnostics. Record baseline, noise_peak, threshold, min/max, effective sample progress, overflow/drop counters and ready transitions. Repeat after LED switching/radio activity. Probe the conditioned ADC node during center/edge impacts at both intended gains; record voltage extrema and clipping.

Acceptance: firmware’s explicit readiness conditions pass; continuous sampling has no unaccounted discontinuity; measured sensor voltage stays within the chosen ADC measurement range (SNS-5). Configured 20 ksample/s is checked against diagnostic progress rather than assumed. Existing result: ready/not-ready messages, but no complete numerical calibration record. Status: incomplete. Save calibration.csv and adc_samples.csv with sampling interval, units and full setup.

## V05 | Distributed ball-impact detection and ringing

Owner: Alice; a second person records physical truth. Procedure: mark five regions: center and four distributed edge/corner regions. Apply 30 actual table-tennis-ball impacts per target, six per region, on the final mount. Record every attempted impact in physical_impacts.csv and retain misses. Align observer/video truth with local detection and C’s event log using trial/sequence IDs. Count all detections in the 200 ms following the first detection to check ringing. Separate detection failure from deliberate controller rejection of a stale/inactive trial.

Acceptance: at least 27/30 detected per target (SNS-1) and at most one accepted event per physical impact (SNS-2). Report per-target/per-region numerator and denominator; do not pool a weak target into a combined pass. Existing result: responsive piezos and game hits; no spatial truth dataset. Status: not measured. Keyboard/inject events are excluded.

## V06 | False triggers and disturbance

Owners: Alice and Ben. Procedure: run five minutes with the target stationary while LEDs switch and radio traffic continues; tally all unintended hits (PWR-3). In a separately labeled five-minute run, bounce balls on the adjacent bare table and introduce ordinary table vibration without striking the target (SNS-3). Record positions, mounting, threshold, gain, elapsed time and complete event logs. Repeat on each target.

Acceptance: no more than one false hit per specified five-minute test. Existing result: none quantified. Status: planned. Report stationary and adjacent-bounce tests separately in false_triggers.csv.

## Source page 35

## V07 | Radio delivery, latency and restart recovery

Owner: Brandon, with Alice’s timing markers. Procedure A: place C and each target 5 m apart, record room and antenna orientation, perform 100 numbered command/response exchanges and retain the completed linktest log. Count unique acknowledgements, timeouts and duplicates. Acceptance COM-1: at least 99/100 per target. Existing heartbeat messages and zero send-error counters do not establish this denominator.

Procedure B: generate 100 clearly labeled software test events for communication timing, separate from physical sensor tests. Capture target accepted-hit marker and controller receive marker on the same logic analyzer/oscilloscope clock; identify dropped events. Acceptance COM-2: at least 99 arrivals and at least 99% of received events within 50 ms. Record instrument time resolution. Never subtract unsynchronized MCU boot clocks to claim one-way latency, and do not relabel round-trip linktest time as one-way delay.

Procedure C: during a 20-trial diagnostic run reset one target, then observe correct fail/stop/rejoin behavior, preserved prior scores, unchanged other IDs, LEDs off when appropriate and stale-event rejection (COM-4). Separately reset C and document its known volatile-state reset. Existing result: peers online and two-target readiness; no finished linktest count or timing trace. Status: incomplete. Save radio_trials.csv and timing.csv.

## V08 | Classification and complete training modes

Owner: Brandon; Alice verifies detections. Procedure: with all three targets enabled and simulation off, run at least 30 controlled electronic-target impacts mixing selected and unselected targets. Record commanded target, physical target struck, source event and expected/actual classification. Require at least 90% agreement with independent truth. Make separate explicit miss and timeout cases.

Then complete 20 Rapid-Fire activations and 10 serves covering at least three target locations. Check counter conservation, automatic advancement, no duplicate scoring, correct streak behavior and exact end-of-session message. Serve has no automatic time limit in this source; use the physical Miss control for off-target serves that hit no electronic target. Test late/stale events without counting deliberate injections as physical accuracy trials.

Existing result: a displayed 10-correct session with simulation=0, followed by a report of a different run stopping at seven. Status: partial functional evidence; full requirement not established. Save classification.csv, game_sessions.csv and complete serial logs including boot IDs.

## V09 | OLED, buttons and local detection timing

Owners: Brandon (UI), Alice (timing). Procedure: continuity-check the four-wire OLED harness, power it and save detected I2C address. Compare displayed counters/mode/target to serial after correct, wrong, miss and timeout outcomes. Measure 20 display updates using a score-event marker plus optical or display-completion measurement on a common clock; UI-3: all within 250 ms. Press START, MODE and MISS 30 times each at varied speeds and compare physical and debounced logical counts; UI-4: exactly one action per press. Verify mode changes while stopped and start/stop behavior.

For SNS-4, simultaneously capture the conditioned ADC signal and accepted-hit GPIO7 marker for at least 20 physical impacts, recording threshold definition and scope configuration. Require at most 20 ms from first valid threshold crossing to accepted event. Configured sample rate does not replace this measurement. Existing result: OLED identified; button idle readings 1/1/1. Status: performance tests pending. Save buttons.csv and timing.csv.

## Source page 36

## V10 | Final physical assembly

Owners: shared; record actual operator for each measurement. Procedure: photograph each target, sensor bond and enclosure. Measure height at center/edges and hardware; MEC-1: maximum 12.7 mm. Mark the initial outline and apply 20 representative impacts including edges; MEC-2: no attachment release and displacement at most 2 cm after every impact. With the same drop height/ball/setup, record 10 bare-table and 10 target rebound heights; MEC-3: absolute mean difference divided by bare-table mean at most 25%. Check covered electronics, protected edges and strain relief (MEC-4).

Existing result: design and shopping plans; no measured final mechanics. Status: planned. Save mechanics.csv, raw video/photos and measurement geometry. Re-run sensor checks after changing the plate, adhesive or mount.

Reporting a result For each procedure, retain the original result even if it fails. Add a separate dated rework entry and repeated test. State pass/fail/partial/blocked, exact numerator/denominator or extrema, uncertainty and the file that supports it. Use a graph only when data exist; labeled empty forms are preferable to invented plots.
