---
type: reference
updated: 2026-11-21
title: Multi-line text
group: text
status: draft
classes: Floattext (M); NFloattext (Z)
summary: Show paragraphs that wrap to the width of the window and scroll, such as help or release notes.
---

# Multi-line text

Multi-line text shows paragraphs that wrap to the width of the window,
in a scrolling area: release notes, a licence, a short help text. The
user reads it and does not edit it. Zune's class is **Floattext**, shown
inside a **Listview** for the scroll bar.

![A "What's new in Viewer" window with a Version 1.2 heading, three paragraphs, a Fixed heading and two more paragraphs, and a Close button](images/floattext-window.png)

*Release notes in a Floattext. Headings are bold; an empty line
separates the paragraphs. The ends of some lines are cut: see
[Known limitations](#known-limitations).*

## What you can choose

### Floattext

Paragraphs that wrap again when the user changes the width of the
window. Lines can be bold, italic or aligned with the same codes as
[static text](label-and-static-text.md).

### Other ways to show text

- [Static text](label-and-static-text.md) for a line or a few short
  lines that you break yourself.
- The separate class **NFloattext** for text the user should be able to
  select and copy.
- A text editor (TextEditor class) with editing turned off, for long
  documents with styles.

## When to use which

| You need | Use |
|---|---|
| A line or two | Static text |
| Paragraphs the user reads | Floattext |
| Paragraphs the user may copy from | NFloattext |
| A long styled document | Text editor, read-only |

## How to use it

### Writing the text

- End each paragraph with `\n`, and put an empty line between
  paragraphs.
- Start a section with a bold heading on its own line (`\33b...\33n`).
- A style code holds until the end of its paragraph.
- Keep paragraphs short: the user reads them in a small window.

### Size

Text has no natural size: without one, the window opens narrow. Give
the window a default size, and let the text take the room the window
gains.

### Reading only

Show the text in a Listview with `MUIA_Listview_Input` set to FALSE.
With input on, a click selects a whole line as if it were a list entry,
which means nothing to the reader.

The user cannot select or copy text in a Floattext.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Wraps the paragraphs to the width, and again when the width changes. | Writes the paragraphs, headings and empty lines. |
| Draws the scroll bar of the Listview around it. | Gives the window a default size. |
| Fills lines to both edges with `MUIA_Floattext_Justify`. | Decides whether justified lines read better than ragged ones. |

## Examples

[Download `floattext.c`](../demos/floattext.c), the window on this page.
`JUSTIFY` fills the lines to both edges, `INPUT` lets the user select
lines, and `NOLISTVIEW` shows the Floattext without a Listview.

## For developers

### Classes

```c
Child, ListviewObject,
    MUIA_Listview_Input, FALSE,
    MUIA_Listview_List, (IPTR)(FloattextObject,
        ReadListFrame,
        MUIA_Background, MUII_ReadListBack,
        MUIA_Floattext_Text, (IPTR)notes,
    End),
End,
```

Floattext is a subclass of List. Header: `libraries/mui.h`.

| Attribute | Use |
|---|---|
| `MUIA_Floattext_Text` | The text. Zune keeps its own copy. |
| `MUIA_Floattext_Justify` | TRUE fills lines to both edges with extra spaces. |
| `MUIA_Floattext_TabSize` | Spaces for a tab, default 8. |
| `MUIA_Floattext_SkipChars` | Characters left out of the text, such as `"\r"`. |
| `MUIA_Listview_Input` | FALSE: the user scrolls but selects nothing. |

### Minimal example

```c
static const char notes[] =
    "\33bVersion 1.2\33n\n"
    "\n"
    "Pictures open faster.\n"
    "\n"
    "The slide show can now run in a window.\n";

win = WindowObject,
    MUIA_Window_Width, MUIV_Window_Width_Visible(45),
    MUIA_Window_Height, MUIV_Window_Height_Visible(50),
    WindowContents, (IPTR)(VGroup,
        Child, (IPTR)(ListviewObject,
            MUIA_Listview_Input, FALSE,
            MUIA_Listview_List, (IPTR)(FloattextObject,
                ReadListFrame,
                MUIA_Floattext_Text, (IPTR)notes,
            End),
        End),
    End),
End;
```

`MUIM_Floattext_Append` adds text at the end, for a log that grows.

### Demonstration

```text
floattext [JUSTIFY] [INPUT] [NOLISTVIEW] [LOG <file>]
  JUSTIFY     lines filled to both edges
  INPUT       the lines can be selected like list entries
  NOLISTVIEW  the Floattext on its own, without a Listview
  LOG         write a line for every action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o floattext floattext.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's Floattext has MUI 3.8's attributes and adds
`MUIM_Floattext_Append`. For a developer:

- MUI 5 keeps styles across a line break and adds
  `MUIA_Floattext_KeepStyles`; in Zune a style ends with its paragraph.
- Codes that take a value in brackets, such as `\33P[2]` and
  `\33I[...]`, are not handled inside a Floattext in Zune.
- NFloattext, a subclass of NList, ships with AROS as a separate class
  in `SYS:Classes/Zune/` and lets the user select and copy text. It also
  ships with MUI 5.

Sources: the headers, the Floattext autodoc of the MUI 3.8 developer
archive, the MUI 5.0 change log and the NFloattext documentation,
linked under [Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| Each line wraps a little wider than the area shows, so its last characters are cut at the right, with or without a Listview. | The reader loses the ends of lines. | None in the program. | *runtime* |
| With `MUIA_Listview_Input` TRUE a click selects a whole line. | Lines look like list entries. | Set it to FALSE. | *runtime* |
| The user cannot select or copy text. | Text such as an address cannot be copied. | Use NFloattext. | *source* |
| Codes with a value in brackets are not handled. | Pens and images given by number do not draw as intended. | Use only the codes without brackets. | *source* |

## Background

The 1991 Amiga style guide has no control for wrapped text. The MUI 3.8
autodoc describes Floattext as a list that splits one text into lines,
with paragraphs and justified text, and suggests `MUIA_List_Format` for
right-aligned or centred text.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-15, muimaster.library 19.81), on
2026-11-21, with the demonstration and default Zune settings: the
window with and without a default size, resizing, justified lines,
lines selectable with input on, and the Floattext without a Listview.
The demonstration also builds for ABIv11. Copying, the codes and
NFloattext were read in the Zune source at `af7c436f` and its
documentation.
