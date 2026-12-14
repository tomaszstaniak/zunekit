---
type: reference
updated: 2026-11-17
title: Button
group: actions
status: draft
classes: Text with button macros (M)
summary: Start an action with one click; toggle buttons for an on/off state, repeating buttons for steps.
---

# Button

A button starts an action when the user clicks it: Save, Print, Apply. In
Zune a button is a **Text** object with a button frame and an input mode;
the `SimpleButton` macro builds the usual kind. The same object can also
stay pressed (a toggle button) or repeat while it is held down.

![A Text style window: Bold, Italic and Underline buttons, a size with - and + buttons, and Apply, Reset and Cancel along the bottom](images/buttons-window.png)

*Italic is on, so its button stays pressed. Apply, Reset and Cancel are
action buttons; - and + change the size one step at a time.*

This page covers the button itself. Labels, the order of action buttons
and the difference between Cancel, Stop and Close are on
[Buttons and actions](../guidelines/buttons-and-actions.md).

## What you can choose

### Action button

The ordinary button. It acts when the user releases the mouse button over
it. A user who presses the button and then moves the pointer off it
before releasing cancels the click: nothing happens. Use it for every
action that happens once per click.

### Toggle button

A toggle button stays pressed until it is clicked again. Use it for a
state that is on or off and has a short name, usually in a row of related
buttons: Bold, Italic and Underline above. A toggle button looks like an
action button until it is pressed, so keep toggle buttons together in a
row where their purpose is clear. In a form or a settings window, use a
[checkbox](checkbox.md) instead: its tick shows the state.

### Repeating button

A repeating button acts once when pressed and then again and again while
it is held down, after a short pause. Use it for small steps the user
may want many of: the - and + buttons beside a size, or arrows that move
something one pixel at a time. A single click still gives exactly one
step.

### Small button with a sign

A button labelled with one sign, such as - or +, should keep the size of
its label: give it the weight 0 (`MUIA_HorizWeight`), so that it does not
stretch with the window. Give it a help bubble (`MUIA_ShortHelp`) that
says what it does. The bubble appears when the pointer rests on the
button.

![The help bubble "Larger text" beside the + button](images/buttons-help.png)

*The help bubble of the + button.*

### Button with a picture

Zune can put a picture on the left of the label (`ImageButton`). It
reads the picture from a file; when the file cannot be read, it makes an
ordinary text button with the same label, so the window still works.

## When to use which

| You need | Use |
|---|---|
| Carry out an action: Save, Print, Delete | Action button |
| Open a window that asks for more: "Print...", "Settings..." | Action button with an ellipsis |
| A state with a short name, in a row of styles or tools | Toggle button |
| A setting that is on or off, in a form or settings window | [Checkbox](checkbox.md) |
| Steps the user may repeat many times, such as a size | Repeating buttons, or a number control (see Number choice) |
| One of several fixed choices | Cycle or radio buttons, not a row of buttons |

## How to use it

### Label

Name the action with a verb, in one to three words, and end the label
with an ellipsis when the action opens another window first. The rules
and examples are on
[Buttons and actions](../guidelines/buttons-and-actions.md#button-labels).

Underline one letter of the label as its shortcut: put `_` before it,
as in `"_Apply"`. Choose letters that are unique in the window. See
[Keyboard](#keyboard) for when the letter works.

### Unavailable buttons

When an action cannot be done now, disable its button
(`MUIA_Disabled`) instead of hiding it. The button fades and ignores the
mouse, its shortcut letter and Tab. Keeping it in place shows the user
that the action exists and where it will be.

![The Text style window as it opens: Reset is faded](images/buttons-start.png)

*Reset is unavailable until something has been changed.*

If the focus is on a button when the program disables it, move the focus
to a button the user can use, as the demonstration does after Reset.

### Size and layout

A button is as wide as its label plus the frame, and it grows when its
group gives it more room. Buttons in a row with spaces between them
share the extra width with the spaces when the window gets wider:

![The Text style window made wide: Apply, Reset and Cancel are wider than their labels](images/buttons-wide.png)

*The same window opened wider. The action buttons and the spaces
between them share the extra width.*

To keep buttons at their own width, or to give a row of buttons one
common width, see
[Sizing and weights](groups-and-layout.md#sizing-and-weights).

### Keyboard

| Key | Action button | Toggle button |
|---|---|---|
| Return, with the focus on the button | Presses it. | Switches it on or off. |
| Space, with the focus on the button | Nothing. | Switches it on or off. |
| Its letter, with no object focused | Presses it. | Switches it on or off. |
| Tab, Shift+Tab | Moves the focus to the next or previous object. | The same. |
| Esc | Asks to close the window; the program decides what that means. | The same. |

Tab goes through the buttons in the order they appear in the window and
wraps from the last to the first. A disabled button is skipped.

The shortcut letter of a button did nothing while another button had the
focus. It worked when no object in the window had the focus, as in the
[Checkbox](checkbox.md) demonstration. When the program gives an object
the focus as the window opens, the letters do not work from the start.
Tab and Return always work; see [Known limitations](#known-limitations).

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the frame, the label and the pressed state, and fades a disabled button. | Chooses the label and the shortcut letter. |
| Acts on release, and cancels when the pointer leaves the button before release. | Reacts to the release (`MUIA_Pressed` becoming FALSE), not to the press. |
| Repeats a held repeating button (`MUIA_Timer`). | Does one step for every change of `MUIA_Timer`. |
| Keeps the state of a toggle button (`MUIA_Selected`). | Reads the state when it needs it, or reacts to its change. |
| Skips disabled buttons for the mouse, the letter and Tab. | Disables what cannot be done, and enables it again. |
| Shows the help bubble. | Writes the help text. |

## Examples

[Download `buttons.c`](../demos/buttons.c), the Text style window on
this page. The sample line shows the chosen style; the size is only a
number. Apply does not change a document; it reports the style.

## For developers

### Classes

| Kind | How to build it | Notes |
|---|---|---|
| Action button | `SimpleButton("_Save")`, which is `MUI_MakeObject(MUIO_Button, "_Save")` | A Text object with `ButtonFrame`, the button font and background, centred label, `MUIV_InputMode_RelVerify`, the shortcut letter after `_`, and Tab order. |
| Toggle button | A `TextObject` with the same attributes and `MUIA_InputMode, MUIV_InputMode_Toggle` | There is no macro; see the minimal example. |
| Repeating button | Any button; listen to `MUIA_Timer` | Zune raises `MUIA_Timer` once at the press, again after 300 ms and then every 50 ms while the button is held. |
| Button with a picture | `ImageButton("_Open", "PROGDIR:Images/open.png")` | Zune only; a text button when the file cannot be read. |

Header: `libraries/mui.h` (with `proto/muimaster.h`).

| Attribute | Use |
|---|---|
| `MUIA_Pressed` | FALSE when the user releases the button over it: the action. |
| `MUIA_Selected` | The state of a toggle button. |
| `MUIA_Timer` | Counts up while a button is held: the steps of a repeating button. |
| `MUIA_Disabled` | Makes the button unavailable. |
| `MUIA_ShortHelp` | Text of the help bubble. |
| `MUIA_ControlChar` | The shortcut key, set by `SimpleButton` from the `_` in the label. |
| `MUIA_CycleChain` | Puts the button in the Tab order; `SimpleButton` sets it. |
| `MUIA_HorizWeight` | 0 keeps the button at the width of its label. |

### Minimal example

```c
Object *apply, *bold, *larger;

apply = SimpleButton("_Apply");

/* A toggle button: a text button that stays pressed */
bold = TextObject,
    ButtonFrame,
    MUIA_Font, MUIV_Font_Button,
    MUIA_Background, MUII_ButtonBack,
    MUIA_Text_Contents, (IPTR)"_Bold",
    MUIA_Text_PreParse, (IPTR)"\33c",
    MUIA_Text_HiCharIdx, '_',
    MUIA_ControlChar, 'b',
    MUIA_InputMode, MUIV_InputMode_Toggle,
    MUIA_CycleChain, 1,
End;

/* A small repeating button with a help bubble */
larger = SimpleButton("+");
SetAttrs(larger, MUIA_HorizWeight, 0,
         MUIA_ShortHelp, (IPTR)"Larger text", TAG_DONE);

/* The action: on release over the button */
DoMethod(apply, MUIM_Notify, MUIA_Pressed, FALSE,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_APPLY);

/* The toggle: on every change of state */
DoMethod(bold, MUIM_Notify, MUIA_Selected, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_STYLE);

/* The repeat: one step for every change of MUIA_Timer */
DoMethod(larger, MUIM_Notify, MUIA_Timer, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_LARGER);

/* An action that cannot be done now */
set(reset, MUIA_Disabled, TRUE);
```

### Demonstration

```text
buttons [WIDE] [LOG <file>]
  WIDE   open the window wider than it needs to be
  LOG    write a line for every press, change and change of focus
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o buttons buttons.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's button is the one from MUI 3.8: a Text object made by
`MUI_MakeObject(MUIO_Button)`, with the same input modes and attributes.
For a developer the differences are:

- `ImageButton` and `CoolImageButton` are Zune additions; MUI 3.8 and MUI 5
  have no `MUI_MakeObject` type for a button with a picture.
- MUI 5 adds attributes that Zune does not have, among them
  `MUIA_FrameDynamic` (a frame that appears only under the pointer, for
  toolbars) and `MUIA_DoubleClick`.

Sources: the `libraries/mui.h` headers and the Area autodocs of the MUI
3.8 developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A button's shortcut letter did nothing while another button had the keyboard focus. With no object focused, the letters worked. | After the user has pressed Tab, or when the program gives an object the focus at the start, the letters do not work. | Do not make the letter the only way to a button: Tab and Return reach it. | *runtime* |
| Space does not press an action button. | A user who expects Space to press the focused button gets nothing. | Return presses it. | *runtime* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section "Action gadget"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)):
the action is triggered on release, so the user can roll off the gadget;
a label of one to three words; an ellipsis when the button opens another
window; a gadget pressed with a key looks pressed while the key is down.
Zune's button acts on release, and its source keeps the button pressed
while the key is down; the label rules are up to the program.

The MUI 3.8 developer guide (`MUIdev.guide`, "Style Guide") asks for
keyboard cycle chains and shortcuts in every program, and for button
backgrounds on every button.

The [KDE HIG](https://develop.kde.org/hig/getting_input/) advises against
buttons that stay pressed, because the user cannot see that they can be
switched, and recommends a checkbox instead.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks,
release outside the button, holding - and +, the help bubble, Tab and
Shift+Tab, Return and Space on action and toggle buttons, shortcut
letters with and without a focused object, the disabled Reset, Esc, and
the wide window. The demonstration also builds for ABIv11. The repeat
timing and `ImageButton` were read in the Zune source at
`af7c436f`.
