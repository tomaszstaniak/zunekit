---
type: reference
updated: 2026-11-21
title: Menus
group: windows
status: draft
classes: Menustrip, Menu, Menuitem (M)
summary: Put every command of a program in the menu strip, with shortcuts for the frequent ones; a context menu repeats the commands for one object.
---

# Menus

The menu strip holds the program's commands. The user holds the right
mouse button, and the menus of the active window appear in the screen's
title bar. Zune builds the strip from **Menustrip**, **Menu** and
**Menuitem** objects; Intuition draws it.

![The Project menu of Notes open from the screen title bar: New, Open..., Save, About... and Quit, with Right Amiga shortcuts](images/menus-project.png)

*The Project menu. Bars divide the items into groups; shortcuts stand on
the right.*

## What you can choose

### Menu strip

Every program with commands should have one. It lists the commands in a
fixed place, shows their shortcuts, and leaves room in the window for
the work.

### Context menu

A menu for one object, opened with the right mouse button over it.
Zune draws it as a pop-up menu beside the pointer.

![A context menu over the list of notes: an item "Note »" with Open and Delete beside it](images/menus-context.png)

*The context menu of the list. The menu's title, Note, is the first
level; its items open beside it.*

### Buttons

Commands that the user needs all the time, such as New and Delete, can
also be buttons in the window. Keep them in the menu as well, so the
menu stays the complete list.

## When to use which

| You need | Use |
|---|---|
| Every command of the program in one place | Menu strip |
| Commands for the object under the pointer | Context menu, repeating menu strip commands |
| The most frequent commands, one click away | Buttons, also in the menu |
| Settings that are switched on or off | Menu items with a check mark |

## How to use it

### Order of the menus

Follow the order the user knows from other Amiga programs: **Project**
first, then **Edit**, then the program's own menus, and **Settings**
last. Put New, Open..., Save, Save as..., Print, About... and Quit in
Project, with Quit at the bottom; Cut, Copy, Paste and Undo in Edit.

### Items

- Name items with a verb or a noun of one to three words.
- End the name with "..." when the item opens a window or asks a
  question before it acts: Open..., About..., Settings....
- Divide items into groups with bars, and keep items that destroy work
  away from frequent ones.
- Make items unavailable when they cannot be used, rather than hiding
  them: Paste with nothing to paste.

![The Edit menu with Cut and Copy, and Paste unavailable](images/menus-edit.png)

*Paste is unavailable: there is nothing to paste.*

### Check marks

An item that switches something on and off shows a check mark while it
is on. Items that exclude each other, such as text sizes, form a group:
choosing one removes the mark from the others.

![The View menu: Word wrap checked, a bar, then Small text, Medium text (checked) and Large text](images/menus-view.png)

*Word wrap switches on and off. Small, Medium and Large text exclude
each other.*

### Shortcuts

Give the frequent commands a shortcut with the Right Amiga key and a
letter. Use the letters the user knows: N new, O open, S save, Q quit,
X cut, C copy, V paste, Z undo. The shortcut works while the window is
active.

### Context menus

- Repeat commands from the menu strip; do not put commands only there.
- A right click does not select the entry under the pointer: the
  commands act on the entry that was active before. Name the items so
  the user knows what they act on, or select the entry first with the
  left button.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Builds the menus, shows the shortcuts, and keeps check marks and exclusion groups. | Chooses the items, their order and their shortcuts. |
| Reports the chosen item. | Carries out the command, and enables or disables items as the state changes. |
| Opens a context menu on a right click over an object that has one. | Supplies the context menu and acts on the right entry. |

## Examples

[Download `window.c`](../demos/window.c), the Notes window with its menu
strip and context menu. The commands only report what was chosen, except
New, Delete, Save and Settings....

## For developers

### Classes

A menu strip is easiest to write as a `NewMenu` array, as for GadTools:

```c
static struct NewMenu menu[] = {
    { NM_TITLE, "Project",   NULL, 0, 0, NULL },
    { NM_ITEM,  "New",       "N",  0, 0, (APTR)ID_NEW },
    { NM_ITEM,  "Open...",   "O",  0, 0, (APTR)ID_OPEN },
    { NM_ITEM,  NM_BARLABEL, NULL, 0, 0, NULL },
    { NM_ITEM,  "Quit",      "Q",  0, 0, (APTR)ID_QUIT },
    { NM_TITLE, "View",      NULL, 0, 0, NULL },
    { NM_ITEM,  "Word wrap", NULL, CHECKIT | MENUTOGGLE | CHECKED, 0, (APTR)ID_WRAP },
    { NM_END,   NULL,        NULL, 0, 0, NULL }
};

strip = MUI_MakeObject(MUIO_MenustripNM, (IPTR)menu, 0);
win = WindowObject,
    MUIA_Window_Menustrip, (IPTR)strip,
    ...
```

The `UserData` of the item comes back from
`MUIM_Application_NewInput` as the return ID, so the input loop handles
menu items like buttons. Headers: `libraries/mui.h`,
`libraries/gadtools.h`.

| Attribute or method | Use |
|---|---|
| `MUIA_Window_Menustrip` | The strip of one window. |
| `MUIA_Application_Menustrip` | A strip for every window without its own. |
| `MUIM_FindUData` | Finds the item with a given `UserData`, to read or change it. |
| `MUIA_Menuitem_Checked` | Whether a check-mark item is on. |
| `MUIA_Menuitem_Enabled` | FALSE makes the item unavailable. |
| `MUIA_Menuitem_Exclude` | Bit mask of the items in the same menu that this item excludes. |
| `MUIA_Menuitem_Trigger` | Set when the item is chosen. Notify on it for items of a context menu. |
| `MUIA_ContextMenu` | A Menustrip object, on any control. |

### Minimal example

```c
/* Is Word wrap on? */
Object *item = (Object *)DoMethod(strip, MUIM_FindUData, ID_WRAP);
IPTR on = FALSE;
get(item, MUIA_Menuitem_Checked, &on);

/* Paste is available only with something to paste */
item = (Object *)DoMethod(strip, MUIM_FindUData, ID_PASTE);
set(item, MUIA_Menuitem_Enabled, can_paste);

/* A context menu on a list */
lv = ListviewObject,
    MUIA_ContextMenu, (IPTR)(MenustripObject,
        Child, (IPTR)(MenuObjectT((IPTR)"Note"),
            Child, (IPTR)(ctx_delete = MenuitemObject,
                MUIA_Menuitem_Title, (IPTR)"Delete",
            End),
        End),
    End),
    ...
DoMethod(ctx_delete, MUIM_Notify, MUIA_Menuitem_Trigger, MUIV_EveryTime,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_DELETE);
```

In `NM_ITEM` exclusion masks, bit 0 is the first item of the menu, and
bars count as items.

### Demonstration

See [Window](window.md#demonstration): the same program, `window.c`.

## Zune and MUI

Zune's Menustrip, Menu and Menuitem have MUI 3.8's attributes, with
these differences for a developer:

- Zune builds one level of submenus; deeper items are left out.
- Changing an item's title or availability does not send a
  notification in Zune.
- MUI 5 adds images in menu items, case-sensitive shortcuts and its own
  pop-up menu class. Zune has none of these.

Sources: the headers and the Menustrip, Menu and Menuitem autodocs of
the MUI 3.8 developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A right click does not select the entry under the pointer. | A context menu command acts on the entry that was active before. | Name what the command acts on; let the list keep its selection visible. | *runtime* |
| In a context menu the menu's title is a level of its own. | The user needs one more move to reach the items. | Keep context menus short, with a clear title. | *runtime* |
| Submenus deeper than one level are left out. | Items in them never appear. | Use one level of submenus at most. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapters
"Menus" and "Standard menus"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/menus.html)):
Project and Edit menus first, with fixed items and shortcuts; "..." for
items that open a window; check marks for items that switch on and
off; unavailable items ghosted; groups divided by bars, and menus of
about a dozen items.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-15, muimaster.library 19.81), on
2026-11-21, with the demonstration and default Zune settings: the menus
from the screen title bar, the check-mark item and the exclusion group,
Right Amiga + N and S, the unavailable Paste, and the context menu
of the list. The demonstration also builds for ABIv11. Submenu depth and
notifications were read in the Zune source at `af7c436f`.
