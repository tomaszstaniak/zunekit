---
type: reference
updated: 2026-11-17
title: Radio buttons
group: actions
status: draft
classes: Radio (M)
summary: Choose one of a few options that stay visible; in Zune they are operated with the mouse.
---

# Radio buttons

Radio buttons show every option of a short list, each with a round
button. Exactly one is chosen; choosing another releases the first.
Zune's class is **Radio**: one object holds the whole set.

![A Print window with radio buttons for Pages (All, Current page, Range, with a range field beside Range) and Orientation (Portrait, Landscape side by side)](images/choices-print.png)

*Pages and Orientation are radio buttons. The range field is available
only while Range is chosen.*

## What you can choose

### Radio buttons

Use radio buttons for two to a few options when the user should see them
all before choosing, or when the options need a word of explanation each.
They take more room than a [cycle](cycle.md): one line per option, or one
row for short options.

### Other controls for one of several options

- A [cycle](cycle.md) shows only the chosen option, in one line.
- A [List](list.md) suits many options, or a set that changes.
- A [checkbox](checkbox.md) suits a choice between on and off. Two radio
  buttons labelled "On" and "Off" say the same with more room.

## When to use which

| You need | Use |
|---|---|
| One of a few, all visible | Radio buttons |
| One of a few, from the keyboard as well | Cycle (Zune's radio buttons have no keyboard control) |
| One of a fixed set, in little room | Cycle |
| One of many, or a set that changes | List |
| On or off | Checkbox |

## How to use it

### Group and title

Put the radio buttons in a framed group whose title names the choice:
"Pages", "Orientation". The title replaces a label in the label column.
List the options under each other; two or three short options can stand
in one row (`MUIA_Group_Horiz`), as Portrait and Landscape above.

### Options

- Name each option with a noun or a short phrase.
- Order them in a way the user expects: from the whole to a part (All,
  Current page, Range), or by size.
- Start with the option most users want.

### A field that belongs to one option

When one option needs a value, such as the page range, place its field
beside that option and make it unavailable while another option is
chosen. The user then sees which option the field belongs to.

### Mouse and keyboard

A click on the round button or on the text of an option chooses it.

Zune's radio buttons have no keyboard control. Tab moves the focus to
the set as a whole, but no key then changes the choice: the arrow keys,
Space and Return do nothing. A shortcut letter for the set
(`MUIA_ControlChar`) does nothing either, and a `_` in an option's text
is shown as a character, not as an underline.
Where the choice must be possible from the keyboard, use a
[cycle](cycle.md).

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the buttons and texts, and keeps exactly one chosen (`MUIA_Radio_Active`). | Supplies the options, frames the set and titles it. |
| Changes the choice on a click. | Reacts to the change, for example by enabling a field. |

## Examples

[Download `choices.c`](../demos/choices.c), the Print window on this page
and on [Cycle](cycle.md). Print only reports the choices. `CYCLES` shows
the same choices as cycles.

## For developers

### Class

```c
static const char *pages[] = { "All", "Current page", "Range", NULL };

Child, VGroup, GroupFrameT("Pages"),
    Child, radio = RadioObject,
        MUIA_Radio_Entries, (IPTR)pages,
        End,
    End,
```

`MUI_MakeObject(MUIO_Radio, label, entries)` creates the same object
without a frame; its label only sets a shortcut letter, which Radio does
not use. Header: `libraries/mui.h`.

| Attribute | Use |
|---|---|
| `MUIA_Radio_Active` | Index of the chosen option. |
| `MUIA_Radio_Entries` | NULL-terminated array of option texts, given at creation. It cannot be changed later. |
| `MUIA_Group_Horiz` | TRUE puts the options in a row. |

### Minimal example

```c
Object *pages_radio, *range;

Child, VGroup, GroupFrameT("Pages"),
    Child, HGroup,
        Child, pages_radio = RadioObject,
            MUIA_Radio_Entries, (IPTR)pages,
            End,
        Child, VGroup,
            Child, VSpace(0),
            Child, range = StringObject, StringFrame, End,
            End,
        End,
    End,

/* The range field follows the Range option (index 2) */
set(range, MUIA_Disabled, TRUE);
DoMethod(pages_radio, MUIM_Notify, MUIA_Radio_Active, 2,
         (IPTR)range, 3, MUIM_Set, MUIA_Disabled, FALSE);
DoMethod(pages_radio, MUIM_Notify, MUIA_Radio_Active, 0,
         (IPTR)range, 3, MUIM_Set, MUIA_Disabled, TRUE);
DoMethod(pages_radio, MUIM_Notify, MUIA_Radio_Active, 1,
         (IPTR)range, 3, MUIM_Set, MUIA_Disabled, TRUE);
```

### Demonstration

See [Cycle](cycle.md#demonstration): the same program, `choices.c`.

## Zune and MUI

Zune's Radio has MUI 3.8's attributes; MUI 5 adds none. The MUI 5
autodoc describes the object as a group with one child per option, so
group attributes such as `MUIA_Group_Horiz` arrange the options; Zune
builds it the same way. Sources: the headers and Radio autodocs of the
MUI 3.8 developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| No key changes the choice: the arrows, Space and Return do nothing, and neither does a shortcut letter. | The choice cannot be made from the keyboard. | Use a cycle where keyboard use matters. | *runtime* (keys), *source* (letter) |
| A `_` in an option text is shown as a character. | Options cannot carry shortcut letters. | Leave `_` out of the options. | *runtime* |
| The spacing between options comes from the Zune preferences; a program's own spacing is replaced. | The set cannot be packed more tightly than the user's settings. | None needed. | *source* |
| The options cannot be changed after creation. | A set that changes needs a new object. | Use a cycle or a list for options that change. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section "Radio Buttons"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)):
radio buttons are for one option from a short list; a keystroke should
move the choice one way, and with Shift the other way. Zune's radio
buttons have no such keystroke. The same chapter compares cycle gadgets,
radio buttons and scrolling lists: radio buttons "present a clear
choice", since the options are always visible.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks on
the buttons and on the texts, Tab to the set, the arrow keys, Space,
Return and a letter with the focus on it, `_` in an option text, options
in a row, and the dependent range field. The demonstration also builds
for ABIv11. The spacing and the fixed options were read in the Zune
source at `af7c436f`.
