---
type: reference
updated: 2026-12-10
title: Level meter
group: feedback
status: draft
classes: Levelmeter (M)
summary: Show a value that changes all the time, such as a sound level, as a row of segments or a needle.
---

# Level meter

A level meter shows a value that moves while the user watches: the
level of a sound, the load of a processor, the strength of a signal.
The user reads it and cannot change it. Zune's class is **Levelmeter**.
It draws a row of segments or a small dial with a needle.

![A Recorder window: a green lamp and "Recording", the time 00:03:27, segment meters for Left and Right, the recorded signal, Record and Stop](images/meters-window.png)

*Left and Right are segment meters. Right has reached the amber
segments.*

## What you can choose

### Segments

A row of blocks that light up from the start to the current value. The
last blocks of the scale can be a warning zone and a critical zone:
lit blocks are green, then amber, then red. The meter can be
horizontal or vertical, and it stretches with the window.

![The Recorder window with vertical segment meters above the labels Left and Right](images/meters-vertical.png)

*Vertical meters fill from the bottom.*

### Needle

A small dial with a needle that swings from left to right. It has one
fixed size. Use it where the look of an instrument fits the program.

![The Recorder window with two needle dials above the labels Left and Right](images/meters-needle.png)

*Needle meters. The dark box under each dial stays empty; the program
puts the label under the meter.*

### Other controls

- A [progress bar](progress.md) for work that moves towards an end.
- A [status lamp](status-lamp.md) when the user only needs to know
  which state the program is in.
- A [slider](number-choice.md) when the user sets the value.

## When to use which

| You need | Use |
|---|---|
| A level that rises and falls, with a limit that matters | Segments, with warning and critical zones |
| A level in a narrow, tall space | Vertical segments |
| The look of an instrument | Needle |
| Progress of a task | Progress bar |
| One of a few states | Status lamp |

## How to use it

### Scale and zones

- Set the range to the values the source can give
  (`MUIA_Numeric_Min`, `MUIA_Numeric_Max`).
- Choose the number of segments by how exactly the user must read the
  level. Twenty segments over a range of 0 to 100 give steps of five.
- Mark as warning and critical only the segments where the user must
  act, such as a recording that is too loud. Without such a limit, set
  both zones to zero and the whole meter stays green.
- The colours of the segments are fixed. Do not rely on colour alone
  for a state the user must not miss: say it in words too, as
  "Too loud" does below.

![The Recorder window with a red lamp and "Too loud": the Left meter has reached its red segments](images/meters-loud.png)

*The Left meter is in the critical zone, and the text says what that
means.*

### Label and number

A meter shows neither its name nor its value. Put a label beside or
under it. Where the exact number matters, show it in a text beside the
meter.

### Updating

Set the value as often as the source changes; a few times a second is
enough for the eye. Set it to the minimum when the source stops, so the
meter does not keep showing the last level.

![The Recorder window stopped: a dark lamp, "Stopped", and both meters empty](images/meters-stopped.png)

*Stopped: no segment is lit.*

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the segments or the needle for the current value. | Sets the range and the value, and resets the value when the source stops. |
| Colours the warning and critical segments. | Decides where the zones start, and says in words what they mean. |
| Stretches a segment meter with the window. | Adds the label and, where needed, the number. |

## Examples

[Download `meters.c`](../demos/meters.c), the Recorder window on this
page. The levels are made up; nothing is recorded. `NEEDLE` shows
needle meters and `VERTICAL` vertical segments.

## For developers

### Classes

```c
Child, Label("Left"),
Child, meter = LevelmeterObject,
    MUIA_Numeric_Min, 0,
    MUIA_Numeric_Max, 100,
    MUIA_Levelmeter_Style, MUIV_Levelmeter_Style_Segments,
    MUIA_Levelmeter_Segments, 20,
    MUIA_Levelmeter_WarningSegments, 4,
    MUIA_Levelmeter_CriticalSegments, 2,
End,

set(meter, MUIA_Numeric_Value, level);
```

Levelmeter is a subclass of Numeric, built into muimaster.library.
Header: `libraries/mui.h`.

| Attribute | Use |
|---|---|
| `MUIA_Numeric_Min`, `_Max`, `_Value` | The range and the level. |
| `MUIA_Levelmeter_Style` | `MUIV_Levelmeter_Style_Needle` (the default) or `MUIV_Levelmeter_Style_Segments`. |
| `MUIA_Levelmeter_Segments` | The number of segments, 1 to 256. Default 16. |
| `MUIA_Levelmeter_Horiz` | FALSE for a vertical segment meter. No effect on a needle. |
| `MUIA_Levelmeter_WarningSegments` | How many segments below the critical zone are amber. Default 2. |
| `MUIA_Levelmeter_CriticalSegments` | How many segments at the end of the scale are red. Default 1. |

The style, segment and zone attributes are Zune's own and exist in
mainline AROS since 2026-11-14. On an older Zune they are ignored and
the meter is a needle.

### Demonstration

```text
meters [NEEDLE] [VERTICAL] [FLAT] [STILL] [LAMPS] [LOG <file>]
  NEEDLE    needle meters instead of segments
  VERTICAL  vertical segment meters
  FLAT      a flat lamp instead of an LED
  STILL     a fixed picture of a recording: nothing moves
  LAMPS     also open a window with the lamp colours, sizes and styles
  LOG       write a line for every action and every click in the signal
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o meters meters.c
```

`<SDK>` is the Developer directory of a mainline build that has
`zune/duration.h`.

## Zune and MUI

MUI 3.8 and MUI 5 have Levelmeter as a needle meter with one attribute
of its own, `MUIA_Levelmeter_Label`, a short text shown in the meter.
For a developer:

- Zune does not show the label: the attribute is accepted and nothing
  is drawn. Put a text under the meter.
- The segment style and its attributes exist only in Zune.

Sources: the Levelmeter autodocs of the MUI 3.8 developer archive and
the MUI 5.0 release, linked under [Sources](../sources.md). MUI itself
was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| `MUIA_Levelmeter_Label` draws nothing. | The box under a needle stays empty. | Put a label under the meter. | *source* |
| The needle meter has one fixed size. | It does not grow with the window or the font. | Use segments where the size must follow the layout. | *source* |
| The segment colours are fixed in the class. | They do not follow the user's Zune colours. | Say a critical state in words too. | *source* |
| A meter shows no number. | The user cannot read the exact value. | Show it in a text beside the meter. | *runtime* |

## Background

The 1991 Amiga style guide has no meter. The MUI 3.8 autodoc describes
Levelmeter as a display for a Numeric value and points to MUI's
"Slidorama" demonstration.

## Tested on

Mainline AROS x86_64 (nightly of 2026-12-08, muimaster.library 19.83),
on 2026-12-10, with the demonstration and default Zune settings:
horizontal and vertical segments with warning and critical zones,
needle meters, changing levels and the stopped state. Defaults, limits
and the label were read in the Zune source at `3c5984d3`.
