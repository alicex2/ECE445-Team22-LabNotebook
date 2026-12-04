# Alice Xu — Individual lab notebook

ECE 445 · Team 22 · Fall 2026

**Status:** Retrospective author-review draft. Original reconstruction recorded November 29, 2026; converted to Markdown December 4, 2026. Historical date anchors are retained; they are not Git commit dates. Confirm individual contributions and dates before submission.

[Team chronology](../shared/README.md) · [Design calculations and figures](../shared/design.md) · [Verification procedures](../shared/verification.md) · [Evidence and sources](../shared/evidence.md) · [New entry template](../../templates/session.md)

Source: [Notebook review, pages 13–16](../../evidence/notebook-review.pdf#page=13). References to older companion files in the original entries are historical; see the evidence index for what is actually included here.

ECE 445, Team 22 | alicex2 | Fall 2026 Record entered: November 29, 2026. Historical work dates are stated below.

Responsibility: Parts procurement, Arduino sensor firmware, piezo acquisition, calibration and hit detection.

Relationship to teammates: Ben supplies assembled sensor hardware and stable power; Brandon consumes eligible hit messages in the controller. Sensor detections, transmitted events and scored trials must be logged separately to locate failures.

This is an author-review draft reconstructed from team history. Statements about shared experiments remain team observations unless the available record identifies the operator. Add the exact action you performed and a file, measurement or meeting reference before submitting. Later source-review calculations are labeled as such. The shared chronology, design notes and evidence index are part of this notebook by reference.

**Embedded evidence note (December 4, 2026):** The photos and diagrams below are attached to related entries for reference. Capture dates and operators are not inferred from their placement. Supporting records are excerpts of the shared retrospective, not recovered raw logs. The local source files are unchanged extracts from the supplied configured firmware ZIP, not evidence of the exact flashed binaries.

## E01 | Project concept and scope

**Historical date anchor:** 2026-09-06 (message date)

**Objective.** Define how physical impacts enter the scoring system.

**Work and evidence.** The selected concept uses piezo sensing at each target and sends compact digital events to the controller. My later technical scope focuses on sampling and hit qualification. Exact early circuit edits attributable to me are not available.

**Engineering reasoning / interface.** Local analog acquisition reduces long high-impedance runs. The detector must handle either pulse polarity, ringing and variations in where a ball lands, while preserving a single event per impact.

**Next action.** Attach the sensor requirements and any options I personally compared.

**Evidence:** Shared entry E01; [S1], [S3]; Figure 1; decision D01.

**Supporting record (shared retrospective):**

> The project was identified as three electronic targets plus a central controller, with Ben Seo, Alice Xu and Brandon Dang. The later design document formalized local piezo sensing, illuminated target cues, wireless events and two modes: Rapid-Fire and Serve Accuracy. Procurement and implementation were shared across the team.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![System architecture — redrawn design diagram, not a full-system test.](figures/architecture.png)

*Figure 1. System architecture — redrawn design diagram, not a full-system test.*

## E03 | Design review and routing iterations

**Historical date anchor:** 2026-10-02 / 2026-10-07 (document/artifact dates)

**Objective.** Relate the analog front end to a measurable detector requirement.

**Work and evidence.** The design document specifies a biased/clamped MCP6002 path, selectable gain, a 6.8 kohm / 15 kohm divider and 4.7 nF filter. The notebook recomputes the nominal values on November 29.

**Engineering reasoning / interface.** Equations 1-4 give 0.688 divider gain, about 1.135 V quiet ADC bias and a 7.24 kHz pole. These are model predictions; actual ADC min/max, noise and sampling continuity still need measurements.

**Next action.** Measure quiet baseline and impact excursions on the assembled revision before choosing threshold/gain.

**Evidence:** Shared entry E03; [S3], [S4]; I01; Figure 2.

**Supporting record (shared retrospective):**

> The design document specified at least 27 detections from 30 ball impacts per target, at least 90% correct/wrong-target classification, 20 Rapid-Fire activations and 10 serves over three locations. The supplied Rev C trial archive records keepout/drill changes, UART route edits and deletion of an ADC1_SPARE segment implicated in shorts. It remains marked not approved for fabrication.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![KiCad layout photograph, marked Rev B review; capture date unconfirmed.](figures/pcb-layout.jpeg)

*Figure 2. KiCad layout photograph, marked Rev B review; capture date unconfirmed.*

## E05 | Breadboard output and input debugging

**Historical date anchor:** 2026-10-11 (local message date)

**Objective.** Separate a physical input from an accepted hit.

**Work and evidence.** A breadboard press was visible as mask 1 but rejected with no active target. Serial-injected inputs were considered while debugging. These are controller/button observations, not piezo-detection measurements.

**Engineering reasoning / interface.** Sensor qualification and game eligibility belong to different layers. My sensing tests should save raw/deviation values even when the controller deliberately rejects an event outside the active trial.

**Next action.** Create a known physical-impact test with the trial state logged, and exclude keyboard events from the detection numerator.

**Evidence:** Shared entry E05; [S1]; serial/01_breadboard_and_upload_errors.txt; D04.

**Supporting record (shared retrospective):**

> The team reported correct serial outputs while LEDs did not light. Later, a button press produced pressed mask = 1 but was ignored because there was no active target. Typing 1/2/3 in the serial interface was considered as a fallback while retaining start/mode buttons. The record does not include a final repaired breadboard wiring photo or measured pass rate.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E09 | Progress status and ownership

**Historical date anchor:** 2026-11-04 (message date)

**Objective.** Establish the supported sensor progress milestone.

**Work and evidence.** On November 4, the team reported one working PCB with a piezo sensor. Parts ordering and Arduino work are my reported responsibilities; no quantitative sensor characterization accompanied that statement.

**Engineering reasoning / interface.** The observation establishes an initial responsive path, not reliable detection across a plate. Ground-truth impacts at center/edge/corner are needed to set a meaningful detection rate.

**Next action.** Record a baseline/noise capture and the first 30-impact spatial trial for each target.

**Evidence:** Shared entry E09; [S1]; individual notebooks; feedback F01.

**Supporting record (shared retrospective):**

> The user stated that one PCB was working with the piezo sensor. Ben handled soldering, ordering and debugging; Alice handled ordering and Arduino work; Brandon handled ordering, Arduino work and debugging. Later report planning divided sensor firmware from controller/scoring work.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E10 | Libraries, programming and normal boot

**Historical date anchor:** November, after initial UART debugging; exact successful-upload date unconfirmed

**Objective.** Keep sensor firmware dependencies and build settings reproducible.

**Work and evidence.** The program needed Adafruit GFX and SSD1306 dependencies even while work centered on the sensor. Later programming succeeded and the normal boot procedure was clarified.

**Engineering reasoning / interface.** Source configuration must identify the ESP32-S3 target, actual flash size and UART path. A compiled sketch cannot establish that acquisition is running at its configured sample rate.

**Next action.** Save library/core versions and the adc on sample-progress and overflow diagnostics alongside the source hash.

**Evidence:** Shared entry E10; [S1], [S5], [S6]; serial/02_flash_success_and_download_mode.txt; I04.

**Supporting record (shared retrospective):**

> Missing Adafruit_GFX.h was followed by missing Adafruit_SSD1306.h; these are different dependencies. A later upload connected to an ESP32-S3, wrote bootloader, partition data and application, and verified hashes. The application write reported 453,952 bytes from 273,266 compressed bytes in 24.4 s. Holding BOOT during reset afterward produced DOWNLOAD(USB/UART0) and waiting for download.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

![UART programming and power domains — redrawn wiring guide.](figures/programming.png)

*Figure 3. UART programming and power domains — redrawn wiring guide.*

## E11 | Local firmware and physical board identity

**Historical date anchor:** Firmware build anchor: 2026-11-25 19:08:32; execution date unconfirmed

**Objective.** Compare local boards before radio integration.

**Work and evidence.** The local firmware printed threshold=200 and ADC GPIO1. The second board initially still had LOCAL_TEST/ID1 even though it was intended to be T2; its flash capacity differed from the first board.

**Engineering reasoning / interface.** Identical detector code can run on differently configured boards. Board identity and role need to be correct before interpreting which physical sensor generated an event. A threshold

is in raw ADC counts, not force or volts.

**Next action.** Confirm T2 role/ID after upload and record each board’s calibration independently.

**Evidence:** Shared entry E11; [S1], [S5]; serial/03_board_identity.txt; Table 1; I05.

**Supporting record (shared retrospective):**

> The local board printed MAC 10:20:BA:10:54:80, 4,194,304 flash bytes and zero PSRAM. Another board printed MAC 70:04:1D:AF:6C:38, 16,777,216 flash bytes and zero PSRAM, but initially still had role=LOCAL_TEST and target_id=1. The settings included threshold 200, channel 1, 3,000 ms rapid window and 600 ms gap.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E15 | ADC readiness versus radio synchronization

**Historical date anchor:** 2026-11-27 (message date)

**Objective.** Investigate READY loss and calibration evidence.

**Work and evidence.** T2 was synchronized to C while ready=0. A local ready message and later online-ready messages were reported, but raw baseline/noise/min/max values were not preserved.

**Engineering reasoning / interface.** Source review shows a 40,000-sample nominal calibration, threshold-relative noise test, rail checks and readiness invalidation after ADC discontinuity. Those mechanisms provide testable hypotheses; none is proven as the historical root cause.

**Next action.** Capture calibration and continuous diagnostics together with C status; identify whether ready changes, sample counts stall or overflow increases.

**Evidence:** Shared entry E15; [S1], [S5]; serial/05_led_and_readiness.txt; code annotation C02; I08.

**Supporting record (shared retrospective):**

> C repeatedly showed T2 ready=0, fault=0, synced=1 with recent messages, while T1 was ready. The user reported a local calibration-ready message but C still showed not ready. Later both targets printed online with ADC ready=1. The raw baseline/noise/min/max calibration line was not preserved.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E16 | Ten-result session and premature termination

**Historical date anchor:** After the Nov. 27 integration sequence; exact test times unconfirmed

**Objective.** Distinguish player score from sensor verification.

**Work and evidence.** One session displayed 10 correct of 10, simulation=0; a later run stopped at seven. No independent list of physical impacts was supplied.

**Engineering reasoning / interface.** A score log omits undetected impacts unless another observer records them. Equation 6 separates detection rate, classification agreement and displayed game accuracy. All three need their own denominator.

**Next action.** Use synchronized physical truth and event logs for 30 impacts per target; record missed and duplicate events without deleting failures.

**Evidence:** Shared entry E16; [S1], [S5]; serial/06_session_and_reset.txt; Eq. 6; I09.

**Supporting record (shared retrospective):**

> One Serve status showed C=10, W=0, MISS=0, TIMEOUT=0, TOTAL=10, ACC=100.0%, STREAK=10, BEST=10 and simulation=0. The user reported a later run stopping at seven. A later status showed RAPID/IDLE, trial=0 and all counters zero; C info reported reset reason=1. The supply label was 5 V / 2 A.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E17 | Third target deferred; controller/OLED adaptation

**Historical date anchor:** After multi-board programming; exact dates unconfirmed

**Objective.** Coordinate final sensor mounting with the physical target.

**Work and evidence.** Mechanical build plans included an under-plate piezo and protected electronics. T3 was deferred in that historical integration sequence; E20 records the later working confirmation. The final plate material, bond and installed dimensions are not documented.

**Engineering reasoning / interface.** Sensor coupling changes the waveform, so calibration on a loose element cannot automatically transfer to the final plate. Wiring strain and enclosure vibration can produce false triggers.

**Next action.** Repeat baseline, distributed impacts and adjacent-bounce tests after final mounting, not only on the bare PCB.

**Evidence:** Shared entry E17; [S1], [S5], [S9]; Figures 6-7; I10-I11.

**Supporting record (shared retrospective):**

> T3 upload returned invalid packet 0x68 and the user deferred it, using the fourth PCB as C. The OLED had eight labeled header positions and a back label identifying a 0.96-inch 128x64 SSD1306 with default I2C. A later request sought a four-position 2.54 mm housing and socket-contact harness because ordinary jumper wires were unavailable.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![Assembled controller PCB marked C, with OLED/button connections visible; capture date unconfirmed.](figures/controller-pcb.jpeg)

*Figure 4. Assembled controller PCB marked C, with OLED/button connections visible; capture date unconfirmed.*

## E19 | Notebook reconstruction and source reconciliation

**Historical date anchor:** 2026-11-29 (recording and source-review date)

**Objective.** Annotate detector design and future verification.

**Work and evidence.** The archived ImpactDetector.h and Sensor.cpp were inspected during this assisted review. They contain continuous ADC acquisition, two-sample threshold qualification, 200 ms lockout and 20 ms quiet rearm. The software-only test report is archived but was not rerun as part of this notebook.

**Engineering reasoning / interface.** The configured 20 ksample/s gives 50 microseconds per sample. Sample-domain thresholds and timers are design settings; real latency includes buffering and software handling. GPIO7 markers measured on a shared instrument clock can separate sensing and radio delays.

**Next action.** Add actual sample-rate, waveform, detection/false-trigger and latency results, with instrument configuration and raw files.

**Evidence:** Shared entry E19; [S1]-[S9]; rubric mapping; source_manifest.csv.

**Supporting record (shared retrospective):**

> The notebook rubric, live course calendar, supplied PCB package, design document, v1.1 firmware and available logs/photos were reviewed. The PCB archive contains legacy C3 wording and a C3 compile guard in Bringup.ino while pinmap.h describes S3, and old net suffixes conflict with current GPIO names. The v1.1 application source and reported boot logs agree on GPIO1 sensor, GPIO6 LED, GPIO4/5 I2C and GPIO10/9/8 buttons.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

**Firmware source evidence (local copies):**

[ImpactDetector.h](evidence/ImpactDetector.h) · [Sensor.cpp](evidence/Sensor.cpp) · [Sensor.h](evidence/Sensor.h) · [Config.h](evidence/Config.h)

[Complete three-target configuration archive](../../evidence/configured-firmware.zip)

![Calculated ADC RC filter response normalized to DC gain; not measured data.](figures/adc-filter.png)

*Figure 5. Calculated ADC RC filter response normalized to DC gain; not measured data.*

## E20 | Third target confirmed working

**Log date:** 2026-11-29 (current user message). Objective: update integration status.

The user confirmed that T3 is now working. This closes the earlier lack of any functional confirmation; the operator and repair details were not supplied. Preserve the earlier failure entries, then add the actual T3 configuration and repair record. The next milestone is a documented C + T1 + T2 + T3 acceptance run, including independent physical ground truth. See shared entry E20.


**Supporting record (shared retrospective):**

> The user confirmed: "T3 is now confirmed working" and instructed that chat-message dates be used as the date logs because separate session dates are unavailable. This supersedes the earlier deferred-T3 status. The repair steps, T3 MAC, final firmware configuration and quantitative full-system results were not included in the update.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

Completion plan Complete per-board calibration captures and inspect ADC continuity first. After hardware stabilization, run 30 distributed ball impacts per target, ringing/duplicate checks and five-minute noise tests. Coordinate synchronized timing with Brandon and rail/AFE scope measurements with Ben. Repeat after final mechanical mounting; archive raw CSVs and plots with the exact source revision before the December 10 notebook deadline.

Author review and next entry Review status: Pending author confirmation. Add: actual work dates, personal code edits or solder rework, measurement operator, TA comments and resulting actions. Preserve corrections as dated additions. Use the session template for every remaining work session.

---

[Add the next dated session using this template](../../templates/session.md).
