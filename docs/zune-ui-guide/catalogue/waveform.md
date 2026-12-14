---
type: reference
updated: 2026-12-10
title: Waveform
group: feedback
status: draft
classes: Waveform (Z, mainline only)
summary: Show the outline of a recorded signal, with a marker for the current position that the user can move with a click.
---

# Waveform

A waveform display draws the outline of a signal over its whole length:
loud parts are tall, quiet parts are thin. A vertical marker shows a
position in it, and a click tells the program where the user wants to
go. Zune's class is **Waveform**, a separate class in mainline AROS.

![A Recorder window with the outline of a recorded signal and a thin vertical marker past its middle](images/meters-window.png)

*The recorded signal. The marker shows the current position.*

## What you can choose

### Waveform

One signal per display. For stereo, put two displays one above the
other. The display stretches with the window in both directions.

### Other controls

- A [level meter](level-meter.md) for the level right now, without its
  history.
- A [slider](number-choice.md) for a position in a track when the shape
  of the sound does not help the user find the place.
- The Graph class for values over time that are not a sound signal,
  such as a processor load.

## When to use which

| You need | Use |
|---|---|
| The shape of a whole recording, and a place in it | Waveform |
| The level at this moment | Level meter |
| A position in a track, without the shape | Slider |
| Measured values over time | Graph |

## How to use it

### The marker

The display reports a click and changes nothing itself. The program
decides what the click means: it moves the marker, starts playing from
there, or ignores it. Move the marker in the same step, so the user
sees that the click arrived.

![The same window after a click near the left end of the signal: the marker has moved there](images/meters-select.png)

*After a click in the first quarter, the program has moved the marker
to that place.*

While a recording plays, set the marker a few times a second.

### Size and frame

Give the display the width of the window and a height of at least a
few lines of text; in a short display quiet and loud parts look alike.
A text frame separates it from the controls around it.

### Empty and unavailable

Without a signal the display shows only its centre line, and clicks do
nothing. Say in a text what the user can do to get one, such as
"Press Record".

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Reduces the samples to an outline and draws it at any width. | Gives the samples, again after every change. |
| Draws the marker at the position it is given. | Sets the position while playing. |
| Reports where the user clicked. | Decides what a click does, and moves the marker. |

## Examples

[Download `meters.c`](../demos/meters.c), the Recorder window on this
page. The signal is made up. A click in it moves the marker.

## For developers

### Classes

```c
#include <zune/waveform.h>

Child, wave = WaveformObject, TextFrame, End,

/* 16-bit signed samples; the class copies what it needs */
DoMethod(wave, MUIM_Waveform_SetSamples, (IPTR)samples, count);

/* the marker: 0 is the left edge, 65535 the right edge */
set(wave, MUIA_Waveform_Position, played * 65535 / total);

/* a click: the class reports it, the program moves the marker */
DoMethod(wave, MUIM_Notify, MUIA_Waveform_Selected, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_SEEK);
```

Waveform is a subclass of Area. The class file is
`SYS:Classes/Zune/Waveform.mcc`; `MUI_NewObject` returns NULL where it
is missing.

| Attribute or method | Use |
|---|---|
| `MUIM_Waveform_SetSamples` | Replaces the signal with `count` samples of type WORD. The array is read during the call and not kept. A count of 0 clears the display. Returns FALSE and keeps the old signal if it fails. |
| `MUIA_Waveform_Position` | The marker, 0 to 65535 from the left to the right edge. `MUIV_Waveform_Position_None` hides it. |
| `MUIA_Waveform_Selected` | The place of the last click, on the same scale. Notify on it. |

The positions have no unit. The program converts between them and
seconds or samples.

### Demonstration

```text
meters [NEEDLE] [VERTICAL] [FLAT] [STILL] [LAMPS] [LOG <file>]
```

The options and the build command are on the
[Level meter](level-meter.md#demonstration) page.

## Zune and MUI

Waveform was written for AROS (Andy Rexx, added to mainline on
2026-12-09). The class references of MUI 3.8 and MUI 5.0 have no
waveform class. ABIv11 systems do not have the class.

Sources: the class lists of the MUI 3.8 developer archive and the
MUI 5.0 release, linked under [Sources](../sources.md). MUI itself was
not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A click only reports a position; the marker does not move by itself. | A program that does not react looks as if it ignored the click. | Set `MUIA_Waveform_Position` when `MUIA_Waveform_Selected` changes. | *runtime* |
| The user cannot drag the marker or choose a range, and there is no keyboard control. | Fine positioning and selections are not possible. | Add buttons or a slider for exact positions. | *source* |
| The signal is reduced to at most 4096 columns of lowest and highest values. | There is no zoom into single samples. | Give the class only the part to show when the user zooms. | *source* |
| The colours are the text and fill colours of the user's Zune settings. | The program cannot colour channels differently. | Label the channels. | *source* |
| A disabled display looks the same as an enabled one. | The user cannot see that clicks are off. | Say it in a text. | *source* |
| The class exists in mainline AROS only. | A program for ABIv11 cannot use it. | None. | *source* |

## Background

The 1991 Amiga style guide and the MUI documentation have no waveform
display. Sound programs draw one so the user can find a place by the
shape of the sound.

## Tested on

Mainline AROS x86_64 (nightly of 2026-12-08), on 2026-12-10, with the
demonstration, default Zune settings, and a Waveform.mcc built from the
mainline source of 2026-12-09, because that nightly does not have the
class yet: a signal of about 80 000 samples, a growing signal, the
marker, and a click. Limits, colours and the empty state were read in
the class source at `3c5984d3`.
