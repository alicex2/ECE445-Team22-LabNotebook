# Ben Seo — Individual lab notebook

ECE 445 · Team 22 · Fall 2026

**Status:** Retrospective author-review draft. Original reconstruction recorded November 29, 2026; converted to Markdown December 4, 2026. Historical date anchors are retained; they are not Git commit dates. Confirm individual contributions and dates before submission.

[Team chronology](../shared/README.md) · [Design calculations and figures](../shared/design.md) · [Verification procedures](../shared/verification.md) · [Evidence and sources](../shared/evidence.md) · [New entry template](../../templates/session.md)

Source: [Notebook review, pages 9–12](../../evidence/notebook-review.pdf#page=9). References to older companion files in the original entries are historical; see the evidence index for what is actually included here.

ECE 445, Team 22 | seo58 | Fall 2026 Record entered: November 29, 2026. Historical work dates are stated below.

Responsibility: Parts procurement, PCB assembly and soldering, hardware bring-up and debugging.

Relationship to teammates: Alice needs a correctly powered, biased and filtered sensor path. Brandon needs a stable controller supply, UART and LED output stage. Hardware changes must be recorded so firmware failures are not confused with assembly faults.

This is an author-review draft reconstructed from team history. Statements about shared experiments remain team observations unless the available record identifies the operator. Add the exact action you performed and a file, measurement or meeting reference before submitting. Later source-review calculations are labeled as such. The shared chronology, design notes and evidence index are part of this notebook by reference.

**Embedded evidence note (December 4, 2026):** The photos and diagrams below are attached to related entries for reference. Capture dates and operators are not inferred from their placement. Supporting records are excerpts of the shared retrospective, not recovered raw logs. The local source files are unchanged extracts from the supplied configured firmware ZIP, not evidence of the exact flashed binaries.

## E02 | PCB drafts and component review

**Historical date anchor:** 2026-09-24 to 2026-09-25 (artifact/message dates)

**Objective.** Check that ordered parts match electrical and mechanical design needs.

**Work and evidence.** The Rev B review compared part numbers and footprints but did not run native KiCad checks. The team later received regulators, op amps, MOSFETs, diodes, capacitors and piezos. Ordering is a confirmed broad responsibility; exact purchase actions per person are not recorded.

**Engineering reasoning / interface.** A matching MPN is only one check. Package pinout, polarity, fuse behavior, effective ceramic capacitance and regulator thermal loading remain separate issues.

**Next action.** Attach actual receipts/BOM revisions and mark substitutions, quantities, package checks and unresolved availability.

**Evidence:** Shared entry E02; [S4]; archived VALIDATION_SUMMARY; D02; issue I01.

**Supporting record (shared retrospective):**

> A Rev A package was produced September 24. A September 25 review aligned a Rev B design with component part numbers and reported independent connectivity/geometry checks. Its validation summary explicitly excludes native KiCad ERC/DRC, zone refill, Gerber export and hardware testing. Fuse/load selection and regulator heating remained review items.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![KiCad layout photograph, marked Rev B review; capture date unconfirmed.](figures/pcb-layout.jpeg)

*Figure 1. KiCad layout photograph, marked Rev B review; capture date unconfirmed.*

## E03 | Design review and routing iterations

**Historical date anchor:** 2026-10-02 / 2026-10-07 (document/artifact dates)

**Objective.** Track PCB revision and routing risk before assembly.

**Work and evidence.** The supplied Rev C trial files include routing changes and explicit fabrication blockers. They are not proof of the revision actually ordered. The physical-board photo says Rev B, while source package names include Rev C.

**Engineering reasoning / interface.** A source-file title, copper revision and silkscreen can disagree. The as-built record must connect manufactured boards to final Gerbers and any trace cuts or jumpers.

**Next action.** Recover the fabrication order/export and native DRC; photograph both board faces and map all rework.

**Evidence:** Shared entry E03; [S3], [S4]; I01; Figure 2.

**Supporting record (shared retrospective):**

> The design document specified at least 27 detections from 30 ball impacts per target, at least 90% correct/wrong-target classification, 20 Rapid-Fire activations and 10 serves over three locations. The supplied Rev C trial archive records keepout/drill changes, UART route edits and deletion of an ADC1_SPARE segment implicated in shorts. It remains marked not approved for fabrication.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

## E06 | Parts arrival, soldering and staged bring-up

**Historical date anchor:** 2026-10-21 and 2026-10-28 (message dates)

**Objective.** Populate and inspect the universal PCB.

**Work and evidence.** Brandon’s November 4 message identifies me as the soldering lead. The team earlier listed missing components/connectors during partial assembly. Specific soldering dates and individual rail readings were not saved.

**Engineering reasoning / interface.** Populate/test functional blocks in order. In the supplied BOM R16 is 10 ohms, R7 is 100 ohms and C2/C4 are 100 nF. Missing ADC-divider components or analog-rail feed resistors invalidate a sensor test even if the MCU boots.

**Next action.** Fill the board assembly traveler, including U1 orientation, bridges/opens, resistor values, connector polarity and before/after photographs.

**Evidence:** Shared entry E06; [S1], [S4]; Ben notebook; I02.

**Supporting record (shared retrospective):**

> Received parts included AP2112M-3.3TRG1, MCP6002-I/SN, AO3400A, SS14, BAT54S, a resettable fuse, ceramic capacitors and AB2036B piezos. Ben was later identified as the soldering lead. One partial-population report listed SW1/SW2, R24/R25/R16/R23/R7, JP1, J1-J7 and test points as not yet fitted.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![Assembled controller PCB marked C, with OLED/button connections visible; capture date unconfirmed.](figures/controller-pcb.jpeg)

*Figure 2. Assembled controller PCB marked C, with OLED/button connections visible; capture date unconfirmed.*

## E07 | Power and UART voltage-domain confusion

**Historical date anchor:** Before initial successful ESP32 upload; exact date unconfirmed

**Objective.** Identify the actual source of the 5 V concern.

**Work and evidence.** The initial U2-failure suspicion was later corrected by the user, who identified the USB-UART connection as the source. Exact measurements and adapter model are unavailable.

**Engineering reasoning / interface.** J1 power and J4 serial logic serve different purposes. A 5 V adapter VCC wire must not be connected to the 3.3 V rail. A UART series resistor alone does not make a 5 V TX signal compatible.

**Next action.** Record regulator input/output and adapter TX voltage against common ground, plus the cable part number and pin mapping.

**Evidence:** Shared entry E07; [S1], [S4], [S8]; Figure 2; I03.

**Supporting record (shared retrospective):**

> The user initially reported U2 outputting 5 V, then clarified that U2 worked and the computer/USB-UART connection was introducing 5 V on a line expected to be 3.3 V. No exact probe-node pair or meter photograph was supplied. Questions about changing USB voltage in software followed.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![UART programming and power domains — redrawn wiring guide.](figures/programming.png)

*Figure 3. UART programming and power domains — redrawn wiring guide.*

## E09 | Progress status and ownership

**Historical date anchor:** 2026-11-04 (message date)

**Objective.** Report hardware progress and define the next acceptance gate.

**Work and evidence.** By November 4 the team reported one PCB working with a piezo sensor. My documented contribution includes assembly, ordering and debugging. No per-board completed verification sheet is present.

**Engineering reasoning / interface.** One working board is useful evidence for initial bring-up, but assembly variability makes testing each additional board necessary. Sensor, regulator, UART and LED paths should each have a check.

**Next action.** Use the same known-good supply and peripherals when comparing boards; record board ID and exact differences.

**Evidence:** Shared entry E09; [S1]; individual notebooks; feedback F01.

**Supporting record (shared retrospective):**

> The user stated that one PCB was working with the piezo sensor. Ben handled soldering, ordering and debugging; Alice handled ordering and Arduino work; Brandon handled ordering, Arduino work and debugging. Later report planning divided sensor firmware from controller/scoring work.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E14 | Target LED test and intermittent cue behavior

**Historical date anchor:** 2026-11-27 (related message date)

**Objective.** Isolate intermittent LED illumination.

**Work and evidence.** The shared record alternated between T1 and T2 LED failures while piezos still registered. A local LED command was accepted without immediate visible light, then later reported working. The specific repair was not recorded.

**Engineering reasoning / interface.** J3.2 is a switched MOSFET return, not a permanent ground. Figure 4 shows the current path. A known-good current-limited LED load and gate/drain readings can separate a load/cable fault from gate-drive or MOSFET faults.

**Next action.** Measure the input, 3.3 V, gate and switched return during the command window; save load resistor/current and rework details.

**Evidence:** Shared entry E14; [S1], [S4], [S5]; Figure 4; serial/05_led_and_readiness.txt; I07.

**Supporting record (shared retrospective):**

> T1 initially detected piezo hits but did not illuminate. After T1 lit, T2 did not illuminate on its turn. T2 later printed the correct TARGET/ID=2 configuration. Its led on command acknowledged J3 LED ON (2-second auto-off) while no light was initially visible; the user later reported it worked. A later T1 failure occurred again even during local testing.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![LED current path and MOSFET driver — simplified design schematic.](figures/led-driver.png)

*Figure 4. LED current path and MOSFET driver — simplified design schematic.*

## E16 | Ten-result session and premature termination

**Historical date anchor:** After the Nov. 27 integration sequence; exact test times unconfirmed

**Objective.** Check power integrity during multi-board operation.

**Work and evidence.** The shared wall supply is labeled 5 V / 2 A. A later run stopped early and the controller subsequently showed cleared counters. No transient voltage trace was supplied.

**Engineering reasoning / interface.** Equation 7 shows that a three-board budget of 0.65 A each totals 1.95 A, leaving little margin against 2 A; that ceiling is not a measurement. Cable/contact drop can matter even below the adapter’s nameplate current.

**Next action.** Measure current and rail minima at each board with final LEDs/radio active. Correlate dips with boot logs before diagnosing brownout.

**Evidence:** Shared entry E16; [S1], [S5]; serial/06_session_and_reset.txt; Eq. 6; I09.

**Supporting record (shared retrospective):**

> One Serve status showed C=10, W=0, MISS=0, TIMEOUT=0, TOTAL=10, ACC=100.0%, STREAK=10, BEST=10 and simulation=0. The user reported a later run stopping at seven. A later status showed RAPID/IDLE, trial=0 and all counters zero; C info reported reset reason=1. The supply label was 5 V / 2 A.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E17 | Third target deferred; controller/OLED adaptation

**Historical date anchor:** After multi-board programming; exact dates unconfirmed

**Objective.** Build a reproducible OLED/target harness.

**Work and evidence.** The team has a four-position 2.54 mm receptacle housing and socket contacts. The display’s pin order differs from J5, so an ordered four-wire fanout is needed. No completed harness photograph or continuity table is saved.

**Engineering reasoning / interface.** Match contacts to the housing family and wire gauge; crimp conductor and insulation separately, then verify retention. The display VIN is used as supply input; 3Vo is not the input in the chosen connection.

**Next action.** Continuity-check all four wires with power removed; add strain relief and photograph both ends with pin numbers.

**Evidence:** Shared entry E17; [S1], [S5], [S9]; Figures 6-7; I10-I11.

**Supporting record (shared retrospective):**

> T3 upload returned invalid packet 0x68 and the user deferred it, using the fourth PCB as C. The OLED had eight labeled header positions and a back label identifying a 0.96-inch 128x64 SSD1306 with default I2C. A later request sought a four-position 2.54 mm housing and socket-contact harness because ordinary jumper wires were unavailable.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

![Original OLED front photograph; capture date unknown.](figures/oled-front.png)

*Figure 5. Original OLED front photograph; capture date unknown.*

![Original OLED back photograph showing module identification; capture date unknown.](figures/oled-back.png)

*Figure 6. Original OLED back photograph showing module identification; capture date unknown.*

![External button assembly photograph; capture date unconfirmed.](figures/button-assembly.jpeg)

*Figure 7. External button assembly photograph; capture date unconfirmed.*

![Powered OLED bench photograph from presentation slide 9, showing idle session information; not a full UI acceptance test.](figures/powered-oled.jpeg)

*Figure 8. Powered OLED bench photograph from presentation slide 9, showing idle session information; not a full UI acceptance test.*

## E18 | Negative LED voltage report and presentation preparation

**Historical date anchor:** Latest conversation sequence before Nov. 29 reconstruction; exact work dates unconfirmed

**Objective.** Resolve the reported negative LED voltage.

**Work and evidence.** The user reported about -8 V near T1’s LED, without identifying reference node, range or meter mode. This is an unresolved measurement report.

**Engineering reasoning / interface.** A negative sign can indicate reference/polarity, but the magnitude cannot be explained from the available facts. Re-check input supply and exact node-to-ground readings before modifying the board.

**Next action.** Record black/red probe positions, DC volts range and units, then compare with a working board; preserve the original report and corrected reading.

**Evidence:** Shared entry E18; [S1]; issue I07; templates/measurement_session.md.

**Supporting record (shared retrospective):**

> The user reported approximately -8 V when measuring by the LED while debugging T1. Exact node names, polarity, meter range, DC/AC mode and whether the reading was V or mV were not supplied. Mock-presentation content was also requested, including an alternate scenario in which all three targets were finished.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

## E19 | Notebook reconstruction and source reconciliation

**Historical date anchor:** 2026-11-29 (recording and source-review date)

**Objective.** Consolidate hardware evidence and release status.

**Work and evidence.** This assisted review preserves BOM/pinout files, source-revision warnings and original OLED photos. It does not create a retrospective claim that I ran the archive’s validation tools.

**Engineering reasoning / interface.** Each closed issue needs a measurement or inspected change followed by a repeat test. An old clean connectivity report cannot close later routing or solder faults.

**Next action.** Complete power/LED tests, assembly photos and mechanical checks; sign off the as-built revision and identify remaining exceptions.

**Evidence:** Shared entry E19; [S1]-[S9]; rubric mapping; source_manifest.csv.

**Supporting record (shared retrospective):**

> The notebook rubric, live course calendar, supplied PCB package, design document, v1.1 firmware and available logs/photos were reviewed. The PCB archive contains legacy C3 wording and a C3 compile guard in Bringup.ino while pinmap.h describes S3, and old net suffixes conflict with current GPIO names. The v1.1 application source and reported boot logs agree on GPIO1 sensor, GPIO6 LED, GPIO4/5 I2C and GPIO10/9/8 buttons.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

[Original design document](../../evidence/design-document.pdf)

**Firmware source evidence (local copies):**

[Config.h](evidence/Config.h)

[Complete three-target configuration archive](../../evidence/configured-firmware.zip)

## E20 | Third target confirmed working

**Log date:** 2026-11-29 (current user message). Objective: update integration status.

The user confirmed that T3 is now working. This closes the earlier lack of any functional confirmation; the operator and repair details were not supplied. Preserve the earlier failure entries, then add the actual T3 configuration and repair record. The next milestone is a documented C + T1 + T2 + T3 acceptance run, including independent physical ground truth. See shared entry E20.


**Supporting record (shared retrospective):**

> The user confirmed: "T3 is now confirmed working" and instructed that chat-message dates be used as the date logs because separate session dates are unavailable. This supersedes the earlier deferred-T3 status. The repair steps, T3 MAC, final firmware configuration and quantitative full-system results were not included in the update.

[Shared chronology and date provenance](../shared/README.md) · [Original notebook review](../../evidence/notebook-review.pdf)

Completion plan Prioritize T1 LED and shared-power stability, then document the repair/configuration that made T3 work. Finish the OLED harness with Brandon, and provide Alice with measured AFE bias and impact waveforms. Before final demo, inspect enclosure, cable retention, exposed height and target attachment. Archive the final BOM, rework map, rail/current measurements and fabrication files before December 10.

Author review and next entry Review status: Pending author confirmation. Add: actual work dates, personal code edits or solder rework, measurement operator, TA comments and resulting actions. Preserve corrections as dated additions. Use the session template for every remaining work session.

---

[Add the next dated session using this template](../../templates/session.md).
