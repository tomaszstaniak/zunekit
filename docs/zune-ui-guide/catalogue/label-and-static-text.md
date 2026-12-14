---
type: reference
updated: 2026-12-10
title: Label and static text
group: text
status: draft
classes: Text (M)
summary: Name controls with labels in a column, and show values the user reads but does not edit.
---

# Label and static text

A label names the control beside it. Static text shows something the
user reads but does not change: a value, a heading or a status line.
Zune draws both with the **Text** class; the `Label` macros make a Text
object shaped for a label column.

![An Information window: Sunset.png in bold, labels Name to Comment on the right of a column, values in light text frames and two text fields](images/labels-window.png)

*Labels on the right of a column. Type, Size, Changed and Location are
read-only values; Name and Comment are text fields.*

## What you can choose

### Label

One to three words before a control, in a column on its left. Labels
are right-aligned by default, so each sits next to its control.

![The same window with the labels aligned to the left](images/labels-left.png)

*Left-aligned labels. The gap between a short label and its control is
wider.*

### Value in a text frame

A read-only value in a recessed frame with a light background. It sits
in the same column as the text fields and reads as part of the form.

### Plain text

A value without a frame. It draws less attention, and suits a few values that the
user only glances at.

![The same window with Type, Size, Changed and Location as plain text](images/labels-noframe.png)

*The read-only values without frames. The text fields stand out more.*

### Heading and status line

A line of bold text above a group names its subject; a line at the
bottom tells the user what is happening or what to do next.

## When to use which

| You need | Use |
|---|---|
| The name of a control | Label |
| A value in a form, beside editable fields | Value in a text frame |
| A few values that the user only reads | Plain text |
| A value the user may want to copy | A read-only [text field](text-fields.md) |
| Several lines or paragraphs | [Multi-line text](multi-line-text.md) |

## How to use it

### Labels

- Name the control with a noun of one to three words: Name, Paper size.
- Capitalise only the first word and proper names.
- Put the labels of a window in one column, and the controls in the
  next.
- A label with a framed control beside it should have the control's
  height, so the text lines up: `Label1` beside buttons, cycles,
  checkboxes and text frames, `Label2` beside text fields. With
  Zune's default settings the difference is small; with other frame
  settings it keeps the rows even.

### Shortcut letters

A `_` in a label underlines the next letter, but the label itself does
nothing when the user types it. The control beside it reacts only if it
has the same letter (`MUIA_ControlChar`); `MUI_MakeObject` sets it from
the label you give the control. Text fields do not react to their
letter in Zune, so leave the `_` out of their labels. See
[Text fields](text-fields.md).

### Long text

Text does not wrap: each line is as long as you write it, and `\n`
starts a new one. A line wider than the room it gets is cut at the
right.

A long value given at the start makes the window wide:

![The window opened as wide as a long location, Work:Pictures/Holidays/2026/Coast/Evening walks/Selected for printing](images/labels-long.png)

*A long location makes the whole window wide.*

Let such values be cut instead, with `MUIA_Text_SetMin` set to FALSE:
the user can then make the window narrower. Where the whole value
matters, such as a path, use a read-only text field.

### Shortened text

In mainline AROS a text that does not fit can end in "..." instead of
being cut in the middle of a letter. The program chooses which part to
drop:

- the end, for a sentence or a name: "Changed. Press Save to rename the file and st...";
- the middle, for a path, whose start and end both matter:
  "Work:Pictures/Holi...cted for printing";
- the start, for a text whose end matters most, such as a file name
  with its drawer.

![The Information window, narrow: the location reads "Work:Pictures/Holi...cted for printing" and the status line ends in "..."](images/labels-elide.png)

*The location is shortened in the middle and the status line at the
end. Both show the whole text again when the window is wide enough.*

The three dots tell the user that there is more. Give them a way to see
all of it: a wider window, a bubble help text, or a read-only text
field.

### Changing text

Setting new text does not make the window larger. A longer text is cut:

![The status line "Changed. Press Save to rename the" cut at the right edge](images/labels-status.png)

*The new status text is longer than the room the line got when the
window opened.*

Keep status lines short, or reserve their width at the start.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the text, aligned and styled with the codes in it. | Writes the labels and values, and keeps them short. |
| Keeps label rows level with framed controls (`Label1`, `Label2`). | Chooses the label macro for the control beside it. |
| Cuts text that does not fit, or shortens it with "..." where the program asks for that. | Lets long values be cut or shortened, or shows them in a read-only text field. |

## Examples

[Download `labels.c`](../demos/labels.c), the Information window on this
page. Save only reports the fields. `LEFT` aligns the labels to the
left, `NOFRAME` shows the values without frames, `PLAIN` uses `Label`
for every row, `LONG` gives a long location, and `ELIDE` shortens text
that does not fit with "...".

## For developers

### Classes

```c
Child, ColGroup(2),
    Child, Label2("Name"),
    Child, s_name = StringObject, StringFrame, End,
    Child, Label1("Size"),
    Child, TextObject, TextFrame,
        MUIA_Background, MUII_TextBack,
        MUIA_Text_Contents, (IPTR)"1 254 016 bytes",
        MUIA_Text_SetMin, FALSE,
    End,
End,
```

Header: `libraries/mui.h`.

| Macro or attribute | Use |
|---|---|
| `Label(s)`, `Label1(s)`, `Label2(s)` | Right-aligned label: nothing framed beside it, a button or text frame beside it, a text field beside it. |
| `LLabel…`, `CLabel…` | The same, aligned left or centred. |
| `MUIA_Text_Contents` | The text. Zune keeps its own copy. |
| `MUIA_Text_PreParse` | Codes put before the text, such as `"\33c"` to centre it. |
| `MUIA_Text_SetMin` | FALSE lets the text be cut, so the window can be narrower. |
| `MUIA_Text_Shorten` | What to do with text that does not fit: `MUIV_Text_Shorten_Cutoff`, `_Hide`, `_ElideLeft`, `_ElideCenter`, `_ElideRight`. Needs `MUIA_Text_SetMin` FALSE. Mainline AROS since 2026-12-03. |
| `MUIA_Text_Shortened` | Read only: TRUE while the text is shown shortened. |
| `TextFrame`, `MUII_TextBack` | The frame and background of a read-only value. |

Codes inside the text:

| Code | Effect |
|---|---|
| `\33l`, `\33c`, `\33r` | Align the line left, centred or right. |
| `\33b`, `\33i`, `\33u`, `\33n` | Bold, italic, underlined; `\33n` back to normal. |
| `\33` followed by a digit | Draw in one of the screen's pens. |
| `\33I[...]` | An image, by its specification. |
| `\33-` | Show the rest of the line as it is, without codes. |

### Minimal example

```c
/* A heading */
Child, TextObject, MUIA_Text_Contents, (IPTR)"\33bSunset.png", End,

/* A status line that may be cut */
Child, status = TextObject,
    MUIA_Text_Contents, (IPTR)"No changes.",
    MUIA_Text_SetMin, FALSE,
End,

set(status, MUIA_Text_Contents, (IPTR)"Changed.");

/* A path that loses its middle when the window is narrow */
Child, TextObject, TextFrame,
    MUIA_Background, MUII_TextBack,
    MUIA_Text_Contents, (IPTR)path,
    MUIA_Text_SetMin, FALSE,
    MUIA_Text_Shorten, MUIV_Text_Shorten_ElideCenter,
End,
```

A Zune without `MUIA_Text_Shorten` ignores it and cuts the text.

### Demonstration

```text
labels [LEFT] [PLAIN] [NOFRAME] [LONG] [ELIDE] [LOG <file>]
  LEFT     labels aligned to the left
  PLAIN    Label instead of Label2 for every row
  NOFRAME  read-only values without a text frame
  LONG     a long location
  ELIDE    text that does not fit ends in "..."
  LOG      write a line for every change and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o labels labels.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's Text has MUI 3.8's attributes and codes, and the same `Label`
macros, with these differences for a developer:

- Zune adds the codes `\33P[n]` (any pen by number) and `\33O[...]`,
  `\33A[...]` (images by pointer).
- MUI 5 shortens text that does not fit with an ellipsis
  (`MUIA_Text_Shorten`). Mainline Zune has the same attribute with the
  same values since 2026-12-03; ABIv11 systems cut the text.
- MUI 5 lets the user select text in a Text object, and adds codes for
  a background colour and inverse text. Zune has none of these.

Sources: the headers and the Text autodoc of the MUI 3.8 developer
archive, and the MUI 5.0 change log, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| New text does not make the window larger. | A longer status text is cut. | Short texts, or reserve the width. | *runtime* |
| Text does not wrap. | A long sentence is cut at the right. | `\n` between lines, or [multi-line text](multi-line-text.md). | *runtime* |
| A `_` in a label does nothing by itself. | The underlined letter works only if the control has it too. | Give the control the same `MUIA_ControlChar`, or use `MUI_MakeObject`. | *source* |
| The user cannot select or copy static text. | Values such as paths cannot be copied. | Show them in a read-only text field. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets.html)):
label gadgets whose purpose is not obvious, with one to three words,
capitalised as in a sentence, and underline the letter that activates
the gadget. Its "Display box" in "Application gadgets by type" is a
recessed read-only value, as the text frame is here.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-15, muimaster.library 19.81), on
2026-11-21, with the demonstration and default Zune settings: labels on
the right and on the left, `Label` and `Label2` rows, values with and
without text frames, a long value, and a status line that changes. The
demonstration also builds for ABIv11. The codes, the copy of the text
and the shortcut letters were read in the Zune source at `af7c436f`.

Shortened text: mainline AROS x86_64 (nightly of 2026-12-08,
muimaster.library 19.83), on 2026-12-10, with the demonstration's
`LONG ELIDE` options: the location shortened in the middle and the
status line at the end, in a window made narrower.
