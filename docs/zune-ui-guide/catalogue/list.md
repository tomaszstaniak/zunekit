---
type: reference
updated: 2026-11-17
title: List
group: data
status: draft
classes: List, Listview (M)
summary: Show entries in rows and columns; the user selects one or several, and buttons beside the list act on them.
---

# List

A list shows entries one per row, in one or more columns under a title
row. The user selects an entry and acts on it with buttons beside the
list, or with a double click. Zune builds a list from two classes:
**List** holds and draws the entries, and **Listview** around it adds the
user's selection.

![A Bookmarks window: a list with Name and Address columns, Aminet selected, and Open, Add, Remove and Sort buttons on the right, Close below](images/list-window.png)

*Seven bookmarks in two columns. Aminet is selected, so Open and Remove
are available.*

## What you can choose

### One column or several

A list of names needs one column. Use more columns when each entry has
several values the user compares, such as a name and an address, and
give the columns a title row. Separate them with a line (`BAR` in the
format) when their contents could run together.

### One selected entry, or several

By default the user selects one entry. Allow several when an action
makes sense on many at once, such as Remove. The user then adds entries
with Shift+click, or drags over a range.

![The list with three entries selected; the last one clicked shows the cursor colour](images/list-multi.png)

*Three entries selected. The last one clicked is drawn in the colour of
the active entry, not in the selection colour, although it is selected.*

### Other controls

- A [cycle](cycle.md) or [radio buttons](radio-buttons.md) suit a fixed
  choice of a few options.
- For entries with levels, such as folders, Zune has separate tree
  classes (see Tree).
- For files and drawers, Zune has Dirlist and Volumelist (see File and
  drawer lists).

## When to use which

| You need | Use |
|---|---|
| Entries the user adds, removes or picks from | List |
| Several values per entry | List with columns and a title row |
| Actions on many entries at once | List with multiple selection |
| One of a fixed few | Cycle or radio buttons |
| Entries in levels | Tree |

## How to use it

### Buttons beside the list

Put the actions on the entries in a column of buttons on the right of
the list, or in a row under it. Make the buttons that need a selected
entry, such as Open and Remove, unavailable while nothing is selected.
After Add, select the new entry so the user sees where it went.

Let a double click do the most common action, such as Open, and keep a
button for it as well: not every user double-clicks.

### Title row and columns

Title the columns with nouns: Name, Address, Size. Zune makes each column
as wide as its widest entry, so a short column stays short. A click on a
title does nothing in Zune; to sort, give the user a Sort button or sort
the entries yourself.

### An empty list

An empty list shows nothing, and its columns shrink to their titles.
When the list can be empty, say what to do next near it, for example in a
line of text above, and keep Add available.

![The empty Bookmarks list: only the titles, Open and Remove unavailable](images/list-empty.png)

*With no entries the columns shrink, and Open and Remove are
unavailable.*

### Size

Give the list the room left in the window: it is the part that grows
when the user makes the window larger. Lists have a vertical scroll bar
only. Long entries are cut at the right edge, so keep important text at
the start of an entry.

### Keyboard

| Key | Effect |
|---|---|
| Up, Down | Previous or next entry. |
| Shift+Up, Shift+Down | One page up or down. |
| Ctrl+Up, Ctrl+Down | First or last entry. |
| Return | Same as a double click on the active entry. |
| Space | With multiple selection, selects or releases the active entry and moves down. |
| A letter | Nothing; there is no search by typing. |

A click on an entry gives the list the focus. Neither `ListviewObject`
nor `ListObject` puts the list in the Tab order: set `MUIA_CycleChain` on
the Listview.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Draws the entries, the title row and the scroll bar, and keeps the selection. | Provides the entries, and a hook that gives the text of each column. |
| Reports the active entry, a double click and Return. | Acts on them, and enables the buttons that need a selection. |
| Sorts the entries with a compare hook (`MUIM_List_Sort`). | Decides when to sort. |

## Examples

[Download `list.c`](../demos/list.c), the Bookmarks window on this page.
Open only reports the entry. `MULTI` allows several selected entries,
`EMPTY` starts with none, and `MANY` starts with 500.

## For developers

### Classes

```c
lv = ListviewObject,
    MUIA_CycleChain, 1,
    MUIA_Listview_MultiSelect, MUIV_Listview_MultiSelect_None,
    MUIA_Listview_List, lst = ListObject,
        InputListFrame,
        MUIA_List_Format, (IPTR)"BAR,",
        MUIA_List_Title, TRUE,
        MUIA_List_ConstructHook, (IPTR)&construct_hook,
        MUIA_List_DestructHook, (IPTR)&destruct_hook,
        MUIA_List_DisplayHook, (IPTR)&display_hook,
        End,
    End;
```

Put the List attributes on the List and the selection attributes
(`MUIA_Listview_*`) on the Listview. Header: `libraries/mui.h`.

| Attribute or method | Use |
|---|---|
| `MUIA_List_Format` | Columns, separated by commas: `"BAR,"` gives two columns with a line between them. `P=\33c` centres a column. |
| `MUIA_List_Title` | TRUE: the display hook gives the titles when it is called with no entry. |
| `MUIA_List_ConstructHook`, `_DestructHook` | Copy an entry into the list's memory and free it. `MUIV_List_ConstructHook_String` with `MUIV_List_DestructHook_String` copies plain strings. |
| `MUIA_List_DisplayHook` | Fills one string per column for an entry. |
| `MUIA_List_Active` | The active entry, or `MUIV_List_Active_Off`. |
| `MUIA_Listview_MultiSelect` | `MUIV_Listview_MultiSelect_Default` allows several selected entries. |
| `MUIA_Listview_DoubleClick` | Set on a double click and on Return. Notify on it. |
| `MUIM_List_Select` with `MUIV_List_Select_Ask` | Whether one entry is selected. |
| `MUIM_List_InsertSingle`, `MUIM_List_Remove`, `MUIM_List_Sort` | Add, remove, sort. |
| `MUIA_List_Quiet` | TRUE while adding many entries, so the list is drawn once at the end. |

### Minimal example

```c
/* A one-column list of strings that the list copies */
Object *lv, *lst;
static const char *names[] = { "Aminet", "AROS Archives", NULL };

lv = ListviewObject,
    MUIA_CycleChain, 1,
    MUIA_Listview_List, lst = ListObject,
        InputListFrame,
        MUIA_List_ConstructHook, MUIV_List_ConstructHook_String,
        MUIA_List_DestructHook, MUIV_List_DestructHook_String,
        End,
    End;

/* Fill it, drawing once */
set(lst, MUIA_List_Quiet, TRUE);
DoMethod(lst, MUIM_List_Insert, (IPTR)names, -1, MUIV_List_Insert_Bottom);
set(lst, MUIA_List_Quiet, FALSE);

/* React to a double click or Return */
DoMethod(lv, MUIM_Notify, MUIA_Listview_DoubleClick, TRUE,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_OPEN);

/* The active entry */
STRPTR name = NULL;
DoMethod(lst, MUIM_List_GetEntry, MUIV_List_GetEntry_Active, (IPTR)&name);

/* Is entry i selected? */
LONG state = MUIV_List_Select_Off;
DoMethod(lst, MUIM_List_Select, i, MUIV_List_Select_Ask, (IPTR)&state);
```

`MUIM_List_NextSelected` returns the active entry when no entry is
selected, as the MUI 3.8 autodoc describes. A loop that removes entries
and starts `NextSelected` again therefore goes on to remove the active
entry, and then the next one, after the selected ones are gone. To
remove the selected entries, ask each entry with `MUIM_List_Select` and
`MUIV_List_Select_Ask`, from the last to the first.

The demonstration shows hooks for an entry with two columns, a compare
hook for Sort, and removing several selected entries.

### Demonstration

```text
list [MULTI] [EMPTY] [MANY] [LOG <file>]
  MULTI  several entries can be selected
  EMPTY  start with no entries
  MANY   start with 500 entries
  LOG    write a line for every selection, action and change of focus
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o list list.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's List and Listview have MUI 3.8's attributes, with these
differences for a developer:

- MUI 3.8 sizes columns with `WEIGHT`, `MINWIDTH`, `MAXWIDTH` and `COL`
  in the format; Zune reads them but does not use them.
- MUI 5 adds sorting by a click on a column title
  (`MUIA_List_TitleClick`, `MUIA_List_SortColumn`), striped rows,
  editable entries, a horizontal scroll bar, columns that the user can
  hide or reorder, and puts the selection attributes on List itself.
  Zune has none of these.
- In Zune, List has its own scroll bar, so a List also scrolls without a
  Listview.

Sources: the headers and the List and Listview autodocs of the MUI 3.8
developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| The last entry added with Shift+click is drawn as the active entry, not as selected. | The user may think it is not selected. | None in the program. | *runtime* |
| A click on a column title does nothing. | Users who expect sorting by title get nothing. | Offer a Sort button or a sort order setting. | *runtime* |
| Typing a letter does not jump to an entry. | Long lists are slow to search from the keyboard. | Add a search field above long lists. | *runtime* |
| No horizontal scroll bar. | Long entries are cut. | Keep the important text at the start. | *source* |
| `WEIGHT`, `MINWIDTH`, `MAXWIDTH` and `COL` in the format have no effect. | Column widths follow the content. | None in the program. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section "Scrolling List"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)):
use a scrolling list for a list of objects that changes, such as files,
and let a list with multiple selection follow the guide's selection rules
for text. The same chapter suggests a list instead of a cycle for more
than about a dozen options.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-13, muimaster.library 19.81), on
2026-11-17, with the demonstration and default Zune settings: clicks,
double click, Shift+click with multiple selection, a click on a title,
Up, Down, Ctrl+Down, Return and a letter, Sort, Add, Remove, an empty
list and 500 entries. The demonstration also builds for ABIv11. The
format options, the scroll bars and the MUI 5 differences were read in
the Zune source at `af7c436f` and the MUI documentation.
