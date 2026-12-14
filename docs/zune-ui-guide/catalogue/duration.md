---
type: reference
updated: 2026-12-10
title: Duration
group: feedback
status: draft
classes: Duration (Z, mainline only)
summary: Show a length of time as hours, minutes and seconds, such as the time played or the time left.
---

# Duration

A duration display shows a length of time as hours, minutes and
seconds: the time a recording has run, the position in a track, the
time a copy still needs. The program gives it a number of seconds and
the display formats it. The user reads it and cannot change it. Zune's
class is **Duration**, a separate class in mainline AROS.

![A Recorder window with the time 00:03:27 in a text frame at the top right](images/meters-window.png)

*The recorded time, three minutes and 27 seconds, in a text frame.*

## What you can choose

### Duration display

One line in the form `HH:MM:SS`. From one day on, the number of days
comes first: `2 03:15:00`. The display keeps room for its longest
value, so the window does not change as the time grows.

### Other controls

- Plain [text](label-and-static-text.md) when the time needs words or
  another form, such as "about 2 minutes left" or `03:27` without the
  hours.
- A [progress bar](progress.md) when the user needs to see how much of
  the work is done; a duration can sit beside it.
- A [text field](text-fields.md) or a [number control](number-choice.md)
  when the user sets the time.

## When to use which

| You need | Use |
|---|---|
| A running or remaining time in a fixed form | Duration display |
| A time in words, or without hours | Text the program formats |
| A share of the work done | Progress bar |
| A time the user enters | Text field or number control |

## How to use it

- Say what the time means with a label or by its place: "Elapsed",
  "Remaining", or a position beside the transport buttons of a player.
- Update it once a second. A display that jumps by several seconds
  looks stalled.
- Give it a text frame where it stands among framed values; leave the
  frame out in a status line.
- The display reserves the width of its longest value, a five-digit
  count of days. In a narrow window, put a flexible space beside it or
  show the time as text.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Formats the seconds and redraws when the value changes. | Counts the time and sets the value. |
| Keeps a fixed height and room for the longest value. | Adds the label and chooses the frame. |

## Examples

[Download `meters.c`](../demos/meters.c), the Recorder window on this
page. The time counts while the demonstration pretends to record.

## For developers

### Classes

```c
#include <zune/duration.h>

Child, elapsed = MUI_NewObject(MUIC_Duration,
    TextFrame,
    MUIA_Background, MUII_TextBack,
    MUIA_Numeric_Value, 0,
    TAG_DONE),

set(elapsed, MUIA_Numeric_Value, seconds);
```

Duration is a subclass of Area. It answers a few Numeric attributes but
is not a Numeric object: it has no keys, no wheel and no format string.
The class file is `SYS:Classes/Zune/Duration.mcc`.

| Attribute or method | Use |
|---|---|
| `MUIA_Numeric_Value` | The time in seconds. A negative value counts as 0. |
| `MUIA_Numeric_Default` | The value `MUIM_Numeric_SetDefault` restores; 0 unless set. |
| `MUIA_Numeric_Min`, `_Max` | Read only: 0 and 2147483647. |
| `MUIM_Numeric_Stringify` | Returns the text for a number of seconds, for use elsewhere in the window. |

### Demonstration

```text
meters [NEEDLE] [VERTICAL] [FLAT] [STILL] [LAMPS] [LOG <file>]
```

The options and the build command are on the
[Level meter](level-meter.md#demonstration) page.

## Zune and MUI

Duration was written for AROS (Andy Rexx, added to mainline on
2026-12-07). The class references of MUI 3.8 and MUI 5.0 have no class
for a time display; an MUI program formats the time itself and shows it
in a Text object. ABIv11 systems do not have the class.

Sources: the class lists of the MUI 3.8 developer archive and the
MUI 5.0 release, linked under [Sources](../sources.md). MUI itself was
not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| The form is always `HH:MM:SS`, with days in front from 24 hours on. | No form without hours, and no fractions of a second. | Format the time yourself and show it as text. | *source* |
| The display reserves room for a five-digit count of days. | It is wider than a short time needs. | Put it where the width is free, or show the time as text. | *runtime* |
| The digits are centred in the font the object has. | With a font whose digits differ in width, the text shifts a little as it changes. | Use a font with digits of equal width where that disturbs. | *source* |
| The class exists in mainline AROS only. | A program for ABIv11 cannot use it. | Format the time as text there. | *source* |

## Background

The 1991 Amiga style guide has no time display. Its "Display box" in
"Application gadgets by type"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html))
is a recessed read-only value, which is how the duration appears here
in a text frame.

## Tested on

Mainline AROS x86_64 (nightly of 2026-12-08), on 2026-12-10, with the
demonstration and default Zune settings: a fixed value and a value
counting once a second. The format from one day on, the limits and the
reserved width were read in the class source at `3c5984d3`.
