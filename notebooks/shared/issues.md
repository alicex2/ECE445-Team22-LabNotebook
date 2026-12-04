# Issues, revisions and feedback

Source: [Notebook review, pages 37–38](../../evidence/notebook-review.pdf#page=37). Preserved from the November 29 retrospective; no new measurements are claimed.

## Source page 37

Issues, revisions and feedback Recorded 2026-11-29. Status reflects the available evidence, including the latest confirmation that T3 works. Suggested owners follow the team’s stated responsibilities; they are not retrospective attribution of every action.

Issue register

ID        Observation / risk                      What changed or was learned           Current closure evidence / next step

```text
 I01       Source archive contains routing         Rev C trial edits isolate specific    Open: recover final fabricated
           blockers and legacy MCU labels          paths; old C3 smoke test conflicts    revision, native ERC/DRC and rework
                                                   with S3 pinmap                        map; Ben
```

```text
 I02       Partially populated PCB, including      Team later assembled additional       Partial: actual per-board
           missing analog/LED resistors            boards; one piezo PCB working by      population/rail measurements
                                                   Nov. 4                                missing; Ben
```

```text
 I03       5 V attributed initially to U2          User later identified USB-UART        Cause attribution corrected; final
                                                   connection as source                  adapter-level measurement missing;
                                                                                         Ben
```

```text
 I04       No serial data, invalid packets,        TX/RX swap changed error; later       Successful upload observed,
           then downloader wait                    flash hashes verified; normal reset   reliability/config log per board still
                                                   differs from download entry           needed; Brandon/Ben
```

```text
 I05       LOCAL_TEST loaded on intended           Later info shows TARGET/ID2; C uses   Two-target role evidence present;
           T2; 4 vs 16 MiB detected                CONTROLLER/targets2                   final three-target source/MAC table
                                                                                         pending; Brandon
```

```text
 I06       T1 absent from HELLO/linktest           User found T1 unpowered; applying     That incident resolved by observed
                                                   power/reset led to online message     online result; full link reliability
                                                                                         separate
```

```text
 I07       T1/T2 LEDs intermittent; later -8 V     Local command acknowledged; some      Open: exact repair and repeatable
           reported near LED                       later operation reported              voltage/current/selection tests
                                                                                         missing; Ben
```

```text
 I08       T2 synchronized but not ready           Later both targets ready; no          Intermittent, root cause unproven;
           after calibration                       numerical calibration record          capture ADC continuity and peer
                                                                                         flags; Alice/Brandon
```

```text
 I09       Run stopped at seven; later             Source confirms normal Serve          Open: full stop/reset log and supply
           cleared controller counters             limit10, Rapid20 and volatile state   trace needed; Brandon/Ben
```

```text
 I10       T3 upload failed with 0x68 and          User confirmed T3 working Nov. 29     Functional confirmation received;
           was deferred                                                                  repair, MAC and full-system
                                                                                         acceptance still needed
```

```text
 I11       OLED connector positions do not         Identified I2C STEMMA QT and          Harness and UI verification pending;
           align                                   four-wire signal map                  Ben/Brandon
```

```text
 I12       Final physical targets and              Build plans and acceptance            Add actual construction records and
           quantitative verification               procedures prepared                   V05-V10 measurements; all
           undocumented
```

## Source page 38

Revision trail

Revision / event             Evidence                               Meaning and limitation

Rev A, Sept. 24              Recovered generated-package            Design draft, explicitly untested message

Rev B, Sept. 25              Archived independent validation        File-model checks; native PCB tools and hardware excluded summary

Rev C trial, Oct. 7 label    Supplied archive and change notes      Routing/keepout/drill changes; not approved for fabrication

```text
 Breadboard migration         ESP32/Mega/Nucleo discussion           Prototype platform changed; exact final wiring/sketch must
                              and Nucleo results                     be attached
```

ESP32 app, Nov. 3            Archived original application ZIP      Earlier software source; not the final network configuration artifact

```text
 Full-system v1.1, Nov.       Source and BUILD_VERIFICATION.t        Generated software release and software-only report
 17 artifact                  xt
```

Nov. 25 build anchor         LOCAL_TEST runtime info                Actual reported binary identity/settings; not necessarily run date

Nov. 27 build anchors        C/T2 runtime info                      Two-target network configuration in use

Nov. 29 status update        User confirms T3 working               Functional milestone; exact configuration/repair to archive

Staff feedback and response record F01 - Staff progress follow-up. The user quoted the follow-up on October 21, 2026 (message 21:09:50 UTC / 16:09 CDT); staff-message time/channel not preserved. The user quoted a PhD TA asking what worked or had been tested, the next milestone and target date, and concerns or missing parts. That is the only specific staff request recovered; it is not evidence of a completed weekly meeting. Do not attribute it to a named TA without confirmation.

Response reconstruction prepared November 29: report the actual status at the time of any response. The November 4 record supports one piezo-capable PCB. Later entries support programming, two-target integration and now a working T3. A suitable next milestone is a logged three-target acceptance session with power/LED reliability checks. Concerns needing evidence are intermittent illumination, readiness/restart behavior and final mechanical verification. No historical reply or staff acceptance is claimed.

Feedback still to add: dates/attendees for real TA meetings; design-review notes; breadboard/progress/mock-demo comments; action owner and due date; the later test or change that addressed each comment. Use the meeting template. The course calendar’s scheduled TA meetings cannot establish attendance.

How to close a debugging issue Keep the initial symptom and raw evidence. Record a falsifiable hypothesis, one controlled change, and the repeat procedure. Close only the demonstrated scope: for example, restored T1 HELLO closes that missing-power incident, but does not prove 99/100 radio success. If a symptom returns, reopen the issue and link the new entry. Do not erase earlier failed results when adding a successful rerun.
