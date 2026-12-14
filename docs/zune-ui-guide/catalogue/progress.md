---
type: reference
updated: 2026-10-25
title: Progress
group: feedback
status: draft
classes: Gauge (M); Busy (Z)
summary: Show how far a long task has got, or that it is still running.
---

# Progress

When a task takes more than a moment, show that it is running and, if you
can, how far it has got. Zune has two progress elements: **Gauge**, a bar
that fills as the work gets done, and **Busy**, a striped bar that moves
while the work goes on.

![A window with a Gauge, a Busy bar and a second Gauge, all three running](images/progress-demo-running.png)

*Three progress displays: a measured task, an activity with an unknown total,
and a file-copy operation with completion and error states.*

## What you can choose

### Gauge: how much is done

![A Gauge at 48 %, the line "Rendering: line 48 of 100" and a Stop button](images/progress-case-gauge-running.png)

A Gauge fills from empty to full. It tells the user how much is done and,
roughly, how much is left. It can show a short text inside the bar, such as
"48 %".

### Busy: still working

![A Busy bar above the line "Searching all volumes..."](images/progress-case-busy-running.png)

A Busy bar moves while the program works. It says only that the program has
not stopped. It cannot say how much is left.

### No bar at all

- **A status line** is enough for work that ends before anyone would wait for
  it, or that has no steps worth counting.
- **The busy pointer** (putting the window or the application to sleep) is
  for a moment in which the window really cannot take input. A sleeping
  window ignores every click, so it cannot have a working Stop button.

## When to use which

| The task | Use | Why |
|---|---|---|
| Copying 240 files | Gauge | The number of files is known. |
| Rendering a picture line by line | Gauge | The number of lines is known. |
| Downloading a file whose size the server sends | Gauge | The size is known. |
| Searching all volumes for a name | Busy | Nobody knows how many files there are. |
| Waiting for a server to answer | Busy | The wait has no steps. |
| Scanning a drawer tree, then copying it | Busy for the scan, then a Gauge for the copy | The total is known only after the scan. |
| Saving a small file | Status line, or nothing | It ends before a bar would be noticed. |

If the total becomes known part way, switch from Busy to a Gauge then. Do
not run one Gauge from empty to full several times for the phases of one
task: give each phase its own bar, or use one bar for the whole task.

## How to use it

### The parts of a progress display

A progress display is more than the bar. In a window that runs a task, show:

1. **What the task is**, as the group's title or a heading: "Copying files".
2. **The bar**: a Gauge, or a Busy bar.
3. **A status line** under the bar that names the current step: "Copying
   file 44 of 240". With a Busy bar, say what is going on: "Searching all
   volumes...".
4. **A Stop button**, enabled while the task runs. Disable the button that
   started the task until it ends.

### While it runs, and when it ends

| State | The bar | The status line | The buttons |
|---|---|---|---|
| Running | Gauge moves forward; Busy moves | The current step | Stop enabled, Start disabled |
| Stopped by the user | Stays where it stopped | What was done: "Stopped: files 1-100 of 240 were copied." | Start enabled, Stop disabled |
| Finished | Gauge full; Busy stopped | The result: "Done: 100 lines rendered." | Start enabled, Stop disabled |
| Failed | Stays where it stopped | What failed and what was done: "Disk full at file 145 of 240. Files 1-144 were copied." | Start enabled, Stop disabled |

![Running: the bar part way, "Copying file 44 of 240", Stop enabled](images/progress-case-copy-running.png)

*Running.*

![Stopped: the bar stays at 100 of 240, "Stopped: files 1-100 of 240 were copied."](images/progress-case-copy-stopped.png)

*Stopped by the user.*

![Finished: a full Gauge reading 100 %, "Done: 100 lines rendered."](images/progress-case-gauge-done.png)

*Finished.*

![Failed: the bar stays at 144 of 240, "Disk full at file 145 of 240. Files 1-144 were copied."](images/progress-case-copy-failed.png)

*Failed part way.*

Do not empty the bar or close the window without a word when the task ends.
The user should be able to see what happened.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the Gauge for the value you set, and keeps it within the maximum. | Knows the total, counts the steps and sets the value after each one. |
| Puts the current value into the Gauge's text ("%ld %%" becomes "48 %"). | Writes the status line: the current step, then the result. |
| Moves a Busy bar on its own timer once you start it. | Starts the Busy bar when the work starts and stops it when the work ends. |
| Resizes the bar with the window. | Enables and disables Start and Stop, and stops the work when Stop is pressed. |
| | Keeps the window responsive during the work, so Stop can be pressed. |

### Layout, size and text

- **Make the Gauge horizontal.** A Gauge is vertical unless you ask for a
  horizontal one, and most windows want a horizontal bar.
- **Width**: a horizontal Gauge and a Busy bar stretch to the width of the
  window. A Busy bar is at least 50 by 4 pixels inside its frame.
- **Height**: a Gauge with a text inside is one text line high. A Gauge
  without one can shrink to a thin line in a small window; give it an empty
  text to keep the height of a line.
- **The number in the Gauge is its current value**, not a percentage. "%ld %%"
  reads as a percentage only when the maximum is 100. For "file 44 of 240",
  put the count in the status line and leave the bar's text empty.
- **Status lines do not widen the window.** A Zune text is measured when the
  window opens; a longer message later is cut off at the window's edge. Open
  the window wide enough for the longest message, or keep messages short.
- **One bar per task.** If a window runs two tasks, give each its own group
  with its own bar, status line and buttons.

## Examples

The [demonstration program](../demos/progress.c) shows one window with three
cases. Its work is simulated, one step every 50 ms:

1. **Known amount of work**: Render fills a Gauge from 0 to 100 "lines";
   Stop ends it and says where it stopped.
2. **Unknown duration**: Search runs a Busy bar for about 4 seconds, then
   reports a result. This case has no Stop button; a real search should have
   one.
3. **Done or not done**: Copy fills a Gauge for 240 "files" and ends with
   "Done", or, with the outcome set to "Fails part way", with an error at
   file 145.

Use it to see the states above on your own system, and as a starting point
for code. Build and run instructions are under [For developers](#for-developers).

## Zune, MUI 3.8 and MUI 5

Zune follows MUI, so programs written for MUI use the same classes and
attributes. The differences that matter for progress displays:

| | Zune | MUI 3.8 (1997), with Busy.mcc 2.4 | MUI 5.0 (2021) |
|---|---|---|---|
| Gauge class | Built into muimaster.library | Standard class, Gauge.mui | Standard class, Gauge.mui 21.26 |
| Gauge attributes | Current, Max, Divide, Horiz, InfoText; and DupInfoText, Zune only | Current, Max, Divide, Horiz, InfoText | As MUI 3.8, plus InfoRate (update the text only on every n-th refresh) |
| Largest value | 32-bit; with a large maximum the bar is drawn wrongly (see Limits) | Documented as 16-bit | No limit documented; drawn with 64-bit arithmetic |
| How a Gauge looks | Zune's fill colour; only the Gauge frame can be changed in the Zune settings | *To check* | User settings for gradients, a zebra-stripe effect, and colours or images for the full and empty parts |
| Busy class | Busy.mcc, part of AROS, written for Zune; version 2.4 | Not part of MUI: Busy.mcc 2.4 by Klaus Melchior, a separate class, needs MUI 3.2 or newer | Busy.mcc 21.27, a reimplementation included with MUI 5 |
| How a Busy bar looks | One striped style; no settings | Styles Old, Queue, KnightRider, StarTrek and Psycho, direction and two colours, chosen in its settings | "All known styles" of the original, chosen in the MUI settings |
| Busy speed | "User" speed is a fixed 50 ms | 1 to 250 ms, or the speed from the settings | 1 to 250 ms, or the speed from the settings |
| Busy attributes | Speed, Move, ShowHideIH | Speed, Move, ShowHideIH | Speed, Move, ShowHideIH |
| Sleeping window | Busy pointer, ignores input, cannot be resized | Busy pointer, disabled, cannot be resized | As MUI 3.8 |

Busy is not a feature of a MUI version: in MUI 3.8 it is a third-party class,
and MUI 5 ships its own copy. A program that uses Busy needs the Busy.mcc of
the system it runs on.

Sources: the MUI 3.8 developer archive, the Busy.mcc 2.4 archive and the
MUI 5.0 release (autodocs, ChangeLog), linked under [Sources](../sources.md).
The style names of Busy.mcc 2.4 are read from its settings program, not
seen running; the MUI 5 entries are from its documentation and ChangeLog,
not seen running.

## For developers

### Classes

| Element | Class | Header | Installed as |
|---|---|---|---|
| Gauge | `MUIC_Gauge`, `GaugeObject` | `<libraries/mui.h>` | part of muimaster.library |
| Busy | `MUIC_Busy` ("Busy.mcc"), `BusyObject`, `BusyBar` | `<mui/Busy_mcc.h>` | `SYS:Classes/Zune/Busy.mcc` |

If Busy.mcc is missing, creating the window fails; tell the user which file
is missing.

Main attributes:

- `MUIA_Gauge_Horiz` (at creation only): TRUE for a horizontal bar.
- `MUIA_Gauge_Max`: the total, default 100. `MUIA_Gauge_Current`: the value
  now, from 0 to Max.
- `MUIA_Gauge_InfoText`: the text in the bar; `%ld` is replaced by the
  current value. `""` gives the bar a text line's height without a text.
- `MUIA_Busy_Speed`: `MUIV_Busy_Speed_User` to move, `MUIV_Busy_Speed_Off` to
  stop, or a step time in milliseconds.
- `MUIM_Busy_Move`: move a stopped bar by one step, for example once per item
  of work, so it moves only while work is really done.
- `MUIA_Busy_ShowHideIH` (at creation): run the bar's timer only while it is
  shown, for a bar on a page that is not always visible.

### Minimal example

A group for a task with a known total, and a Busy bar that starts still:

```c
#include <libraries/mui.h>
#include <mui/Busy_mcc.h>

Child, VGroup, GroupFrameT("Copying files"),
    Child, gauge = GaugeObject, GaugeFrame,
        MUIA_Gauge_Horiz, TRUE,      /* the default is vertical */
        MUIA_Gauge_Max, total,       /* the number of files */
        MUIA_Gauge_InfoText, "",     /* a text line's height, no text */
        End,
    Child, status = TextObject, MUIA_Text_Contents, "Ready.", End,
    Child, stop = SimpleButton("_Stop"),
    End,
Child, busy = BusyObject, GaugeFrame,
    MUIA_Busy_Speed, MUIV_Busy_Speed_Off,
    End,
```

After opening the window, and while the work runs:

```c
set(win, MUIA_Window_Open, TRUE);
/* Busy.mcc 2.4 ignores the speed given at creation (see Limits). */
set(busy, MUIA_Busy_Speed, MUIV_Busy_Speed_Off);

/* after each file */
set(gauge, MUIA_Gauge_Current, done);
snprintf(line, sizeof(line), "Copying file %ld of %ld", done + 1, total);
set(status, MUIA_Text_Contents, line);

/* a search starts, and ends */
set(busy, MUIA_Busy_Speed, MUIV_Busy_Speed_User);
set(busy, MUIA_Busy_Speed, MUIV_Busy_Speed_Off);

/* the task failed part way: the bar stays where it is */
set(status, MUIA_Text_Contents, "Disk full at file 145 of 240. Files 1-144 were copied.");
set(stop, MUIA_Disabled, TRUE);
```

These fragments build without warnings for mainline AROS and ABIv11. They
were not run on their own; the demonstration runs the same calls.

Do the work in steps and let Zune handle input between them, so the window
redraws and Stop can be pressed. The demonstration does one step per timer
tick in its main loop and passes Zune only the signals that arrived; the
comments in its loop say why.

Zune keeps the pointer you give as `MUIA_Gauge_InfoText`, and takes a new
text only when it differs from the old one. If you refill one buffer and set
it again, the Gauge does not notice. Put the changing number in `%ld`, or
create the Gauge with `MUIA_Gauge_DupInfoText, TRUE` (Zune only).

### The demonstration

[Download `progress.c`](../demos/progress.c), one C file.

```text
progress [AUTO] [CHECK] [BUSY=<path of a Busy.mcc>]
  AUTO   start all three cases at once (case 3 ends in an error)
  CHECK  print a few Gauge attribute checks and quit without a window
  BUSY   open that Busy.mcc first, so it is the class in use
         (run "Avail FLUSH" before, so no other copy is loaded)
```

```sh
# mainline AROS x86_64, with the Developer directory of a mainline build
x86_64-aros-gcc --sysroot <build>/bin/pc-x86_64/AROS/Developer \
    -O2 -Wall -Wno-pointer-sign -o progress progress.c

# ABIv11 x86_64 (GCC 10.5, SDK 202609)
x86_64-aros-gcc --sysroot <ABIv11 SDK> \
    -O2 -Wall -Wno-pointer-sign -o progress progress.c
```

The demonstration creates its Busy bar with `MUIV_Busy_Speed_Off` and does not
set it again after opening, so with the current Busy.mcc its idle bar moves.
That is the first item under Limits.

## Limits and development

### Current behaviour

| What happens | Effect | What to do now | Checked |
|---|---|---|---|
| Busy ignores the speed given when the bar is created. A bar meant to start still moves at once, and a speed in milliseconds is not used. | An idle window looks busy. | Set the speed again after the window has opened, as in the example. | *runtime* |
| After `MUIV_Busy_Speed_User` is set, reading `MUIA_Busy_Speed` returns 50, not `MUIV_Busy_Speed_User`. | The program cannot read back whether the bar was set to the user speed. | Keep your own note of whether the bar is running. | *runtime* |
| With `MUIA_Gauge_Divide`, every later change to the Gauge divides its value again, even a change of its text or maximum. | The bar jumps back or empties without reason. | Do not use Divide; divide the values yourself. | *runtime* |
| With a very large maximum, the filled part is drawn wrongly: above about 7 million for a 600-pixel bar. | Totals counted in bytes of large files show a wrong bar. | Scale the values, for example to a maximum of 1000. | *source* |
| A vertical Gauge with a maximum of 0 divides by zero when drawn. The horizontal one checks for it. | The program may crash. | Never set a maximum of 0. | *source* (not run) |
| A status line does not widen the window for a longer message. | The end of the message is cut off. | Open the window wide enough, or keep messages short. | *runtime* |

The Busy speed at creation and the Divide behaviour were seen on mainline
AROS (nightly of 2026-09-23) and on ABIv11 2026.09, both with
muimaster.library 19.80 and Busy.mcc 2.4. Reading back the speed and the cut
status line were seen on mainline only. The two Gauge drawing items come
from reading the Zune source, not from a test.

### Prepared fix: Busy speed at creation

A fix for the first two items has been written for mainline AROS. It is not
in any AROS release yet; until it is, use the workaround above.

| Busy.mcc 2.4 as installed today | With the prepared fix (not released) |
|---|---|
| ![Current Busy.mcc: the idle bar moves between two screenshots](images/progress-busy-current-anim.png) | ![With the fix: the idle bar stays still](images/progress-busy-fixed-anim.png) |
| The idle window of the demonstration: the bar created still moves anyway. | The same window with the fixed class: the bar stays still until a task starts. |

*Each picture alternates two screenshots taken 0.4 seconds apart, on
mainline AROS.*

### Possible improvements

Proposals for consideration:

- Gauge: fix the Divide behaviour, and draw with 64-bit arithmetic as MUI 5
  does.
- Busy: settings for style, colours and speed, as Busy.mcc 2.4 and MUI 5
  have.

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter "Some
basics", sections "Feedback" and "Waiting"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/basics_of_the_gui.html)),
sets the rules the advice above follows:

- "Users expect to see an immediate reaction to every action."
- For measured work, show a progress requester with a gadget that stops the
  activity.
- Prefer a progress requester to an animated pointer: the pointer changes as
  soon as the user works in another program's window.
- "Don't tie a wait pointer to the progress requester", or the user may think
  Stop cannot be used.
- "Don't show multiple cycles in the same progress bar."

The **MUI 3.8 autodocs** (Stefan Stuntz, 1997,
[archive](https://aminet.net/package/dev/mui/mui38dev)) call the gauge "useful
for some kind of progress display" and advise an empty info text at creation
for a text that will change. They also recommend putting the application to
sleep for time-consuming actions. With a Stop button, keep that window awake;
other windows of the program can sleep.

**Busy.mcc** was written by Klaus Melchior (1994-97,
[Aminet](https://aminet.net/package/dev/mui/MCC_Busy2_4)) as "a MUI custom
class which should be displayed if a MUI application is busy", after the
striped bar of a Macintosh search.

## Tested on

Mainline AROS x86_64 (nightly of 2026-09-23, muimaster.library 19.80) and
ABIv11 2026.09 x86_64 (muimaster.library 19.80), both with Busy.mcc 2.4 and
default Zune settings, on 2026-10-25. Zune source read at mainline
`827810f5f1`.
