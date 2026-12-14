---
type: reference
updated: 2026-12-10
title: Discrete slider
group: values
status: draft
classes: Stepslider (Z, mainline only); zk_steps (K)
summary: Select one of a small set of ordered values.
---

# Discrete slider

A slider with labelled steps. The user picks one of a few ordered settings,
such as a compression level from "Fast" to "Best", by moving a knob between
marks. The marks show how many steps there are; the program shows the name
of the chosen one.

![A window with three discrete sliders: compression, preview quality and a disabled detail level](images/discrete-slider-demo.png)

*Three uses of a discrete slider: compression level, preview quality and
an optional level of detail.*

Zune's class is **Stepslider**, a separate class in mainline AROS. On
systems without it, **zk_steps** from zunekit gives the same slider as
a component compiled into the program. Both are built on Zune's Numeric
class. See [For developers](#for-developers).

![The same three sliders drawn by Stepslider on mainline AROS](images/stepslider-window.png)

*The demonstration built with Stepslider. It looks and works as with
zk_steps.*

## In a real program

![Unarc's start window: a Compression slider between "Faster" and "Smaller", with the chosen level "Normal" beside it](images/discrete-slider-unarc.png)

Unarc, an archiver for AROS in development, uses it for the compression
level of the next archive. The number of steps follows the chosen format:
two for LhA (Store only, Normal), four for ZIP (Store only, Fast, Normal,
Best), three for 7z and tar.gz. The level is used when the user packs, and
each format keeps its own.

## When to use it

Use a discrete slider for **a few settings that have an order**, where
moving one way means more of something and the other way less:

- compression: Fast, Normal, Best;
- quality: Low, Medium, High;
- detail: Basic, Extended, Full.

Keep the set small enough that each position is easy to select. The steps
should form a meaningful scale.

| You need | Use | Why |
|---|---|---|
| One of a few ordered settings | **Discrete slider** | Shows the order and where the choice sits on it. |
| A number from a wide range (a volume, a size in pixels) | **Slider** | Shows the number itself; many values. |
| One of a few options with no order (a file format, a language) | **Cycle** | Compact; does not suggest a scale. |
| A small set of options the user should see at once | **Radio buttons** | Every option is visible, with no order implied. |
| On or off | **Checkbox** | Two states need no slider. |

## How it works

### What the user can do

- **Click or drag**: a click anywhere on the slider moves the knob to the
  nearest mark; a drag moves it from mark to mark. The knob looks pressed
  while it is held.
- **Keyboard**, once the slider has the focus (Tab moves the focus; a click
  does not give it):
  - Left and Right move one step;
  - Shift+Left and Shift+Right go to the first and the last step;
  - Space goes back to the slider's default step.
  Home and End do nothing.
- **Mouse wheel** over the slider, without the focus: wheel down moves to
  the next step to the right, wheel up to the left.
- **At either end** the slider stops: one more key press or wheel step
  changes nothing and reports nothing.

The keys are Zune's standard keys for all Numeric gadgets, set in the Zune
settings; the list above is the default.

### What the slider shows

- A groove, filled up to the knob as a gauge is.
- A mark under every step.
- Labels supplied by the application: the selected value beside or below
  the slider, and descriptions at either end, such as "Faster" and "Smaller".

### The slider and the program

| The slider | The program |
|---|---|
| Keeps the chosen step as a number from 0 to the number of steps minus one. | Gives each step its name and its meaning, for example "Fast" is ZIP level 1. |
| Moves between steps with the mouse, keys and wheel, and stops at the ends. | Shows the name of the chosen step and the words at the ends of the scale. |
| Reports every change of the step. | Decides when a change takes effect: at once, or when the user starts the work. |
| Draws itself with the colours of the Zune settings and sizes itself from the font. | Chooses the number of steps, the step to start at and the default for Space. |
| Can be disabled; then it ignores the mouse. | Disables it when the setting does not apply, and explains why if that is not obvious. |
| Updates its range when the number of steps changes. | Updates the labels and chooses the appropriate value for the new options. |

## Designing with it

- **Use short step names** and show the selected name beside the slider.
  Reserve enough space for the longest label in the current font and language
  so changing the value does not shift the layout.
- **Name the ends** of the scale when the direction is not obvious: "Faster"
  on the left, "Smaller" on the right says what moving the knob costs.
- **Keep the direction consistent** across related controls. Use the end
  labels to explain trade-offs such as speed versus compression.
- **Choose an appropriate default** for the task. Set the initial value and
  the Space-key reset value explicitly; restore a saved choice where appropriate.
- **Make the effect clear.** Place settings applied by a command beside that
  command's other options. For immediate changes, update the relevant content
  as the user selects a step.

![Preview quality applied at once: the line "Preview size: 640 x 480" under the slider set to High](images/discrete-slider-at-once-high.png)

*Immediate feedback: selecting High updates the displayed preview dimensions.*

## States and layout

![The compression slider with a dashed focus frame](images/discrete-slider-focus.png)

*Focus: a dashed frame around the slider, as for other Zune gadgets.*

![A disabled slider, drawn faded, under an unchecked "Show a list" checkbox](images/discrete-slider-disabled.png)

*Disabled: drawn faded; clicks do nothing. It keeps its step.*

![A step name too long to sit beside the slider, shown on its own line under it](images/discrete-slider-long-name.png)

*A long name: put it on a line of its own under the slider.*

![The demonstration window at its smallest width: short sliders, and a status line cut off](images/discrete-slider-narrow.png)

*At minimum width, the track becomes short and the status text is clipped.
Allow more space or put the status on a separate line.*

- **Width**: the slider stretches with the window. Its smallest width allows
  a little room per step, so with many steps the marks crowd.
- **Height**: fixed, one knob plus the marks; it grows with the font.
- **Horizontal only**: there is no vertical version.
- **Long ranges** (Stepslider): when the steps are closer than three
  pixels, only the first and the last mark are drawn.

## Zune, MUI 3.8 and MUI 5

The reviewed Zune and MUI class references provide Slider and Numeric as
building blocks for named values. A Slider subclass can implement
`MUIM_Numeric_Stringify` to display "Fast" instead of "0" on the knob.
Stepslider and zk_steps add tick marks for the available positions and
leave the labels to the application. Stepslider is the mainline form of
zk_steps (added on 2026-11-28).

| | Zune | MUI 3.8 (1997) | MUI 5.0 (2021) |
|---|---|---|---|
| Dedicated control with labelled steps | Stepslider in mainline AROS; zk_steps, supplied by zunekit, elsewhere | None found in the reviewed class reference | None found in the reviewed class reference |
| Slider that shows the step's name in its knob | Possible: a Slider subclass with its own Stringify (Zune's Slider uses it for the knob text and width) | Documented, with the "Slidorama" demo | Documented, same text |
| Marks under the steps | Stepslider, zk_steps | Not documented; the Scale class draws a 0-100 % ruler, meant for gauges | As MUI 3.8 |
| Keyboard and wheel | Numeric: Tab, cursor keys, Space for the default | Numeric: Tab, cursor keys, control character | As MUI 3.8 |
| Click beside the knob | Stepslider, zk_steps: jumps to the nearest step | *To check* | The knob moves towards the click and repeats while the button is held |
| How the knob looks | Stepslider and zk_steps use the colours of the Zune settings | *To check* | Knob styles chosen by the user |

The MUI columns come from the autodocs of the MUI 3.8 developer archive and
of MUI 5.0 (`MUI_Numeric.doc`, `MUI_Slider.doc`) and from the MUI 5
ChangeLog; MUI itself was not run. Zune's Slider with a Stringify subclass
was read in the source, not tried. Slider classes from third parties (for
example on Aminet) were not checked.

## For developers

### Stepslider (mainline AROS)

```c
#include <zune/stepslider.h>

level = MUI_NewObject(MUIC_Stepslider,
    MUIA_Numeric_Min, 0,
    MUIA_Numeric_Max, 2,          /* three steps: 0, 1, 2 */
    MUIA_Numeric_Value, 1,
    MUIA_Numeric_Default, 1,
    MUIA_CycleChain, 1,
    TAG_DONE);
```

Stepslider is a subclass of Numeric with no attributes of its own: the
steps are the values from `MUIA_Numeric_Min` to `MUIA_Numeric_Max`. The
range can start at any number, and `MUIA_Numeric_Reverse` puts the
first step at the right. Read, set and follow the step with
`MUIA_Numeric_Value`, as in the example below. The class file is
`SYS:Classes/Zune/Stepslider.mcc`; `MUI_NewObject` returns NULL where
it is missing, so a program for several systems can fall back to
zk_steps.

### zk_steps (any system)

- `zk_steps.c` and `zk_steps.h` from zunekit's `src/`, at a revision you pin.
  Compile them with your program; there is nothing to install.
- muimaster.library, for the Numeric class. Nothing else.
- Licence: MIT.

### Calls

| Call | Does |
|---|---|
| `zk_steps_init()` | Creates the class; once, before the first slider. Returns 0 on failure. |
| `zk_steps_new(count, value, tags)` | A slider with `count` steps (at least 2) at step `value`; `tags` may add `MUIA_CycleChain`, `MUIA_Numeric_Default`, `MUIA_Disabled` and so on. NULL on failure. |
| `get(obj, MUIA_Numeric_Value, &v)` | Reads the step, 0 to count-1. |
| `set(obj, MUIA_Numeric_Value, i)` | Sets the step, with a notification; add `MUIA_NoNotify, TRUE` to set it without one. |
| `MUIM_Notify` on `MUIA_Numeric_Value` | Tells the program when the user changes the step. |
| `set(obj, MUIA_Numeric_Max, count - 1)` | Changes the number of steps; the step is kept within the new range. |
| `zk_steps_exit()` | Deletes the class, after the last slider is disposed. |

### Minimal example

```c
#include <libraries/mui.h>
#include "zk_steps.h"

static const char *names[] = { "Fast", "Normal", "Best" };
static const int zip_levels[] = { 1, 6, 9 };

struct TagItem more[] = {
    { MUIA_CycleChain, 1 },          /* reachable with Tab */
    { MUIA_Numeric_Default, 1 },     /* Space returns to "Normal" */
    { TAG_DONE, 0 } };

if (!zk_steps_init())                /* once, before the first slider */
    return 20;
level = zk_steps_new(3, 1, more);    /* three steps, starting at "Normal" */

/* in the window */
Child, HGroup,
    Child, Label1("Compression"),
    Child, Label1("Faster"),
    Child, level,
    Child, Label1("Smaller"),
    Child, t_level = TextObject,
        MUIA_FixWidthTxt, "Normal",   /* the longest name */
        MUIA_Text_Contents, names[1],
        End,
    End,

DoMethod(level, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime,
         app, 2, MUIM_Application_ReturnID, ID_LEVEL);

/* in the main loop, on ID_LEVEL: show the name */
get(level, MUIA_Numeric_Value, &v);
set(t_level, MUIA_Text_Contents, names[v]);

/* when the work starts: give the step its meaning */
chosen = zip_levels[v];

/* at the end, after disposing the application */
zk_steps_exit();
```

These fragments build without warnings for mainline AROS and ABIv11; they
were not run on their own. The demonstration below runs the same calls.

### Demonstration

[Download `discrete-slider.c`](../demos/discrete-slider.c) to try three
interaction patterns:

- **Apply on command:** choose a compression level, then press Pack.
- **Apply immediately:** change the quality and watch the dimensions update.
- **Enable an optional setting:** turn on the detail slider with a checkbox.

The example simulates the application actions. Build it for Stepslider
with a mainline SDK:

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign \
    -DUSE_STEPSLIDER -o discrete-slider discrete-slider.c
```

Or build it with `zk_steps.c` from zunekit, for any system:

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign \
    -I<zunekit>/src -o discrete-slider discrete-slider.c <zunekit>/src/zk_steps.c
```

`<SDK>` is the ABIv11 SDK, or the Developer directory of a mainline build.
`discrete-slider LOG <file>` writes a line for every step the sliders report.

## Status and limits

Stepslider is part of mainline AROS. The zk_steps API is experimental:
pin the zunekit revision used by your application. The rows below hold
for both.

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A click does not give the slider the keyboard focus. | Keys do nothing until the user presses Tab. | Add the slider to the cycle chain (`MUIA_CycleChain`) so it is reachable with Tab. This does not add click-to-focus. | *runtime* |
| Space sets the slider to its default, and the default is the first step unless the program sets one. | Space jumps to "Store only" or another end step. | Give every slider `MUIA_Numeric_Default`. | *runtime* (with a default); *source* (without) |
| Home and End are not keys for first and last. | Users who expect them get nothing. | Shift+Left and Shift+Right do it; mention them in help if it matters. | *runtime* |
| The slider has no text of its own. | Without a name beside it, the user sees only a position. | Always show the chosen step's name. | *source* |
| Horizontal only. | Cannot be used in a narrow vertical layout. | Use a Cycle there. | *source* |
| With many steps the marks crowd in a narrow window. | Steps are hard to hit with the mouse. | Use fewer steps or allow a wider track. | *runtime* |

## Tested on

ABIv11 2026.09 x86_64 and mainline AROS x86_64 (nightly of 2026-09-23), with
the demonstration, on 2026-10-25: mouse, keys, wheel, disabled state, a long
name and the smallest window width. AROS One 1.3 and ABIv11 2026.09 with
zunekit's own test program on 2026-10-21 and 2026-10-24: clicks between the
marks, drags, keys, wheel, a change of the number of steps, and a drag that
ends while the slider is hidden or disabled. Default Zune settings
throughout.

Stepslider: mainline AROS x86_64, with the class's own test program on
2026-11-22 and 2026-11-28 (clicks, drags, keys, a reversed and a
disabled slider, a range of 0 to 200), and with the demonstration on
the nightly of 2026-12-08 on 2026-12-10.
