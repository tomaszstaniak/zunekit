---
type: reference
updated: 2026-11-17
title: Cycle (choice of one)
group: actions
status: draft
classes: Cycle (M)
summary: Choose one of several options in little space; a pop-up list shows them all.
---

# Cycle (choice of one)

A cycle shows the chosen option of a fixed list, such as a printer or a
paper size, in a button the size of one line. A click on its symbol
moves to the next option; a press on the text opens a list of all of
them. Zune's class is **Cycle**.

![A Print window: Printer and Paper size are cycles; Pages and Orientation are radio buttons](images/choices-print.png)

*Printer and Paper size are cycles. Pages and Orientation below them are
[radio buttons](radio-buttons.md).*

## What you can choose

### Cycle

Use a cycle when the user picks one option from a list that does not
change while the window is open, and the window has little room: a
printer, a paper size, a sort order. The other options are hidden until
the user opens the list, so the cycle suits choices that the user makes
once and then leaves.

### Other controls for one of several options

- [Radio buttons](radio-buttons.md) show every option at once. Use them
  for two to a few options when the user should compare them before
  choosing.
- A [List](list.md) suits options that are many, change while the
  program runs, or need more than one line each.
- A [checkbox](checkbox.md) suits a choice between on and off.

## When to use which

| You need | Use |
|---|---|
| One of a fixed set, in little room | Cycle |
| One of a few, all visible for comparison | Radio buttons |
| One of many, or a set that changes | List |
| One of a few ordered levels | [Discrete slider](discrete-slider.md) |
| On or off | Checkbox |

![The same Print window with every choice as a cycle](images/choices-cycles.png)

*The same choices, all as cycles. The window is smaller, but the user
sees one option of each.*

## How to use it

### Options

- Name the options with nouns or short phrases that can stand alone:
  "A4", "Letter", "Portrait".
- Order them so the user can find one: by size, by frequency of use, or
  alphabetically.
- Start with the option most users want, and keep the user's last
  choice where the program remembers settings.
- Put a label on the left, in the window's label column, and underline
  one of its letters as the shortcut.

### The pop-up list

A press on the text of the cycle opens a list of all options below it.
The user releases the mouse button on an option to choose it, or away
from the list to keep the current one.

![The pop-up list of Paper size below the cycle, with A4, Letter, Legal and A5](images/cycle-popup.png)

*The pop-up list of Paper size.*

The list is as long as the options. Zune does not scroll it: a list
taller than the screen does not open. Keep long lists in a
[List](list.md) instead.

![A pop-up list of fifteen paper sizes, from A3 to Photo 10x15](images/cycle-popup-long.png)

*Fifteen options still fit on the screen, but the user has to read the
whole column. The 1991 style guide suggests a list for more than about a
dozen options.*

Whether the list opens, and where it appears, follow the user's Zune
preferences. By default it opens for any cycle with two or more options,
below the gadget.

### Keyboard

| Key | Effect |
|---|---|
| Return, with the focus on the cycle | Opens the pop-up list. In the list, Up and Down move, Return chooses, Esc closes it. |
| Down, Up | Next or previous option; after the last comes the first. |
| Shift+Down, Shift+Up | Last or first option. |
| Space | Nothing. |
| Its letter, with no object focused | Next option. There is no key for the previous one. |

`MUI_MakeObject(MUIO_Cycle)` puts the cycle in the Tab order.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Shows the chosen option, steps through the options, opens the pop-up list. | Supplies the options and keeps the array alive while the cycle exists. |
| Keeps the choice (`MUIA_Cycle_Active`). | Reads it, or reacts to its change. |
| | Adds the label with the shortcut letter. |

## Examples

[Download `choices.c`](../demos/choices.c), the Print window on this page
and on [Radio buttons](radio-buttons.md). Print only reports the
choices. `CYCLES` shows every choice as a cycle; `MANY` gives Paper size
fifteen options.

## For developers

### Class

```c
static const char *papers[] = { "A4", "Letter", "Legal", "A5", NULL };

Child, Label1("Paper si_ze"),
Child, paper = MUI_MakeObject(MUIO_Cycle, (IPTR)"Paper si_ze", (IPTR)papers),
```

`MUIO_Cycle` gives a Cycle with a button frame, the button font, the
shortcut letter from the label and a place in the Tab order. The label
argument is not shown. Header: `libraries/mui.h`.

| Attribute | Use |
|---|---|
| `MUIA_Cycle_Active` | Index of the chosen option. Also `MUIV_Cycle_Active_Next` and `_Prev`. |
| `MUIA_Cycle_Entries` | NULL-terminated array of option texts. Zune reads it again when the list opens, so keep it in memory. Setting a new array selects the first option without a notification. |

### Minimal example

```c
Object *paper;

/* In the window's label column */
Child, Label1("Paper si_ze"),
Child, paper = MUI_MakeObject(MUIO_Cycle, (IPTR)"Paper si_ze", (IPTR)papers),

/* After the window is built: start with Letter, react to a change */
set(paper, MUIA_Cycle_Active, 1);
DoMethod(paper, MUIM_Notify, MUIA_Cycle_Active, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_PAPER);

/* Read the choice */
IPTR choice = 0;
get(paper, MUIA_Cycle_Active, &choice);
```

### Demonstration

```text
choices [CYCLES] [MANY] [LOG <file>]
  CYCLES  every choice as a cycle
  MANY    fifteen paper sizes
  LOG     write a line for every change, change of focus and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o choices choices.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's Cycle has MUI 3.8's attributes. In MUI 3.8 `MUIA_Cycle_Entries`
can only be given at creation; Zune, like MUI 5, also accepts a new
array later. The MUI 5 header has no other Cycle attribute that Zune
lacks. Sources: the `libraries/mui.h` headers and the Cycle autodocs of
the MUI 3.8 developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| The shortcut letter only moves forward; Shift with the letter does not move back. | To go back one option, the user steps through all the others. | Keep cycles short; Up moves back while the cycle has the focus, and the pop-up list shows every option. | *runtime* (forward), *source* (Shift) |
| A pop-up list taller than the screen does not open. | With many options, the user can only step through them. | Use a List for long sets. | *source* |
| The shortcut letters of buttons and checkboxes did nothing while another object had the focus; the cycle's letter goes through the same code. | The letter may not work after the user has pressed Tab. | Tab reaches the cycle. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section "Cycle gadget"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)),
lets a cycle set an attribute, never trigger an action or stand for an
on/off choice, and asks for its shortcut letter to step forward and, with
Shift, backward. It suggests a scrolling list for more than about a dozen
options. Zune's cycle steps forward only with its letter, and adds the
pop-up list.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks on
the symbol and on the text, the pop-up list with four and fifteen
options, Up, Down, Shift+Down, Return and Space with the focus on the
cycle, and the shortcut letter with no focus. The demonstration also
builds for ABIv11. The pop-up settings, the screen limit and the Up
behaviour in the list were read in the Zune source at `af7c436f`.
