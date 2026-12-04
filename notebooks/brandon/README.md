# Brandon Dang — Individual lab notebook

ECE 445 · Team 22 · Fall 2026

**Status:** Retrospective author-review draft. Original reconstruction recorded November 29, 2026; converted to Markdown December 4, 2026. Historical date anchors are retained; they are not Git commit dates. Confirm individual contributions and dates before submission.

[Team chronology](../shared/README.md) · [Design calculations and figures](../shared/design.md) · [Verification procedures](../shared/verification.md) · [Evidence and sources](../shared/evidence.md) · [New entry template](../../templates/session.md)

Source: [Notebook review, pages 5–8](../../evidence/notebook-review.pdf#page=5). References to older companion files in the original entries are historical; see the evidence index for what is actually included here.

ECE 445, Team 22 | bd16 | Fall 2026 Record entered: November 29, 2026. Historical work dates are stated below.

Responsibility: Parts procurement; controller firmware, scoring/UI logic, Arduino integration and system debugging.

Relationship to teammates: Alice’s detector supplies physical-hit events; Ben’s assembled boards and power/LED paths supply the hardware interface. Controller work must preserve target identity, trial identity and the distinction between a sensed event and a scored result.

This is an author-review draft reconstructed from team history. Statements about shared experiments remain team observations unless the available record identifies the operator. Add the exact action you performed and a file, measurement or meeting reference before submitting. Later source-review calculations are labeled as such. The shared chronology, design notes and evidence index are part of this notebook by reference.

**Embedded evidence note (December 4, 2026):** The photos and diagrams below are attached to related entries for reference. Capture dates and operators are not inferred from their placement. Supporting records are excerpts of the shared retrospective, not recovered raw logs. The local source files are unchanged extracts from the supplied configured firmware ZIP, not evidence of the exact flashed binaries.

## E01 | Project concept and scope

**Historical date anchor:** 2026-09-06 (message date)

**Objective.** Define the controller’s role in independent placement practice.

**Work and evidence.** The project record establishes three targets and one controller. My later assigned software scope is mode selection, target selection, scoring and user interaction. Exact proposal edits attributable to me are not available.

**Engineering reasoning / interface.** A central game state prevents each target from independently deciding the score. Local detection remains at the target; source target ID determines correct versus wrong classification. Figure 1 records this boundary.

**Next action.** Attach the original proposal portion and any design alternatives I personally evaluated.

**Evidence:** Shared entry E01; [S1], [S3]; Figure 1; decision D01.

**Supporting record (shared retrospective):**

> The project was identified as three electronic targets plus a central controller, with Ben Seo, Alice Xu and Brandon Dang. The later design document formalized local piezo sensing, illuminated target cues, wireless events and two modes: Rapid-Fire and Serve Accuracy. Procurement and implementation were shared across the team.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![System architecture — redrawn design diagram, not a full-system test.](figures/architecture.png)

*Figure 1. System architecture — redrawn design diagram, not a full-system test.*

## E05 | Breadboard output and input debugging

**Historical date anchor:** 2026-10-11 (local message date)

**Objective.** Separate physical input recognition from game-state eligibility.

**Work and evidence.** The breadboard conversation reported pressed mask = 1 followed by an ignored-no-active-target response. It also considered entering 1/2/3 from the serial terminal. A repaired input test is not documented.

**Engineering reasoning / interface.** The controller must reject a hit outside an active trial, yet show enough diagnostics to distinguish this from wiring failure. Software-injected hits can validate transitions but must be excluded from sensor-performance results.

**Next action.** Repeat an idle/active/stale-hit test and save state, target ID and outcome together.

**Evidence:** Shared entry E05; [S1]; serial/01_breadboard_and_upload_errors.txt; D04.

**Supporting record (shared retrospective):**

> The team reported correct serial outputs while LEDs did not light. Later, a button press produced pressed mask = 1 but was ignored because there was no active target. Typing 1/2/3 in the serial interface was considered as a fallback while retaining start/mode buttons. The record does not include a final repaired breadboard wiring photo or measured pass rate.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E08 | UART connection error changes after wire swap

**Historical date anchor:** 2026-11-03 (message date)

**Objective.** Establish reliable Arduino-to-PCB communication.

**Work and evidence.** The shared upload log changed from no serial data to invalid packet 0x61 after TX/RX were swapped. Arduino/programming and debugging are within my reported responsibilities, but the messages do not name the wire-swap operator.

**Engineering reasoning / interface.** Compile, bootloader connection, flash writing and application startup are separate milestones. The board UART is GPIO43 TX / GPIO44 RX and requires a common ground and compatible signal levels.

**Next action.** Record the final cable mapping and successful upload for each board, not just the selected IDE port.

**Evidence:** Shared entry E08; [S1], [S7]; serial/01_breadboard_and_upload_errors.txt; I04.

**Supporting record (shared retrospective):**

> Upload failed with No serial data received. After TX/RX were swapped, the error changed to Invalid head of packet (0x61). That is evidence that the observed failure changed, not evidence of a completed upload. The setup used the custom PCB and USB-UART programming path.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

![UART programming and power domains — redrawn wiring guide.](figures/programming.png)

*Figure 2. UART programming and power domains — redrawn wiring guide.*

## E10 | Libraries, programming and normal boot

**Historical date anchor:** November, after initial UART debugging; exact successful-upload date unconfirmed

**Objective.** Make the application build and start on the Mac.

**Work and evidence.** Missing GFX and SSD1306 headers appeared sequentially. Later flash writes passed hash verification. A boot-with-BOOT-held sequence left the chip waiting for download.

**Engineering reasoning / interface.** The source requires both graphics libraries; the USB-UART path is separate from native USB CDC. After programming, BOOT must be released for normal execution. A working upload alone does not demonstrate scoring.

**Next action.** Archive exact sketch/configuration and dependency versions with the normal boot log.

**Evidence:** Shared entry E10; [S1], [S5], [S6]; serial/02_flash_success_and_download_mode.txt; I04.

**Supporting record (shared retrospective):**

> Missing Adafruit_GFX.h was followed by missing Adafruit_SSD1306.h; these are different dependencies. A later upload connected to an ESP32-S3, wrote bootloader, partition data and application, and verified hashes. The application write reported 453,952 bytes from 273,266 compressed bytes in 24.4 s. Holding BOOT during reset afterward produced DOWNLOAD(USB/UART0) and waiting for download.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E13 | Two-target configuration and missing T1 power

**Historical date anchor:** 2026-11-27 (online-event message date); configuration build 18:07:13

**Objective.** Integrate C, T1 and T2.

**Work and evidence.** C was configured with two targets and MAC 10:20:BA:1D:F6:C4. The missing HELLO from T1 was traced in the team record to disconnected power; both targets subsequently came online.

**Engineering reasoning / interface.** The start gate should require recent peers, calibration readiness, no target fault and synchronization to the current controller boot epoch. A target appearing online is only one part of that gate.

**Next action.** Save linktest completion and status immediately before starting. Keep the two-target configuration explicit until T3 is verified.

**Evidence:** Shared entry E13; [S1], [S5]; serial/04_missing_peer_and_online.txt; I06.

**Supporting record (shared retrospective):**

> C printed role=CONTROLLER, targets=2 and MAC 10:20:BA:1D:F6:C4. Initially PEER 1 had boot=0 and synced=0; linktest refused because target 1 had no recent HELLO. The user found T1 was not powered. After applying power/resetting the targets, both appeared online, initially with ADC ready=0.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E15 | ADC readiness versus radio synchronization

**Historical date anchor:** 2026-11-27 (message date)

**Objective.** Resolve a target-readiness mismatch without corrupting game state.

**Work and evidence.** T2 was recently heard and synchronized while still reported ready=0. A local calibration-ready message did not establish that C had accepted a ready update. Later both targets printed ready.

**Engineering reasoning / interface.** The firmware review separates sensor readiness from radio reachability. My controller-side evidence should include peer boot/epoch, freshness and fault flags; Alice’s sensor evidence should include raw calibration and ADC continuity.

**Next action.** Capture both sides of the same occurrence and correlate by boot/trial IDs. Do not claim a particular ADC fault without its diagnostic line.

**Evidence:** Shared entry E15; [S1], [S5]; serial/05_led_and_readiness.txt; code annotation C02; I08.

**Supporting record (shared retrospective):**

> C repeatedly showed T2 ready=0, fault=0, synced=1 with recent messages, while T1 was ready. The user reported a local calibration-ready message but C still showed not ready. Later both targets printed online with ADC ready=1. The raw baseline/noise/min/max calibration line was not preserved.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E16 | Ten-result session and premature termination

**Historical date anchor:** After the Nov. 27 integration sequence; exact test times unconfirmed

**Objective.** Check scoring and explain the shortened run.

**Work and evidence.** The provided status shows 10 correct results with simulation=0; the user then reported a run stopping at seven. Later status had zero counters and RAPID/IDLE. The exact stop/restart line was not saved.

**Engineering reasoning / interface.** Equation 6 explains displayed accuracy. Source review shows 10 Serve trials and 20 Rapid trials, volatile counters and explicit fault/stop states. Ten correct game results are not independent proof of 90% physical detection.

**Next action.** Capture uninterrupted output, use a manual truth tally, compare boot IDs and coordinate power measurements with Ben.

**Evidence:** Shared entry E16; [S1], [S5]; serial/06_session_and_reset.txt; Eq. 6; I09.

**Supporting record (shared retrospective):**

> One Serve status showed C=10, W=0, MISS=0, TIMEOUT=0, TOTAL=10, ACC=100.0%, STREAK=10, BEST=10 and simulation=0. The user reported a later run stopping at seven. A later status showed RAPID/IDLE, trial=0 and all counters zero; C info reported reset reason=1. The supply label was 5 V / 2 A.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E17 | Third target deferred; controller/OLED adaptation

**Historical date anchor:** After multi-board programming; exact dates unconfirmed

**Objective.** Integrate display and physical controls while retaining serial diagnostics.

**Work and evidence.** The selected OLED is a 128x64 SSD1306 STEMMA QT board. Wiring must fan out from J5 to named display pins. Full display/button acceptance records are missing.

**Engineering reasoning / interface.** Display.cpp scans 0x3C/0x3D and returns safely if the OLED is absent. START/MODE/MISS are active-low GPIO10/9/8. Preserving serial access allows core integration before the display harness is finished.

**Next action.** Verify score agreement between serial and OLED and exactly 30 logical actions for 30 physical presses per button.

**Evidence:** Shared entry E17; [S1], [S5], [S9]; Figures 6-7; I10-I11.

**Supporting record (shared retrospective):**

> T3 upload returned invalid packet 0x68 and the user deferred it, using the fourth PCB as C. The OLED had eight labeled header positions and a back label identifying a 0.96-inch 128x64 SSD1306 with default I2C. A later request sought a four-position 2.54 mm housing and socket-contact harness because ordinary jumper wires were unavailable.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![Original OLED front photograph; capture date unknown.](figures/oled-front.png)

*Figure 3. Original OLED front photograph; capture date unknown.*

![Original OLED back photograph showing module identification; capture date unknown.](figures/oled-back.png)

*Figure 4. Original OLED back photograph showing module identification; capture date unknown.*

![Assembled controller PCB marked C, with OLED/button connections visible; capture date unconfirmed.](figures/controller-pcb.jpeg)

*Figure 5. Assembled controller PCB marked C, with OLED/button connections visible; capture date unconfirmed.*

![External button assembly photograph; capture date unconfirmed.](figures/button-assembly.jpeg)

*Figure 6. External button assembly photograph; capture date unconfirmed.*

![Powered OLED bench photograph from presentation slide 9, showing idle session information; not a full UI acceptance test.](figures/powered-oled.jpeg)

*Figure 7. Powered OLED bench photograph from presentation slide 9, showing idle session information; not a full UI acceptance test.*

## E19 | Notebook reconstruction and source reconciliation

**Historical date anchor:** 2026-11-29 (recording and source-review date)

**Objective.** Review controller logic and record remaining work honestly.

**Work and evidence.** The v1.1 source was inspected in this assisted November 29 review. Game.h rejects inactive/stale hits, ends at the configured count and tracks correct/wrong/miss/timeout separately. App.cpp uses preparation/activation acknowledgements and boot/trial identifiers.

**Engineering reasoning / interface.** The state diagram and code annotations document the design without claiming hardware proof. The source archive’s test report is software-only and is not a new test I performed.

**Next action.** Confirm my own modifications in Git, finish classification/mode tests and use measured results in the final presentation.

**Evidence:** Shared entry E19; [S1]-[S9]; rubric mapping; source_manifest.csv.

**Supporting record (shared retrospective):**

> The notebook rubric, live course calendar, supplied PCB package, design document, v1.1 firmware and available logs/photos were reviewed. The PCB archive contains legacy C3 wording and a C3 compile guard in Bringup.ino while pinmap.h describes S3, and old net suffixes conflict with current GPIO names. The v1.1 application source and reported boot logs agree on GPIO1 sensor, GPIO6 LED, GPIO4/5 I2C and GPIO10/9/8 buttons.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

**Firmware source evidence (local copies):**

[App.cpp](evidence/App.cpp) · [Game.h](evidence/Game.h) · [Display.cpp](evidence/Display.cpp) · [Radio.cpp](evidence/Radio.cpp) · [Radio.h](evidence/Radio.h) · [Config.h](evidence/Config.h)

[Complete three-target configuration archive](../../evidence/configured-firmware.zip)

![Game state transitions — reconstructed from firmware, not a hardware test.](figures/game-state.png)

*Figure 8. Game state transitions — reconstructed from firmware, not a hardware test.*

## E20 | Third target confirmed working

**Log date:** 2026-11-29 (current user message). Objective: update integration status.

The user confirmed that T3 is now working. This closes the earlier lack of any functional confirmation; the operator and repair details were not supplied. Preserve the earlier failure entries, then add the actual T3 configuration and repair record. The next milestone is a documented C + T1 + T2 + T3 acceptance run, including independent physical ground truth. See shared entry E20.


**Supporting record (shared retrospective):**

> The user confirmed: "T3 is now confirmed working" and instructed that chat-message dates be used as the date logs because separate session dates are unavailable. This supersedes the earlier deferred-T3 status. The repair steps, T3 MAC, final firmware configuration and quantitative full-system results were not included in the update.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

Completion plan Before the scheduled final demo, finish C/T1/T2 logs and resolve interruptions with Ben and Alice; verify the now-working T3 identity and include it in the final configuration. Lead the 30-event classification truth table and the 20-Rapid/10-Serve mode runs. Compare OLED and serial statistics. For December 7-9, assemble measured plots, exact software revisions and final report evidence. Review and submit this notebook by December 10.

Author review and next entry Review status: Pending author confirmation. Add: actual work dates, personal code edits or solder rework, measurement operator, TA comments and resulting actions. Preserve corrections as dated additions. Use the session template for every remaining work session.

---

[Add the next dated session using this template](../../templates/session.md).
