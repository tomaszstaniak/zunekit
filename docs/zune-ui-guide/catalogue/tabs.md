---
type: reference
updated: 2026-11-17
title: Tabs
group: windows
status: draft
classes: Register, Title (M)
summary: Split a window's settings into pages, one tab per page; buttons below the tabs apply to all pages.
---

# Tabs

Tabs split the contents of a window into pages. The user sees one page at
a time and changes it with a tab along the top. Zune's class is
**Register**: a page group that draws a tab for each page.

![A Viewer settings window with tabs General, Display and Files; the Display page shows Zoom, Background and Smooth scaling; Save, Use and Cancel below](images/tabs-window.png)

*Three pages of settings. Save, Use and Cancel are below the tabs, so
they apply to every page.*

## What you can choose

### Tabs

Use tabs when a window holds more settings than fit on one page, and
they fall into groups the user can name: General, Display, Files. Each
group is a page; the user can see where each setting lives.

### Other ways to divide a window

- **Framed groups** on one page, when everything fits: the user sees all
  settings at once. See [Groups and layout](groups-and-layout.md).
- **A list of pages beside the contents**, when there are many pages:
  the names are easier to read in a column than in a long row of tabs.
  Zune has no ready class for this; it is a [List](list.md) next to a page
  group.
- **A group shown or hidden by a checkbox**, for a few settings most
  users never need. See
  [Dynamic layout](groups-and-layout.md#dynamic-layout).

## When to use which

| You need | Use |
|---|---|
| Everything fits in one window | Framed groups on one page |
| A few named groups | Tabs |
| Many groups | A list of pages beside the contents |
| A few rarely used settings | A group shown by a checkbox |

## How to use it

### Titles and pages

- Name each tab with a noun that says what is on the page: Display, not
  Settings 2.
- Order the tabs by importance; the first page opens first.
- Keep pages independent: a setting on one page should not depend on one
  on another, because the user cannot see both.
- Put the buttons that apply to the whole window, such as Save, Use and
  Cancel, below the tabs, not on a page.

### Size

The window is as large as the largest page, so smaller pages have empty
space at the bottom. Balance the pages, or let a page's last group take
the extra room.

The tabs stand in one row and do not wrap: many tabs make the window
wide.

![A window with eight tabs, from General to Printing, in one row; the window is wider](images/tabs-many.png)

*Eight tabs in one row make the window wider than its pages need.*

`MUIA_Register_Columns` arranges the tabs in several rows instead. Rows
of tabs are harder to read; a list of pages beside the contents often
reads better.

### Keyboard

The register takes the focus as a whole, with Tab:

![The Viewer settings window with a focus frame around the whole register](images/tabs-focus.png)

*The focus frame around the register.*

| Key | Effect |
|---|---|
| Right, Space, Return | Next page; after the last comes the first. |
| Left | Previous page. |
| Shift+Left, Shift+Right | First or last page. |
| Tab | Leaves the register for the first control of the page. |

Titles cannot carry shortcut letters: a `_` in a title is not used. A
register is not in the Tab order unless the program sets
`MUIA_CycleChain`.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the tabs, shows one page, and changes pages on a click or a key. | Groups the settings into pages and names them. |
| Sizes the window for the largest page. | Balances the pages. |
| Reports the page (`MUIA_Group_ActivePage`). | Remembers the last page where that helps the user. |

## Examples

[Download `tabs.c`](../demos/tabs.c), the Viewer settings window on this
page. Save and Use only report. `MANY` shows eight tabs.

## For developers

### Classes

```c
static const char *titles[] = { "General", "Display", "Files", NULL };

reg = RegisterGroup(titles),
    MUIA_CycleChain, 1,
    Child, general_page,
    Child, display_page,
    Child, files_page,
    End;
```

`RegisterGroup(t)` is a Register object with `MUIA_Register_Titles`. Give
exactly one title per page; Zune does not check the counts. Header:
`libraries/mui.h`.

| Attribute | Use |
|---|---|
| `MUIA_Register_Titles` | NULL-terminated array of tab titles. |
| `MUIA_Group_ActivePage` | Index of the page shown. Also `MUIV_Group_ActivePage_Next` and `_Prev`. |
| `MUIA_Register_Columns` | Zune only: the number of tabs per row. |
| `MUIA_CycleChain` | Puts the register in the Tab order. |

### Minimal example

```c
Object *reg;

reg = RegisterGroup(titles),
    MUIA_CycleChain, 1,
    Child, VGroup,
        Child, keep_last,
        Child, VSpace(0),
        End,
    Child, VGroup,
        Child, zoom_row,
        Child, VSpace(0),
        End,
    Child, VGroup,
        Child, sort_row,
        Child, VSpace(0),
        End,
    End;

/* Open on the page the user saw last */
set(reg, MUIA_Group_ActivePage, last_page);

/* Follow page changes */
DoMethod(reg, MUIM_Notify, MUIA_Group_ActivePage, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_PAGE);
```

### Demonstration

```text
tabs [MANY] [LOG <file>]
  MANY   eight tabs
  LOG    write a line for every change of page, change of focus and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o tabs tabs.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's Register has MUI 3.8's attributes, with these differences for a
developer:

- In MUI the user's preferences can show a register as a cycle instead
  of tabs. Zune always draws tabs.
- `MUIA_Register_Frame` has no effect in Zune; MUI 5 marks it obsolete.
- MUI 5's Title class offers tabs that are any object, tabs the user can
  close, add or reorder, and scroll buttons when the tabs do not fit.
  Zune's Title has none of these.
- `MUIA_Register_Columns` is a Zune addition.

Sources: the headers and the Register and Title autodocs of the MUI 3.8
developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| Titles take no shortcut letters. | The user reaches a page by the keyboard only through the register's focus. | Keep the register in the Tab order. | *source* |
| The tabs do not wrap and do not scroll. | Many tabs make the window wide. | Keep to a few tabs, or use a list of pages. | *runtime* |
| A page index outside the pages is not checked. | Zune can read past the list of titles. | Set only indices of existing pages. | *source* |

## Background

The 1991 Amiga style guide has no tabs. MUI added the Register class;
its 3.8 autodoc leaves it to the user whether the titles appear as tabs
or as a cycle gadget, and asks for exactly as many titles as pages.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks on
tabs, Tab to the register, Right, Left, Space, Return, Shift+Left and
Shift+Right, Tab into a page, and eight tabs. The demonstration also
builds for ABIv11. Titles without shortcut letters, the unused frame
attribute and the page index were read in the Zune source at `af7c436f`.
