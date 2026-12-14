---
type: reference
updated: 2026-11-17
title: Checkbox
group: actions
status: draft
classes: Image with checkmark macros (M)
summary: Turn one setting on or off; a dependent option is unavailable while the setting it needs is off.
---

# Checkbox

A checkbox turns one setting on or off. It is a small box that shows a
tick while the setting is on, with a text beside it that names the
setting. In Zune a checkbox is an **Image** object that shows the
checkmark image and changes state on each click; `MUI_MakeObject` with
`MUIO_Checkmark` builds it. The text beside it is a separate label.

![A Saving window with a group "When a document is saved": Make a backup copy (on), Keep all older copies (indented, off), Save automatically (off), Remove spaces at line ends (on), and Save, Use and Cancel](images/checkbox-window.png)

*Four settings of a text editor. "Keep all older copies" depends on the
backup copy, so it is indented under it.*

## What you can choose

### Checkbox

Use a checkbox for a setting that is either on or off and whose name says
what "on" means: "Make a backup copy", "Show hidden files". Each checkbox
is independent of the others; any number can be on.

### Other controls for an on/off choice

- A [toggle button](button.md#toggle-button) stays pressed while its
  state is on. It suits a short name in a row of tools, such as Bold.
  In a form or a settings window a checkbox is clearer.
- A [switch](switch.md) suits a setting that takes effect the moment
  it changes. It is a separate class in mainline AROS only.
- When the two states need their own names, such as "Portrait" and
  "Landscape", the user should see both: use radio buttons or a cycle.
- An action that happens at once, such as "Delete", is a
  [button](button.md), never a checkbox.

## When to use which

| You need | Use |
|---|---|
| One setting, on or off | Checkbox |
| Several independent settings | One checkbox each, in a group |
| A setting that needs another one | A checkbox indented under it, unavailable while that one is off |
| A setting that applies at once, on mainline AROS | Switch |
| Two states with their own names | Radio buttons or a cycle |
| A state in a toolbar or a row of styles | Toggle button |
| An action | Button |

## How to use it

### Text

- **Name the setting so that "on" is clear**: "Make a backup copy", not
  "Backup". Say what happens when the box is ticked, and avoid negative
  names such as "Do not remove spaces": the user then has to work out
  that ticking the box turns something off.
- **Put the text on the right of the box**, in the field column of the
  window, as described in
  [Layout and grouping](../guidelines/layout-and-grouping.md). The boxes
  then line up on the left and the texts can have any length.
- **Underline one letter** of the text as the shortcut, unique in the
  window. See [Keyboard](#keyboard).

![The same settings with the texts in a column on the left of the boxes](images/checkbox-left.png)

*For comparison: texts in a right-aligned column, boxes on their right.
The texts start at different places, so the list is harder to read.*

Long texts make the window wider; Zune does not wrap a label. Keep them
to one line.

![The window with long setting texts: it is much wider](images/checkbox-long.png)

*The same window with long texts.*

### Clicking

The user changes the setting by clicking the box. A click on the text
beside the box does nothing. Keep the text right beside the box, so that
the box is easy to find.

### Dependent settings

A setting that only makes sense when another one is on goes directly
under it, indented. While the first setting is off, make the dependent
checkbox and its text unavailable (`MUIA_Disabled` on both). Keep its
state: when the user turns the first setting on again, the dependent one
comes back as it was.

![Make a backup copy is off; Keep all older copies and its text are faded](images/checkbox-dependent-off.png)

*With the backup copy off, "Keep all older copies" is unavailable.*

When many settings depend on one, the faded settings take room the user
cannot use while it is off. Show or hide the whole group instead; see
[Dynamic layout](groups-and-layout.md#dynamic-layout).

### When the setting takes effect

A checkbox changes nothing on its own in a window with Save, Use and
Cancel: the settings take effect when the user presses Save or Use, and
Cancel leaves them as they were. In a window without these buttons, such
as a panel of view options, a checkbox may act at once; then the effect
should be visible at once. Do not mix the two in one window: the user
could not tell which settings are already in effect.

### Keyboard

| Key | Effect |
|---|---|
| Space or Return | Switches the checkbox that has the focus. |
| Tab, Shift+Tab | Moves to the next or previous object. With no object focused, Tab goes to the first one. |
| Its letter | Switches it while no object has the focus. While another object has the focus, the letter did nothing; see [Known limitations](#known-limitations). |

A checkbox made with `MUI_MakeObject(MUIO_Checkmark)` is not in the
Tab order, unlike a button made with `SimpleButton`. Add it with
`MUIA_CycleChain`; otherwise Tab jumps over every checkbox in the window.
An unavailable checkbox is skipped by Tab.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the box and the tick, and fades a disabled checkbox. | Adds a label with the text, and a shortcut letter in both. |
| Switches the state on a click, Space, Return, or the letter. | Adds the checkbox to the Tab order. |
| Keeps the state (`MUIA_Selected`). | Reads it when the settings are used, or reacts to its change. |
| | Disables dependent settings, and their labels, while they cannot be used. |

## Examples

[Download `checkbox.c`](../demos/checkbox.c), the Saving window on this
page. Save and Use only report the settings. Its options show the
variants above: `LEFT` for texts on the left, `LONG` for long texts and
`NOCHAIN` for checkboxes left out of the Tab order.

## For developers

### Classes

A checkbox is an Image object:

```c
cb = MUI_MakeObject(MUIO_Checkmark, (IPTR)"Make a _backup copy");
```

This gives an Image with `ImageButtonFrame`, the button background,
`MUII_CheckMark`, `MUIV_InputMode_Toggle` and weight 0. The label
argument only sets the shortcut letter: the text is not shown. Add the
text as a label (`LLabel1` for text on the right). The old `CheckMark()`
and `KeyCheckMark()` macros need `MUI_OBSOLETE`; use `MUI_MakeObject` in
new code.

Header: `libraries/mui.h` (with `proto/muimaster.h`).

| Attribute | Use |
|---|---|
| `MUIA_Selected` | The state: TRUE while the box is ticked. Set it for the initial state. |
| `MUIA_Disabled` | Makes the checkbox unavailable; set it on the label too. |
| `MUIA_CycleChain` | Puts the checkbox in the Tab order. Not set by `MUIO_Checkmark`. |
| `MUIA_ControlChar` | The shortcut key, set from the `_` in the label argument. |

### Minimal example

```c
Object *backup, *keep, *keep_text;

/* The box, then its text on the right */
Child, HGroup,
    Child, backup = MUI_MakeObject(MUIO_Checkmark, (IPTR)"Make a _backup copy"),
    Child, LLabel1("Make a _backup copy"),
    Child, HSpace(0),
    End,

/* A dependent setting, indented */
Child, HGroup,
    Child, RectangleObject, MUIA_FixWidthTxt, (IPTR)"MMM", End,
    Child, keep = MUI_MakeObject(MUIO_Checkmark, (IPTR)"_Keep all older copies"),
    Child, keep_text = LLabel1("_Keep all older copies"),
    Child, HSpace(0),
    End,

/* After the window is built */
set(backup, MUIA_Selected, TRUE);
set(backup, MUIA_CycleChain, 1);
set(keep, MUIA_CycleChain, 1);

/* The dependent setting follows the first one */
DoMethod(backup, MUIM_Notify, MUIA_Selected, MUIV_EveryTime,
         (IPTR)keep, 3, MUIM_Set, MUIA_Disabled, MUIV_NotTriggerValue);
DoMethod(backup, MUIM_Notify, MUIA_Selected, MUIV_EveryTime,
         (IPTR)keep_text, 3, MUIM_Set, MUIA_Disabled, MUIV_NotTriggerValue);

/* When the user presses Save or Use */
IPTR on = FALSE;
get(backup, MUIA_Selected, &on);
```

### Demonstration

```text
checkbox [LEFT] [NOCHAIN] [LONG] [LOG <file>]
  LEFT     the texts in a column on the left of the boxes
  NOCHAIN  the checkboxes left out of the Tab order
  LONG     long texts
  LOG      write a line for every change, change of focus and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o checkbox checkbox.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's checkbox is MUI 3.8's: an Image object made by
`MUI_MakeObject(MUIO_Checkmark)`, with the same attributes. Zune has no
third, "mixed" state for a checkbox that stands for several settings of
which only some are on, and the MUI 3.8 and MUI 5 documentation describe
none. The Image class of MUI 5 adds attributes for image specifications
only; none of them changes how a checkbox works.

Sources: the `libraries/mui.h` headers and the Image and Area autodocs of
the MUI 3.8 developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A checkbox's shortcut letter did nothing while a button, a cycle, a text field or another checkbox had the keyboard focus. With no object focused, the letters worked. | After the user has pressed Tab or clicked into a field, the letters may not work. | Do not make the letter the only way to a checkbox from the keyboard: Tab and Space reach it. | *runtime* |
| `MUIO_Checkmark` leaves the checkbox out of the Tab order. | Tab skips every checkbox. | Set `MUIA_CycleChain` on each one. | *runtime* |
| A click on the text beside the box does nothing. | The user who clicks the text sees no change. | Keep the text right beside the box. | *runtime* |
| A label does not wrap. | Long texts make the window wide. | Keep texts to one line. | *runtime* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section "Check Box"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)):
a check box presents an option that may be turned on or off, and its
keyboard shortcut toggles the check mark. Zune follows both, with the
limit on letters above.

The KDE HIG asks for positive labels that say what the option does when
it is on ([Text and labels](https://develop.kde.org/hig/text_and_labels/)),
and lets a checkbox take effect only when the user clicks OK or Apply,
with a separate switch control for settings that apply at once
([Getting input](https://develop.kde.org/hig/getting_input/)).

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks on
the box and on its text, Space and Return on a focused checkbox, shortcut
letters with and without a focused object, Tab with an unavailable
checkbox and without `MUIA_CycleChain`, the dependent setting, the text
column on the left, long texts, and Save, Use and Cancel. The
demonstration also builds for ABIv11. What `MUIO_Checkmark` creates was
read in the Zune source at `af7c436f`. The checkbox letter with a button,
a cycle or a text field focused was checked on 2026-10-27 on ABIv11
2026.09 and mainline AROS (nightly of 2026-09-23), for the
[Text fields](text-fields.md) page.
