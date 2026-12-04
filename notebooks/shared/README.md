# Shared team progress record

[Design](design.md) · [Verification](verification.md) · [Issues](issues.md) · [Calendar and rubric](calendar.md) · [Evidence](evidence.md) · [Later integration observations](later-integration.md)

Source: [Notebook review, pp. 17–24](../../evidence/notebook-review.pdf#page=17).

All entries were reconstructed on 2026-11-29. At the user’s request, recovered chat-message dates serve as log dates. They show when progress was reported, not necessarily the full work-session interval. A build date or calendar deadline is not substituted for an unavailable message date. Individual execution remains unassigned unless supported.

## E01 | Project concept and scope

**Work/date anchor:** 2026-09-06 (message date) Date basis: Recovered user message, 2026-09-06T16:42:20Z; exact design-session duration not recorded.

**Objective.** Develop an independent table-tennis placement trainer and define the interaction between targets and controller.

**Record.** The project was identified as three electronic targets plus a central controller, with Ben Seo, Alice Xu and Brandon Dang. The later design document formalized local piezo sensing, illuminated target cues, wireless events and two modes: Rapid-Fire and Serve Accuracy. Procurement and implementation were shared across the team.

**Analysis and decision.** The central controller can own game state while each target handles its own analog signal. This confines high-impedance piezo wiring to the target. The notebook distinguishes the intended four-board architecture from the later two-target prototype.

**Next test / evidence.** Preserve the original proposal and approval feedback if available; confirm which design options each author evaluated.

**References:** [S1], [S3]; Figure 1; decision D01.

## E02 | PCB drafts and component review

**Work/date anchor:** 2026-09-24 to 2026-09-25 (artifact/message dates) Date basis: Recovered assistant-generated design-package records; not student bench-test dates.

**Objective.** Translate the architecture into a common PCB and check parts, voltage domains and footprints.

**Record.** A Rev A package was produced September 24. A September 25 review aligned a Rev B design with component part numbers and reported independent connectivity/geometry checks. Its validation summary explicitly excludes native KiCad ERC/DRC, zone refill, Gerber export and hardware testing. Fuse/load selection and regulator heating remained review items.

**Analysis and decision.** A successful custom script check cannot substitute for native PCB checks or physical validation. The common PCB reduces board variants, but each physical board still needs its own assembly and bring-up record.

**Next test / evidence.** Attach the actual manufacturing release, fabrication approval and native DRC/ERC reports; connect each fabricated board to that revision.

**References:** [S4]; archived VALIDATION_SUMMARY; D02; issue I01.

## E03 | Design review and routing iterations

**Work/date anchor:** 2026-10-02 / 2026-10-07 (document/artifact dates) Date basis: Design document is dated October 2; PCB review artifact is labeled October 7. Actual review attendance and work dates are not supplied.

**Objective.** Document quantitative requirements and resolve routing issues before fabrication.

**Record.** The design document specified at least 27 detections from 30 ball impacts per target, at least 90% correct/wrong-target classification, 20 Rapid-Fire activations and 10 serves over three locations. The supplied Rev C trial archive records keepout/drill changes, UART route edits and deletion of an ADC1_SPARE segment implicated in shorts. It remains marked not approved for fabrication.

**Analysis and decision.** The archive is a sequence of review attempts, not proof that the physical boards use a clean released revision. Its older summary files and later edits need to remain distinguishable. A deleted shorted trace can also create an open connection.

**Next test / evidence.** Recover final Gerbers, native DRC after refill, board revision photographs and any rework map. Do not assume an old validation count applies after later route edits.

**References:** [S3], [S4]; I01; Figure 2.

## E04 | Breadboard hardware and part access

**Work/date anchor:** Before the October 12-14 demo window; exact session dates unconfirmed Date basis: User messages describe a Monday demo and a closed weekend inventory; calendar is context only.

**Objective.** Choose available hardware for a credible subsystem demonstration while custom parts and PCBs are unavailable.

**Record.** The team considered ECE 110/120/210 kit parts, free student inventory and nearby retail sources. MCU requests progressed from ESP32-S3 to Elegoo Mega2560 R3 and then Nucleo-F446RE. The discussion included LEDs, start/mode controls and optional timing markers. Exact wiring and a final breadboard BOM are not present in the current source set.

**Analysis and decision.** A development-board demonstration can validate firmware flow and interfaces without proving the final custom PCB or wireless system. Changing boards requires a matching pin map and electrical interface review, not just selecting another IDE board.

**Next test / evidence.** Attach the actual Nucleo schematic/sketch and breadboard photographs. Record the parts actually used rather than every part considered.

**References:** [S1], [S2]; D03.

## E05 | Breadboard output and input debugging

**Work/date anchor:** 2026-10-11 (local message date) Date basis: Recovered message 2026-10-12T03:23:29Z = Oct. 11, 22:23 CDT; related follow-ups are undated.

**Objective.** Make the LED cue and hit input agree with the running trial state.

**Record.** The team reported correct serial outputs while LEDs did not light. Later, a button press produced pressed mask = 1 but was ignored because there was no active target. Typing 1/2/3 in the serial interface was considered as a fallback while retaining start/mode buttons. The record does not include a final repaired breadboard wiring photo or measured pass rate.

**Analysis and decision.** The printed button mask establishes that the press reached software. The rejection shows a separate game-state condition, so contact detection and hit eligibility must be tested independently. Keyboard simulation can exercise scoring but does not verify a physical button or piezo.

**Next test / evidence.** Capture idle versus active-state behavior and one electrical measurement at each failed LED. Label simulated trials explicitly.

**References:** [S1]; serial/01_breadboard_and_upload_errors.txt; D04.

## E06 | Parts arrival, soldering and staged bring-up

**Work/date anchor:** 2026-10-21 and 2026-10-28 (message dates) Date basis: Recovered user messages: Oct. 21, 21:09:50 UTC (16:09 CDT), and Oct. 28, 22:51:10 UTC (17:51 CDT); assembly session duration not recorded.

**Objective.** Populate the custom PCB and decide what can be checked before all connectors and switches are fitted.

**Record.** Received parts included AP2112M-3.3TRG1, MCP6002-I/SN, AO3400A, SS14, BAT54S, a resettable fuse, ceramic capacitors and AB2036B piezos. Ben was later identified as the soldering lead. One partial-population report listed SW1/SW2, R24/R25/R16/R23/R7, JP1, J1-J7 and test points as not yet fitted.

**Analysis and decision.** A partially populated board is not equivalent to a functional sensor system. Missing R16 interrupts the analog supply path; missing R24/R25 affects the ADC network; missing R7 breaks LED gate drive. Unfitted connectors/test points also change how signals can be accessed.

**Next test / evidence.** Create a board-by-board fitted/DNP/reworked list and record rail resistance before power, actual rail readings and instrument setup. C2/C4 are 100 nF in the archived BOM; verify the actual assembly revision.

**References:** [S1], [S4]; Ben notebook; I02.

## E07 | Power and UART voltage-domain confusion

**Work/date anchor:** Before initial successful ESP32 upload; exact date unconfirmed Date basis: User first suspected U2, then explicitly attributed the problem to the USB-UART connection.

**Objective.** Separate the board power input from the programming interface and identify the source of a reported 5 V reading.

**Record.** The user initially reported U2 outputting 5 V, then clarified that U2 worked and the computer/USB-UART connection was introducing 5 V on a line expected to be 3.3 V. No exact probe-node pair or meter photograph was supplied. Questions about changing USB voltage in software followed.

**Analysis and decision.** The later clarification supersedes the early attribution to a faulty regulator. J1 is the external 5 V input; J4 is a 3.3 V logic UART. A software setting cannot change a USB supply rail into a safe 3.3 V logic interface. UART series resistors are not level shifters.

**Next test / evidence.** Document the adapter model and TX idle voltage against GND; connect only GND/TX/RX as required and leave adapter VCC disconnected. Re-measure the local rail using exact test points.

**References:** [S1], [S4], [S8]; Figure 2; I03.

## E08 | UART connection error changes after wire swap

**Work/date anchor:** 2026-11-03 (message date) Date basis: Recovered messages 2026-11-03T23:48:00Z and 23:51:24Z, local 17:48 and 17:51 CST.

**Objective.** Establish communication between esptool and the ESP32-S3 bootloader.

**Record.** Upload failed with No serial data received. After TX/RX were swapped, the error changed to Invalid head of packet (0x61). That is evidence that the observed failure changed, not evidence of a completed upload. The setup used the custom PCB and USB-UART programming path.

**Analysis and decision.** Wiring direction, ground reference, logic levels, boot state and power quality remain separate checks. Receiving a byte does not establish a clean bootloader connection. There is no captured waveform establishing serial noise as the root cause.

**Next test / evidence.** Record adapter TX to board RX and adapter RX to board TX, then save the boot log and full upload log after entering download mode.

**References:** [S1], [S7]; serial/01_breadboard_and_upload_errors.txt; I04.

## E09 | Progress status and ownership

**Work/date anchor:** 2026-11-04 (message date) Date basis: Recovered message 2026-11-04T16:42:31Z, local 10:42 CST.

**Objective.** Prepare an accurate progress account and assign the remaining integration work.

**Record.** The user stated that one PCB was working with the piezo sensor. Ben handled soldering, ordering and debugging; Alice handled ordering and Arduino work; Brandon handled ordering, Arduino work and debugging. Later report planning divided sensor firmware from controller/scoring work.

**Analysis and decision.** The supported milestone is one piezo-capable PCB, not a verified four-board product. This ownership statement supports broad responsibilities but does not identify the operator of every earlier measurement.

**Next test / evidence.** Each partner should verify their personal entries and attach their own changes, tests and TA feedback. Use the specific hardware/sensor/controller split for remaining work.

**References:** [S1]; individual notebooks; feedback F01.

## E10 | Libraries, programming and normal boot

**Work/date anchor:** November, after initial UART debugging; exact successful-upload date unconfirmed Date basis: User error screenshots and successful-upload text; the screenshots show Arduino IDE 2.3.10 on macOS.

**Objective.** Compile the application, write it to flash and start normal execution.

**Record.** Missing Adafruit_GFX.h was followed by missing Adafruit_SSD1306.h; these are different dependencies. A later upload connected to an ESP32-S3, wrote bootloader, partition data and application, and verified hashes. The application write reported 453,952 bytes from 273,266 compressed bytes in 24.4 s. Holding BOOT during reset afterward produced DOWNLOAD(USB/UART0) and waiting for download.

**Analysis and decision.** Flash verification confirms the transfer, not sensor or radio behavior. BOOT-low at reset selects the downloader; normal execution requires releasing BOOT and resetting. This custom PCB uses UART0, so earlier native-USB CDC/32 MB instructions must not be applied blindly.

**Next test / evidence.** Save each board’s successful upload, then reset with BOOT released and capture info, status and the source/configuration hash.

**References:** [S1], [S5], [S6]; serial/02_flash_success_and_download_mode.txt; I04.

## E11 | Local firmware and physical board identity

**Work/date anchor:** Firmware build anchor: 2026-11-25 19:08:32; execution date unconfirmed Date basis: Build timestamp printed by the firmware; not independently dated test time.

**Objective.** Identify actual modules and distinguish LOCAL_TEST from network roles.

**Record.** The local board printed MAC 10:20:BA:10:54:80, 4,194,304 flash bytes and zero PSRAM. Another board printed MAC 70:04:1D:AF:6C:38, 16,777,216 flash bytes and zero PSRAM, but initially still had role=LOCAL_TEST and target_id=1. The settings included threshold 200, channel 1, 3,000 ms rapid window and 600 ms gap.

**Analysis and decision.** Target role and ID come from the uploaded configuration, not a physical difference between identical PCB layouts. Detected flash sizes demonstrate why one assumed 32 MB configuration is inappropriate. A compile-time warning is a configuration check, not proof of damaged flash.

**Next test / evidence.** Label the physical boards and record module markings. Generate/upload each role with the same MAC table and enabled target count; preserve final settings per board.

**References:** [S1], [S5]; serial/03_board_identity.txt; Table 1; I05.

## E12 | Mechanical planning during fall break

**Work/date anchor:** 2026-11-24 to 2026-11-25 (guide creation dates); actual purchases unconfirmed Date basis: Saved build guide and shopping-list creation metadata, plus user request for non-electronic materials.

**Objective.** Plan physical assembly without access to the ECE building during Thanksgiving break.

**Record.** The user stated that electronics were already available and requested nearby arts/crafts materials, approximate costs, a simplified list and product images. The plans covered target surfaces, attachment, sensor/LED mounting, wire protection and enclosures. Through-hole LED wiring and connection to J3 were discussed separately.

**Analysis and decision.** A shopping plan is evidence of planning, not proof that specific materials were purchased or assembled. The mechanical build must preserve impact transfer to the piezo, limit exposed height, and protect electronics and wiring.

**Next test / evidence.** Record actual receipts/materials, plate dimensions, adhesive method, sensor location, wire strain relief and assembly photographs. Measure rebound and attachment on the final playing surface.

**References:** [S1], [S3], [S10]; verification V10; D08.

## E13 | Two-target configuration and missing T1 power

**Work/date anchor:** 2026-11-27 (online-event message date); configuration build 18:07:13 Date basis: Recovered online message 2026-11-28T00:26:47Z = Nov. 27, 18:26 CST; preceding setup ordered by conversation.

**Objective.** Bring up controller C with T1 and T2 and verify that both can communicate.

**Record.** C printed role=CONTROLLER, targets=2 and MAC 10:20:BA:1D:F6:C4. Initially PEER 1 had boot=0 and synced=0; linktest refused because target 1 had no recent HELLO. The user found T1 was not powered. After applying power/resetting the targets, both appeared online, initially with ADC ready=0.

**Analysis and decision.** The missing-power observation explains that specific absent-peer event. An online message proves reception of a target message; it does not establish calibration readiness, cue illumination or a completed link test.

**Next test / evidence.** Wait for both targets to report ready and synchronized, then preserve the complete linktest result with test distance and power arrangement.

**References:** [S1], [S5]; serial/04_missing_peer_and_online.txt; I06.

## E14 | Target LED test and intermittent cue behavior

**Work/date anchor:** 2026-11-27 (related message date) Date basis: Recovered LED-failure message 2026-11-28T00:32:39Z = Nov. 27, 18:32 CST; later recurrence dates unconfirmed.

**Objective.** Check whether missing light comes from target selection, the local output stage or the external LED assembly.

**Record.** T1 initially detected piezo hits but did not illuminate. After T1 lit, T2 did not illuminate on its turn. T2 later printed the correct TARGET/ID=2 configuration. Its led on command acknowledged J3 LED ON (2-second auto-off) while no light was initially visible; the user later reported it worked. A later T1 failure occurred again even during local testing.

**Analysis and decision.** A console acknowledgement confirms command handling, not current through the LED. Recurrent changes justify measuring the same nodes on both boards with the same known-good load. The exact corrective rework is absent; this issue remains intermittent rather than closed.

**Next test / evidence.** Record J1 input, local 3.3 V, TP9 gate and J3 return during the two-second test. Photograph polarity, resistor, solder joints and cable. Stop C before local tests and note any arriving control packets.

**References:** [S1], [S4], [S5]; Figure 4; serial/05_led_and_readiness.txt; I07.

## E15 | ADC readiness versus radio synchronization

**Work/date anchor:** 2026-11-27 (message date) Date basis: Recovered not-ready message 2026-11-28T00:53:09Z = Nov. 27, 18:53 CST; subsequent logs retained in conversation order.

**Objective.** Explain why C refused to start while T2 appeared connected.

**Record.** C repeatedly showed T2 ready=0, fault=0, synced=1 with recent messages, while T1 was ready. The user reported a local calibration-ready message but C still showed not ready. Later both targets printed online with ADC ready=1. The raw baseline/noise/min/max calibration line was not preserved.

**Analysis and decision.** Connectivity, synchronization and ADC readiness are separate state variables. Source review shows ready can be invalidated by ADC errors or overflow after calibration. That is a candidate to inspect, not a demonstrated cause of this historical failure.

**Next test / evidence.** Capture T2 adc on diagnostics and C status at the same time, including boot IDs, overflows, dropped events, sample progress and calibration counters. Do not raise threshold merely to conceal a rail/noise problem.

**References:** [S1], [S5]; serial/05_led_and_readiness.txt; code annotation C02; I08.

## E16 | Ten-result session and premature termination

**Work/date anchor:** After the Nov. 27 integration sequence; exact test times unconfirmed Date basis: User supplied a 10-correct status and said a following run stopped at 7; no full paired session logs.

**Objective.** Validate complete game sessions and investigate an unexpected stop.

**Record.** One Serve status showed C=10, W=0, MISS=0, TIMEOUT=0, TOTAL=10, ACC=100.0%, STREAK=10, BEST=10 and simulation=0. The user reported a later run stopping at seven. A later status showed RAPID/IDLE, trial=0 and all counters zero; C info reported reset reason=1. The supply label was 5 V / 2 A.

**Analysis and decision.** The 10/10 result is game-counter evidence, not a 100% independently measured sensor detection rate. Source review confirms Serve normally has 10 results, Rapid 20, and state is volatile across controller resets. Cleared counters and changed boot identities are consistent with a restart, but the record does not prove brownout or the reason for stopping at seven.

**Next test / evidence.** Save uninterrupted serial output and boot ID before/after a repeat. Probe 5 V and 3.3 V during LED/radio load; compare restart, commanded stop, link fault and normal completion messages.

**References:** [S1], [S5]; serial/06_session_and_reset.txt; Eq. 6; I09.

## E17 | Third target deferred; controller/OLED adaptation

**Work/date anchor:** After multi-board programming; exact dates unconfirmed Date basis: User messages and the two original OLED photographs; no final T3 success log.

**Objective.** Continue integration while isolating the third-board programming problem and connecting the UI.

**Record.** T3 upload returned invalid packet 0x68 and the user deferred it, using the fourth PCB as C. The OLED had eight labeled header positions and a back label identifying a 0.96-inch 128x64 SSD1306 with default I2C. A later request sought a four-position 2.54 mm housing and socket-contact harness because ordinary jumper wires were unavailable.

**Analysis and decision.** The OLED needs signal mapping rather than positional matching: J5 GND/VIN/SCL/SDA go to display GND/VIN/CLK/DATA. The four-wire harness fans out at the display. The present v1.1 source allows C to run through Serial Monitor when no display is found. This does not satisfy completed UI verification.

**Next test / evidence.** Confirm the housing/contact family and crimp dimensions, continuity-check the cable unpowered, then capture I2C address and displayed score. Obtain a successful T3 upload before claiming three targets.

**References:** [S1], [S5], [S9]; Figures 6-7; I10-I11.

## E18 | Negative LED voltage report and presentation preparation

**Work/date anchor:** Latest conversation sequence before Nov. 29 reconstruction; exact work dates unconfirmed Date basis: User reported approximately -8 V near T1 LED; probe setup and meter image not provided.

**Objective.** Resolve inconsistent LED measurements and prepare a presentation that matches the demonstrated system.

**Record.** The user reported approximately -8 V when measuring by the LED while debugging T1. Exact node names, polarity, meter range, DC/AC mode and whether the reading was V or mV were not supplied. Mock-presentation content was also requested, including an alternate scenario in which all three targets were finished.

**Analysis and decision.** The negative reading is a preserved anomaly, not a verified negative supply rail. Its context must be recovered before a circuit diagnosis. The alternate three-target script remains conditional and is excluded from measured results.

**Next test / evidence.** Repeat with black lead at J1.2 GND, meter in DC volts, and separately identify every red-probe node. Confirm supply input first. For the presentation, show actual logs and state which final tests remain.

**References:** [S1]; issue I07; templates/measurement_session.md.

## E19 | Notebook reconstruction and source reconciliation

**Work/date anchor:** 2026-11-29 (recording and source-review date) Date basis: This assisted review; no physical experiment performed.

**Objective.** Assemble a reproducible record, preserve evidence, and identify what must be added before checkout.

**Record.** The notebook rubric, live course calendar, supplied PCB package, design document, v1.1 firmware and available logs/photos were reviewed. The PCB archive contains legacy C3 wording and a C3 compile guard in Bringup.ino while pinmap.h describes S3, and old net suffixes conflict with current GPIO names. The v1.1

application source and reported boot logs agree on GPIO1 sensor, GPIO6 LED, GPIO4/5 I2C and GPIO10/9/8 buttons.

**Analysis and decision.** Version identity must be documented at the artifact and physical-board level. The nominal circuit calculations and code annotations below were checked during this reconstruction and are not backdated bench results. The release firmware archive is retained with its original build-verification report, whose software-only scope is explicit.

**Next test / evidence.** Have all authors review their entries; recover missing meeting dates/evidence; perform the prioritized acceptance tests; commit current changes with the actual date. Final notebook deadline is December 10 in the live calendar.

**References:** [S1]-[S9]; rubric mapping; source_manifest.csv.

## E20 | Third target confirmed working

**Work/date anchor:** 2026-11-29 (current user-message date) Date basis: User update during notebook preparation; exact earlier repair/work date not supplied.

**Objective.** Update the latest project status and distinguish historical failures from current operation.

**Record.** The user confirmed: "T3 is now confirmed working" and instructed that chat-message dates be used as the date logs because separate session dates are unavailable. This supersedes the earlier deferred-T3 status. The repair steps, T3 MAC, final firmware configuration and quantitative full-system results were not included in the update.

**Analysis and decision.** T3 has reached a user-confirmed functional milestone. Earlier T3 programming failures remain part of the development record. The confirmation does not by itself establish the specified detection percentage, radio reliability, latency, mechanical performance or completion of all three-target mode tests.

**Next test / evidence.** Save T3 info/status, the repair or configuration change, and a full three-target run. Complete the acceptance measurements with C configured for three targets and matching peer tables.

**References:** [S1]; serial/07_t3_confirmation.txt; issue I10.
