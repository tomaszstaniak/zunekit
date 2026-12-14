---
type: reference
updated: 2026-12-10
title: Status lamp
group: feedback
status: draft
classes: Lamp (Z)
summary: Show which of a few states the program is in with a small coloured light beside a text.
---

# Status lamp

A status lamp is a small coloured light. It tells the user at a glance
which state something is in: connected or not, recording or stopped,
fine or failed. The user cannot click it. Zune's class is **Lamp**, a
separate class shipped with AROS.

![A Recorder window with a green round lamp beside the word "Recording"](images/meters-window.png)

*A green lamp beside "Recording". The text names the state; the lamp
makes a change easy to notice.*

## What you can choose

### Flat lamp

A small coloured square, 5 to 9 pixels wide. It suits a row in a list
or a line of small text.

### LED

A round lamp with a rim, a highlight and a shaded lower part. It can be
5 to 64 pixels wide, so it can follow a larger font or stand alone as
the main indicator of a window.

![A Lamps window: the twelve predefined colours, each as a flat square and as an LED, and a row of sizes](images/lamp-colours.png)

*The predefined colours, flat and as an LED, and the sizes: five flat,
the same five as LEDs, then LEDs of 12, 18 and 24 pixels.*

### Colours

The class has twelve named states with fixed colours:

| State | Colour |
|---|---|
| Off | Black |
| Ok | Bright green |
| Processing | Green |
| Warning | Dark red |
| Error, Looking up | Red |
| Fatal error, Connecting | Bright red |
| Sending data, Saving data | Yellow |
| Receiving data, Loading data | Blue |

A program can also give its own colour, as red, green and blue values
or as one of the user's Zune pens.

### Other controls

- A [level meter](level-meter.md) for a value that rises and falls.
- A [progress bar](progress.md) for work that moves towards an end.
- Plain [text](label-and-static-text.md) when the state changes rarely
  and needs no emphasis.

## When to use which

| You need | Use |
|---|---|
| A state the user checks at a glance, in a line of text | Flat lamp or a small LED, with the state in words |
| A state shown large, as the main indicator | LED with a diameter |
| A state for every row of a list | Flat lamp |
| A level or an amount | Level meter or progress bar |

## How to use it

### Always with words

Put the state in words beside the lamp. Several named states share a
colour, Warning is a dark red that is easy to take for Error, and some
users cannot tell red from green. The words carry the meaning; the
lamp shows that something changed.

![The Recorder window with a red square lamp beside the words "Too loud"](images/meters-loud.png)

*A flat red lamp with the reason beside it.*

### Few states

Use two or three colours in one window and keep their meaning the same
everywhere in the program: for example dark for stopped, green for
working, red for a fault.

For a state that is not active, use Off. An LED that is off keeps
its rim and shows a dark lens.

![The Recorder window stopped: a dark round lamp beside "Stopped"](images/meters-stopped.png)

*Off: the LED stays visible, dark.*

### Size and place

A lamp has a fixed size and sits at the top left of the room it gets.
Put it in a horizontal group with its text. Choose a diameter close to
the height of the letters beside it; the named sizes are small beside
normal text.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the lamp in the colour of the state, flat or as an LED. | Sets the state when it changes. |
| Keeps the lamp at its fixed size. | Chooses the size, and writes the state in words beside it. |

## Examples

[Download `meters.c`](../demos/meters.c), the Recorder window on this
page. `LAMPS` opens the window with all colours and sizes, and `FLAT`
shows the Recorder's lamp as a flat square.

## For developers

### Classes

```c
#include <mui/Lamp_mcc.h>

Child, HGroup,
    Child, lamp = LampObject,
        MUIA_Lamp_Color, MUIV_Lamp_Color_Off,
        MUIA_Lamp_Style, MUIV_Lamp_Style_LED,
        MUIA_Lamp_Diameter, 12,
    End,
    Child, state = TextObject, MUIA_Text_Contents, (IPTR)"Stopped", End,
    Child, HSpace(0),
End,

set(lamp, MUIA_Lamp_Color, MUIV_Lamp_Color_Ok);
set(state, MUIA_Text_Contents, (IPTR)"Recording");
```

The class file is `SYS:Classes/Zune/Lamp.mcc`.

| Attribute | Use |
|---|---|
| `MUIA_Lamp_Color` | One of `MUIV_Lamp_Color_Off`, `_Ok`, `_Warning`, `_Error`, `_FatalError`, `_Processing`, `_LookingUp`, `_Connecting`, `_SendingData`, `_ReceivingData`, `_LoadingData`, `_SavingData`; or a pointer to three ULONGs for red, green and blue. |
| `MUIA_Lamp_Red`, `_Green`, `_Blue` | An own colour, one part at a time. `MUIM_Lamp_SetRGB` sets all three. |
| `MUIA_Lamp_PenSpec` | An own colour as a `struct MUI_PenSpec`. |
| `MUIA_Lamp_Type` | The named sizes `MUIV_Lamp_Type_Tiny` to `_Huge`: 5, 6, 7, 8 and 9 pixels. Default Medium. |
| `MUIA_Lamp_Style` | `MUIV_Lamp_Style_Flat` (the default) or `MUIV_Lamp_Style_LED`. |
| `MUIA_Lamp_Diameter` | A size in pixels, 5 to 64, used in place of the named size. 0 goes back to the named size. |
| `MUIA_Lamp_Intensity` | Brightness in percent, 0 to 100. Default 100. An LED at 0 looks switched off. |

Style, Diameter and Intensity exist in mainline AROS since 2026-11-28.
An older Lamp ignores them and draws a flat lamp of the named size.

### Demonstration

```text
meters [NEEDLE] [VERTICAL] [FLAT] [STILL] [LAMPS] [LOG <file>]
```

The options and the build command are on the
[Level meter](level-meter.md#demonstration) page.

## Zune and MUI

Lamp.mcc was first written for MUI by Maik Schreiber; MUI 5 ships its
own version. Zune's Lamp has the same colour names, the same five
named sizes and the same colour attributes. For a developer:

- MUI 5 adds the sizes `MUIV_Lamp_Type_Mammoth`, `_Gigantic` and
  `MUIV_Lamp_Type_Size(pixels)`, and a transparent colour type. Zune
  has none of these; use `MUIA_Lamp_Diameter` for a size in pixels.
- The MUI 5 autodoc calls the named colours user-configured. In Zune
  they are fixed in the class.
- `MUIA_Lamp_Style`, `MUIA_Lamp_Diameter` and `MUIA_Lamp_Intensity` are
  Zune's own and unknown to MUI.

Sources: `MCC_Lamp.doc` and `Lamp_mcc.h` of the MUI 5.0 release, linked
under [Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| Several named states share a colour, and Warning is dark red. | The colour alone does not tell the states apart. | Write the state beside the lamp; give an own colour for a warning. | *runtime* |
| The named sizes end at 9 pixels. | The lamp is small beside normal text. | Set `MUIA_Lamp_Diameter`. | *runtime* |
| The lamp is drawn at the top left of its room. | In a taller row it does not line up with the text. | Give it a diameter close to the text height. | *source* |
| A disabled lamp looks the same as an enabled one. | The lamp does not fade with a disabled group. | Set it to Off when its group is unavailable. | *source* |

## Background

The 1991 Amiga style guide has no status lamp. The MUI 5 autodoc gives
the progress of a connection to a server as the lamp's example, and
most of the named states describe one: looking up, connecting, sending,
receiving.

## Tested on

Mainline AROS x86_64 (nightly of 2026-12-08), on 2026-12-10, with the
demonstration and default Zune settings: the twelve named colours flat
and as LEDs, the five named sizes, diameters of 12, 18 and 24 pixels,
and changes of colour while the window is open. The colour values, the
limits and the drawing position were read in the class source at
`3c5984d3`.
