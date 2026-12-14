---
type: reference
updated: 2026-12-10
title: Number choice
group: values
status: draft
classes: Numeric, Numericbutton, Slider, Knob (M); Stepper (Z, mainline only)
summary: Choose a number in a range with a slider, a numeric button, a knob or a stepper; type it when the user knows the exact value.
---

# Number choice

Zune has three controls for a number in a known range: a **slider**, a
**numeric button** and a **knob**. All three are built on the Numeric
class, so they share their keys, limits and the format of the number.
A number the user knows exactly, such as a time in seconds, can also be
typed into a [text field](text-fields.md). Mainline AROS adds a fourth
control, the **stepper**: a number field with a minus and a plus button.

![A Playback window: Volume and Balance sliders, a Repeat numeric button showing 10 times, a Speed knob with 100 % beside it, and a Fade-out field](images/numbers-window.png)

*Volume and Balance are sliders, Repeat is a numeric button, Speed is a
knob, and Fade-out is a text field for digits.*

## What you can choose

### Slider

A bar with a knob that shows the value inside it. The user drags the
knob, or clicks beside it to move one step. Use a slider for a value
whose position in the range matters as much as the number: a volume, a
balance, a brightness. It needs room: give it the width of the window.

The number in the knob can be any text. Balance above shows "Centre",
"2 right" or "3 left" instead of -3 to 3.

### Numeric button

A small button that shows the number. While the user holds the mouse
button down on it, a slider appears under the pointer; the value is set
when the user releases it. Use it where a slider takes too much room, for
a small range such as a count of copies.

### Knob

A round dial. The user turns it by dragging around its centre. It does
not show its value: put the number beside it, as Speed does above. Use a
knob only where the dial fits the subject, such as an audio control; a
slider is clearer elsewhere.

### Stepper

A number field between a minus and a plus button. The user types the
number, or changes it by one with the buttons or the mouse wheel. Use
it for a count the user often changes by one or two, and sometimes
types: copies, a margin, a number of columns. It takes little room and
keeps the value inside its range.

![A Print window: Copies, Scale and Left margin, each a number field with a minus button on its left and a plus button on its right](images/stepper-window.png)

*Three steppers. The unit stands beside the field as a separate text.*

Stepper is a separate class in mainline AROS.

### Text field

A [text field](text-fields.md) that accepts only digits suits a value the
user knows exactly, or a range too large for a slider, such as a port
number. Check the value when the user confirms it.

For one of a few ordered levels, such as Fast, Normal and Best, use the
[discrete slider](discrete-slider.md).

## When to use which

| You need | Use |
|---|---|
| A value in a range, where its position matters | Slider |
| A small range in little room | Numeric button |
| An audio control | Knob, with the number beside it |
| A count the user changes by one, or types | Stepper |
| An exact value, or a large range | Text field for digits |
| One of a few named levels | Discrete slider |

## How to use it

### Range, default and text

- Set the range (`MUIA_Numeric_Min`, `MUIA_Numeric_Max`) to the values
  the program accepts. The user cannot go past them.
- Set a default (`MUIA_Numeric_Default`). Space puts it back: give each
  control the value most users want, so Space restores it.
- Show the unit with the number, through `MUIA_Numeric_Format`: "80 %",
  "3 times". Where the number alone means little, show words instead
  (see [For developers](#for-developers)).
- Put a label on the left, in the label column.

### When the value changes

A slider and a knob report their value all the time while the user
drags. A program that applies the value at once, such as a volume, can
follow it. One that does slow work for each value should wait for the
end of the drag, or for Save or Use. A numeric button reports only when
the user releases it.

### Unavailable

`MUIA_Disabled` fades the control. A text beside it, such as the number
beside a knob, is a separate object: disable it too.

![The Playback window with Balance and Speed faded](images/numbers-disabled.png)

*Balance and the Speed knob are unavailable. The "100 %" beside the
knob is a separate text and stays as it is.*

### Using a stepper

| Action | Effect |
|---|---|
| Click on minus or plus | One down or one up. Holding the button does not repeat. |
| Mouse wheel over the stepper | One per notch, without giving it the focus. Wheel up makes the value smaller. |
| Typing in the field | Changes the text only. |
| Return | Takes the typed number as the value and leaves the field. |
| Tab | Moves on. The typed text stays, and the value does not change. |
| Up, Down | Nothing. |

A number outside the range becomes the nearest limit: 999 in a field
for 1 to 99 becomes 99.

The typed text counts only after Return, a click on a step button, or
a turn of the wheel. A user who types a number and presses Tab sees
the new number while the program still has the old one:

![The Print window: Scale shows 170 while the focus is in Left margin](images/stepper-uncommitted.png)

*Scale shows what the user typed before pressing Tab. The value is
still 100.*

Before the program uses the values, with Print or Save, read the text
of each stepper and set it as the value (see
[For developers](#for-developers)).

A stepper is in the Tab order without `MUIA_CycleChain`. It is as wide
as the longest number of the range it starts with; show the unit in a
text beside it, since the field holds digits only.

![The Print window with Scale faded](images/stepper-disabled.png)

*Scale is unavailable: the field and its buttons fade.*

### Mouse and keyboard

The slider, the numeric button and the knob share these:

| Action | Effect |
|---|---|
| Click on a slider beside its knob | One step towards the click. |
| Drag a slider's knob | The value follows the pointer. |
| Mouse wheel over a control | One step per notch, without giving it the focus. Wheel up makes the value smaller. |
| Right, Down | One step up. |
| Left, Up | One step down. |
| Shift+Down, Shift+Up | Ten steps up or down (one step when the range is smaller than ten). |
| Shift+Right, Shift+Left | Maximum or minimum. |
| Space | The default value. |
| Home, End, Return | Nothing. |

The keys work while the control has the focus. A click does not give it
the focus; Tab does. A shortcut letter set on a slider
(`MUIA_ControlChar`) does nothing.

Neither `SliderObject` nor `MUI_MakeObject(MUIO_Slider)` puts the slider
in the Tab order: set `MUIA_CycleChain`. The same holds for numeric
buttons and knobs.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Keeps the value within the range, steps it with the keys, wheel and mouse, and restores the default with Space. | Sets the range, the default and the format. |
| Shows the number in a slider or numeric button. | Shows the number beside a knob. |
| Reports every change (`MUIA_Numeric_Value`). | Decides whether to act on every change or at the end. |
| | Adds the control to the Tab order. |

## Examples

[Download `numbers.c`](../demos/numbers.c), the Playback window on this
page. Use only reports the values. `DISABLED` starts with Balance and
Speed unavailable.

## For developers

### Classes

| Control | How to build it |
|---|---|
| Slider | `SliderObject, MUIA_Numeric_Min, 0, MUIA_Numeric_Max, 100, End`, or `MUI_MakeObject(MUIO_Slider, label, min, max)` |
| Numeric button | `MUI_MakeObject(MUIO_NumericButton, label, min, max, format)`, or `NumericbuttonObject` |
| Knob | `KnobObject, ..., End` |
| Stepper | `StepperObject, MUIA_Numeric_Min, 1, MUIA_Numeric_Max, 99, End`, with `<zune/stepper.h>` |

Header: `libraries/mui.h`. The `label` of `MUI_MakeObject` only sets a
shortcut letter; it is not shown.

| Attribute | Use |
|---|---|
| `MUIA_Numeric_Min`, `_Max` | The range. Defaults 0 and 100. |
| `MUIA_Numeric_Value` | The value. Notify on it to follow changes. |
| `MUIA_Numeric_Default` | The value Space restores. |
| `MUIA_Numeric_Format` | A printf format for the number, such as `"%ld %%"`. Zune keeps the pointer: keep the string in memory. |
| `MUIA_Numeric_Reverse` | Larger values to the left. |
| `MUIA_Slider_Horiz` | FALSE for a vertical slider. `MUIA_Group_Horiz`, which MUI documents for this, does not work in Zune. |
| `MUIA_Slider_Quiet` | Hides the number inside the knob. |
| `MUIA_Pressed` | TRUE while the user drags a slider, FALSE at the end. |

### Minimal example

```c
Object *volume;

Child, Label1("_Volume"),
Child, volume = SliderObject,
    MUIA_Numeric_Min, 0,
    MUIA_Numeric_Max, 100,
    MUIA_Numeric_Value, 80,
    MUIA_Numeric_Default, 80,
    MUIA_Numeric_Format, (IPTR)"%ld %%",
    MUIA_CycleChain, 1,
    End,

/* Follow every change */
DoMethod(volume, MUIM_Notify, MUIA_Numeric_Value, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_VOLUME);

/* Or act only at the end of a drag */
DoMethod(volume, MUIM_Notify, MUIA_Pressed, FALSE,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_VOLUME_DONE);
```

Words instead of a number come from a subclass that answers
`MUIM_Numeric_Stringify`:

```c
BOOPSI_DISPATCHER(IPTR, balance_dispatcher, cl, obj, msg)
{
    if (msg->MethodID == MUIM_Numeric_Stringify) {
        static char buf[32];
        LONG v = ((struct MUIP_Numeric_Stringify *)msg)->value;
        if (v == 0)
            strcpy(buf, "Centre");
        else
            snprintf(buf, sizeof(buf), "%ld %s", (long)(v < 0 ? -v : v),
                     v < 0 ? "left" : "right");
        return (IPTR)buf;
    }
    return DoSuperMethodA(cl, obj, msg);
}
BOOPSI_DISPATCHER_END

balance_class = MUI_CreateCustomClass(NULL, MUIC_Slider, NULL, 0, balance_dispatcher);
```

A stepper is a String object that answers the Numeric attributes. Take
over what the user typed before using the value:

```c
#include <zune/stepper.h>

copies = StepperObject,
    MUIA_Numeric_Min, 1,
    MUIA_Numeric_Max, 99,
    MUIA_Numeric_Value, 1,
End;

/* on Print: the typed text becomes the value, limited to the range */
IPTR typed = 0, n = 0;
get(copies, MUIA_String_Integer, &typed);
set(copies, MUIA_Numeric_Value, typed);
get(copies, MUIA_Numeric_Value, &n);
```

`MUIA_Numeric_Reverse` swaps the two buttons. `MUIA_Numeric_Format` is
used only by `MUIM_Numeric_Stringify`; the field always shows plain
digits. The class file is `SYS:Classes/Zune/Stepper.mcc`.

### Demonstration

```text
stepper [DISABLED] [LOG <file>]
  DISABLED  Scale unavailable
  LOG       write a line for every change, change of focus and action
```

[Download `stepper.c`](../demos/stepper.c), the Print window. It needs a
mainline SDK that has `zune/stepper.h`.

```text
numbers [DISABLED] [LOG <file>]
  DISABLED  Balance and Speed unavailable
  LOG       write a line for every change, change of focus and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o numbers numbers.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

The Numeric, Slider, Numericbutton and Knob attributes are the same in
MUI 3.8, MUI 5 and Zune's headers. For a developer the differences are:

- MUI arranges a vertical slider with `MUIA_Group_Horiz`; Zune uses
  `MUIA_Slider_Horiz`.
- Zune adds `MUIM_Numeric_ValueToScaleExt`.
- Stepper was written for AROS (Andy Rexx, added to mainline on
  2026-11-19). MUI 5 ships NumericString.mcc for the same job: a text
  field with two arrow buttons that understands the Numeric value,
  range, Increase and Decrease. Zune does not have NumericString, and
  ABIv11 systems do not have Stepper.

Sources: the headers and the Numeric, Slider, Numericbutton and Knob
autodocs of the MUI 3.8 developer archive and the MUI 5.0 release, and
`MCC_NumericString.doc` of MUI 5.0, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A knob shows no number. | The user cannot read the value. | Show the number beside it. | *runtime* |
| A shortcut letter on a slider does nothing. | The user cannot reach the slider by its letter. | Do not underline a letter in its label; Tab reaches it. | *runtime* |
| Home and End do nothing; Shift+Left and Shift+Right go to the ends. | Users who expect Home and End get nothing. | None in the program. | *runtime* |
| Up and wheel up make the value smaller. | Users may expect Up to increase it. | None in the program; Right and Down increase it. | *runtime* |
| A numeric button measures itself by formatting every value from the minimum to the maximum. | A large range makes the window slow to open. | Keep numeric buttons to small ranges; use a text field for large ones. | *source* |
| The wheel may change a disabled control. | A faded control can still change its value. | Check the value before using it. | *to check* |
| A stepper takes typed text only on Return, a step button or the wheel. | After Tab the field shows a number the program does not have. | Set `MUIA_String_Integer` as the value before using it. | *runtime* |
| A stepper's buttons do not repeat while held, and Up and Down do nothing. | Large changes need many clicks. | The user types the number; use a slider for wide ranges. | *runtime* (keys); *source* (no repeat) |
| A stepper keeps the width of its first range. | A wider range set later scrolls inside the field. | Create it with the widest range. | *source* |
| A value moved by a change of the range is not reported. | The program misses that the value changed. | Read the value after changing the range. | *source* |
| The button symbols of a stepper do not change at the limits. | The user cannot see that minus or plus will do nothing. | None in the program. | *runtime* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section "Slider"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)):
sliders choose a level or an intensity, such as a volume; a click beside
the knob changes the value by one step, not by a whole page. Zune does
both. The guide also lets a key move the slider, with Shift for the other
direction; Zune's slider ignores its shortcut letter.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks and
dragging on a slider, the numeric button's slider, turning the knob, the
arrow keys with and without Shift, Space, Home, Return, the wheel over a
control without the focus, a shortcut letter on a slider, and the
disabled controls. The demonstration also builds for ABIv11. The range
of the numeric button's measuring and the wheel on disabled controls
were read in the Zune source at `af7c436f`.

The stepper: mainline AROS x86_64 (nightly of 2026-12-08,
muimaster.library 19.83), on 2026-12-10, with `stepper.c` and default
Zune settings: the step buttons, typing with Return and with Tab, a
number outside the range, the wheel, Up and Down, and the disabled
state. The width and the change of the range were read in the class
source at `3c5984d3`.
