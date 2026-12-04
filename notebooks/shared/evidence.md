# Evidence index, timestamp provenance and bibliography

Source: [Notebook review, pages 42–45](../../evidence/notebook-review.pdf#page=42). Preserved from the November 29 retrospective; no new measurements are claimed.

**Availability note (December 4):** The historical companion ZIP referenced by the review PDF was not available in this conversion. Paths in the extracted inventory are historical identifiers, not working links. The actual attached files preserved in this repository are listed in [the source inventory](../../evidence/README.md).

## Source page 42

Evidence index and date provenance Archive prepared 2026-11-29. User instructions permit using chat-message dates as log dates because separate session dates are unavailable. A message date records when the observation was reported. Not all message timestamps are available in this workspace; those entries retain unknown dates. No calendar-based dates are substituted.

Preserved evidence

Path                         What it establishes                               Limit

```text
 serial/01_breadboard_an      Observed button-state and upload-error strings    Excerpts from different events, not one
 d_upload_errors.txt                                                            continuous capture
```

```text
 serial/02_flash_success_     Successful flash transfer and later downloader    Does not verify application performance
 and_download_mode.txt        state
```

```text
 serial/03_board_identity.    Reported firmware settings, MACs and flash        Build timestamps are not session timestamps
 txt                          sizes
```

serial/04_missing_peer_a     Missing T1 HELLO and subsequent online events     No finished linktest or measured range nd_online.txt

```text
 serial/05_led_and_readin     LED command acknowledgement and changing          No paired electrical trace or complete
 ess.txt                      peer readiness                                    calibration line
```

```text
 serial/06_session_and_re     Displayed 10-result score and later cleared       Separate snapshots; no independent physical
 set.txt                      state                                             truth count
```

```text
 serial/07_t3_confirmatio     Nov. 29 user confirmation that T3 works           No repair details, MAC or quantitative
 n.txt                                                                          acceptance data
```

```text
 photos/oled_front.png;       Original component photos                         Capture date unknown; no powered-display
 oled_back.png                                                                  result
```

```text
 design/                      Original PCB ZIP, extracted BOM/pinout/review     Historical/review source, not as-built
                              records and design-document text                  certification
```

```text
 firmware/                    Original old-app and full-system v1.1 archives;   Generated code; final per-board configurations
                              copied reviewed source                            not attached
```

course/                      Uploaded grading rubrics                          Requirements, not results

source_manifest.csv          SHA-256 and size of preserved evidence files      Identifies this package’s bytes; not a historical capture timestamp

## Source page 43

Recovered timestamp anchors

Source timestamp (UTC)                  America/Chicago log date        Associated evidence

2026-09-06T16:42:20Z                    Sept. 6, 11:42 CDT              Project/team concept

2026-09-24T21:27:17Z                    Sept. 24, 16:27 CDT             Generated Rev A package, untested

2026-09-25T17:38:07Z                    Sept. 25, 12:38 CDT             Generated component/voltage review

2026-09-25T18:14:08Z                    Sept. 25, 13:14 CDT             Generated Rev B matching/review

2026-10-12T03:23:29Z                    Oct. 11, 22:23 CDT              Nucleo serial output but dark LEDs

2026-10-21T21:09:50Z                    Oct. 21, 16:09 CDT              PCB received, parts acquired, TA status follow-up

2026-10-28T22:51:10Z                    Oct. 28, 17:51 CDT              Partial assembly and missing-component list

2026-11-03T22:09:17Z                    Nov. 3, 16:09 CST               Software setup while partner soldered; earlier settings later corrected

2026-11-03T23:48:00Z                    Nov. 3, 17:48 CST               No serial data on ESP upload

2026-11-03T23:51:24Z                    Nov. 3, 17:51 CST               Invalid packet 0x61 after TX/RX swap

2026-11-04T16:42:31Z                    Nov. 4, 10:42 CST               One working piezo PCB; broad ownership

2026-11-28T00:26:47Z                    Nov. 27, 18:26 CST              T1/T2 online, initially ADC not ready

2026-11-28T00:32:39Z                    Nov. 27, 18:32 CST              T1/T2 LED behavior changing

2026-11-28T00:53:09Z                    Nov. 27, 18:53 CST              Target 2 not-ready report

Current user message, exact time        Nov. 29, CST                    T3 confirmed working unavailable

The older anchors were recovered from conversation context rather than original exported transcript files. Retain or correct them against a chat export if available. Two retrieved identity-message dates conflicted with embedded later firmware build dates; they were not used as experiment dates. File creation metadata for the Nov. 17 firmware and Nov. 24/25 build plans is labeled artifact evidence only.

Evidence still to attach Final board photos and fabrication files; original breadboard sketch/schematic; dated TA notes; final Config.h and source hashes for all four boards; raw calibration diagnostics; full session/linktest logs; scope captures with node/settings labels; physical truth tables; actual mechanical dimensions and bounce/retention data. Do not replace those missing observations with explanatory images or the calculated RC curve.

## Source page 44

Sources and bibliography Sources are identified throughout by bracketed IDs. Team files and chat evidence describe reported work; manufacturer/software documentation explains operation. Web sources were consulted on November 29, 2026. Earlier reference dates printed inside archived documents are retained as their authors’ records, not asserted as dates of this review.

ID            Source                                                    Use and provenance

S0            LN_evalsheet_2.pdf                                        User-supplied 50-point notebook rubric, including commit history and AI-code disclosure

S1            Team project conversation, Sept.-Nov. 2026                User messages, pasted serial logs, OLED photos and Nov. 29 T3 confirmation; excerpts and date basis in evidence/

S2            UIUC ECE 445 Calendar and Lab Notebook                    Live milestone dates and notebook requirements; lecture-slide link could not be retrieved and was not used

```text
 S3            Team 22, Multi-Mode Table Tennis Target Training          Requirements, architecture, BOM rationale and
               System, design_document1.pdf, document dated Oct.         nominal equations; text extraction archived under
               2, 2026                                                   evidence/design/
```

S4            TT_Trainer_RevC_ADC1_SPARE_Short_Isolated.zip             User-supplied historical PCB archive, BOM, connector map and revision warnings; not an approved as-built release

S5            TT_Trainer_ESP32S3_Full_System_v1_1.zip                   Archived generated firmware release and BUILD_VERIFICATION.txt dated Nov. 17; inspected for source behavior, not newly hardware-tested

S6            Espressif, Boot Mode Selection, ESP32-S3                  Boot/download-mode interpretation

```text
 S7            Espressif, ESP-NOW, ESP32-S3 and esptool                  Protocol/application acknowledgement distinction and
               troubleshooting                                           serial-error reference; matching installed-core
                                                                         behavior checked in source
```

```text
 S8            Diodes Inc., AP2112 datasheet; Alpha & Omega,             Regulator/package and LED-switch reference; do not
               AO3400A datasheet                                         confuse electrical ratings with measured board
                                                                         performance
```

```text
 S9            Adafruit, Monochrome OLED Breakouts, CircuitPython        0.96-inch 128x64 STEMMA QT I2C pin mapping and
               Wiring                                                    auto-reset; wiring applies independently of firmware
                                                                         language
```

```text
 S10           TT_Trainer_Physical_Build_and_Shopping_Guide.pdf          Previously generated planning artifacts, created Nov.
               and TT_Trainer_Mechanical_Shopping_List.pdf               24/25 local time; not purchase or assembly evidence
```

S11           PUI Audio, AB2036B product page                           Identity of the specified piezo bender; actual impact sensing must be characterized on the final mount

## Source page 45

Source conflicts and precedence Runtime info establishes the observed role, GPIO map, MAC and detected flash for that uploaded image. v1.1 source explains intended software behavior but the exact later configured builds must still be archived. The design document supplies requirements and design rationale, not proof that they passed. The PCB trial archive is historical and contains stale C3/U1/net-name material; its old reports cannot certify a newer board. The user’s Nov. 29 T3 confirmation updates current functional status without rewriting the earlier failure record.

Originality and code provenance This notebook narrative was newly drafted from the available record rather than copied as collaborative design-review paragraphs. ChatGPT-assisted firmware, technical diagrams and retrospective documentation are acknowledged. The numerical RC plot was recalculated from stated components using the included Python script. Original photos and serial excerpts are preserved separately from explanatory drawings. Each student remains responsible for verifying their contribution, edits and conclusions before submission.
