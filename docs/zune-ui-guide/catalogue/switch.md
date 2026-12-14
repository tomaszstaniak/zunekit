---
type: reference
updated: 2026-12-10
title: Switch
group: actions
status: draft
classes: SlideSwitch (Z, mainline only)
summary: Turn one setting on or off, with an effect the user sees at once.
---

# Switch

A switch has two positions, off and on. The user clicks the side they
want or drags the knob across. Use it for a setting that takes effect
the moment it changes, such as showing notifications. Zune's class is
**SlideSwitch**, a separate class in mainline AROS.

![A Notifications window with three switches: Show notifications and Play a sound are on, Show on the lock screen is off](images/switch-window.png)

*On is the right half, filled and marked "I". Off is the left half,
marked "O".*

## What you can choose

### Switch

A small box with two halves. The knob sits in the half that is chosen
and carries the mark: "I" on a filled knob for on, "O" for off. The
other half is empty.

### Checkbox

A [checkbox](checkbox.md) also holds a yes or no. It fits a form that
the user fills in and then confirms with Save or Use, and it can sit in
a list of several options.

### Other controls

- A [cycle](cycle.md) or [radio buttons](radio-buttons.md) when the two
  states are not on and off, such as Portrait and Landscape.
- A [button](button.md) for an action, such as Connect. A switch holds a
  state; it does not start a task that ends by itself.

## When to use which

| You need | Use |
|---|---|
| A setting that applies as soon as it changes | Switch |
| An option in a form confirmed with Save or Use | Checkbox |
| Several options the user ticks in a list | Checkboxes |
| Two named choices that are not on and off | Cycle or radio buttons |
| An action | Button |

## How to use it

### Label

- Put the label on the left, in the label column, as for other controls.
- Name the thing that is switched: "Show notifications", "Play a sound".
  The label must read correctly in both positions, so do not write
  "Enable" or "Disable" in it.
- The switch shows only "O" or "I". If the state needs words, such as
  "Connected", show them in a text beside the switch.

### Effect

Apply the change at once. If the program can only apply it later, with
Save or after a restart, use a checkbox: a switch that waits looks as
if it had failed.

When the change can fail, such as turning on a network connection, set
the switch back and say why.

### Unavailable

A switch that depends on another one stays visible and is disabled
while it has no effect.

![The same window with Show notifications off: the two other switches are faded](images/switch-off.png)

*Play a sound and Show on the lock screen mean nothing while
notifications are off. They keep their positions.*

### Size and place

A switch has a fixed size that follows the font. In a column group it
would be stretched to the width of the column, so put it in a
horizontal group with a flexible space after it.

### Mouse and keyboard

| Action | Effect |
|---|---|
| Click on a half | Chooses that half. |
| Drag across the middle | The switch follows the pointer; the position at the release stays. |
| Mouse wheel over the switch | Changes the position, without giving it the focus. |
| Right, Down | On. |
| Left, Up | Off. |
| Space | The default position. |
| Return | Nothing. |

The keys work while the switch has the focus. Tab gives it the focus; a
click does not. The switch is in the Tab order only if the program sets
`MUIA_CycleChain`.

![The Show notifications switch with a dotted focus frame](images/switch-focus.png)

*The focus frame after Tab.*

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the two halves and the knob, and moves it with the mouse, the keys and the wheel. | Writes the label, and a text for the state where "O" and "I" are not enough. |
| Reports every change (`MUIA_Numeric_Value`), also during a drag. | Applies the change at once, and sets the switch back if that fails. |
| Fades a disabled switch and ignores clicks on it. | Disables the switches that have no effect. |
| | Adds the switch to the Tab order and sets the default for Space. |

## Examples

[Download `switch.c`](../demos/switch.c), the Notifications window on
this page. The line of text reports the switches; nothing else happens.
`REVERSE` puts On at the left.

## For developers

### Classes

```c
#include <zune/slideswitch.h>

Child, Label1("Show notifications"),
Child, HGroup,
    Child, sw = MUI_NewObject(MUIC_SlideSwitch,
        MUIA_Numeric_Value, MUIV_SlideSwitch_On,
        MUIA_Numeric_Default, MUIV_SlideSwitch_On,
        MUIA_CycleChain, 1,
        TAG_DONE),
    Child, HSpace(0),
End,
```

SlideSwitch is a subclass of Numeric with the fixed range 0 to 1. It
adds no attributes of its own. The class file is
`SYS:Classes/Zune/SlideSwitch.mcc`; `MUI_NewObject` returns NULL where
it is missing.

| Attribute | Use |
|---|---|
| `MUIA_Numeric_Value` | `MUIV_SlideSwitch_Off` (0) or `MUIV_SlideSwitch_On` (1). Any other number counts as on. Notify on it to follow changes. |
| `MUIA_Numeric_Default` | The position Space restores, and the first position when no value is given. Off unless you set it. |
| `MUIA_Numeric_Reverse` | TRUE puts On at the left. The keys and the wheel turn round with it. |
| `MUIA_Numeric_Min`, `_Max` | Fixed at 0 and 1; setting them does nothing. |
| `MUIA_Disabled` | Makes the switch unavailable. |

### Minimal example

```c
DoMethod(sw, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_SHOW);

/* in the main loop, on ID_SHOW */
IPTR on = 0;
get(sw, MUIA_Numeric_Value, &on);
set(sw_sound, MUIA_Disabled, !on);

/* the change failed: put the switch back without a second report */
SetAttrs(sw, MUIA_NoNotify, TRUE, MUIA_Numeric_Value, !on, TAG_DONE);
```

### Demonstration

```text
switch [REVERSE] [LOG <file>]
  REVERSE  switches with On at the left
  LOG      write a line for every change and change of focus
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o switch switch.c
```

`<SDK>` is the Developer directory of a mainline build that has
`zune/slideswitch.h`.

## Zune and MUI

SlideSwitch was written for AROS (Andy Rexx, added to mainline on
2026-11-15). The class references of MUI 3.8 and MUI 5.0 have no switch
class; an MUI program uses a checkbox, or a cycle with two entries.
ABIv11 systems do not have the class.

Sources: the class lists and autodocs of the MUI 3.8 developer archive
and the MUI 5.0 release, linked under [Sources](../sources.md). MUI
itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A click does not give the switch the focus. | Keys do nothing until the user presses Tab. | Set `MUIA_CycleChain` so Tab reaches it. | *runtime* |
| The switch is not in the Tab order by default. | Keyboard users cannot reach it. | Set `MUIA_CycleChain`. | *source* |
| The marks are always "O" and "I". | The program cannot show "On" and "Off" or translated words inside the switch. | Show the state in a text beside it where needed. | *source* |
| A drag cannot be cancelled: the position at the release counts, wherever the pointer is. | A user who changes their mind must drag back. | None in the program. | *source* |
| The switch reports each crossing of the middle during a drag. | A program that does slow work for each change repeats it. | Keep the work for a change short. | *source* |
| The class exists in mainline AROS only. | A program for ABIv11 cannot use it. | Use a checkbox there. | *source* |

## Background

The 1991 Amiga style guide has no switch; for a yes or no it describes
the check box ("Application gadgets by type",
[1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)).
The MUI 3.8 documentation offers the checkmark for the same job.

## Tested on

Mainline AROS x86_64 (nightly of 2026-12-08, muimaster.library 19.83),
on 2026-12-10, with the demonstration and default Zune settings: clicks
on both halves, a drag, a click on a disabled switch, Tab, the arrow
keys, Space and Return. Sizes, the wheel, `MUIA_Numeric_Reverse` and
the handling of a drag were read in the class source at `3c5984d3`.
