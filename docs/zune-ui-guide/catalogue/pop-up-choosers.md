---
type: reference
updated: 2026-11-21
title: Pop-up choosers
group: values
status: draft
classes: Popstring, Popobject, Poplist, Popasl, Popscreen (M)
summary: A text field with a button that opens a list or a requester; the user types a value or picks one.
---

# Pop-up choosers

A pop-up chooser is a text field with a small button beside it. The
button opens a list or a requester; the choice is written into the
field. The user can still type the value. Zune's classes are
**Popstring** and its subclasses **Poplist**, **Popobject**, **Popasl**
and **Popscreen**.

![An Export picture window: Folder with a drawer button, Name, Format, Caption font, Licence and Screen with pop-up buttons, Export and Cancel](images/popups-window.png)

*Folder opens a drawer requester; Format, Caption font, Licence and
Screen open a list or a requester. Name is a plain text field.*

## What you can choose

### List of values (Poplist)

A fixed list of strings under the field, such as file formats. A
double click writes the chosen entry into the field; so does Return,
once the user has clicked in the list.

![The Format list open under its field: PNG, JPEG, ILBM, BMP and GIF](images/popups-poplist.png)

*The list opens under the field, as wide as the field and its button.*

### List or other object (Popobject)

Any object in the pop-up, most often a list that the program fills and
reads itself: entries with more than one column, entries that change,
or a list with a search field.

![The Licence list open under its field, with CC BY-SA 4.0 selected](images/popups-licence.png)

*A list in a Popobject. The program selects the current value when the
list opens.*

### File, drawer or font requester (Popasl)

The system's ASL requester for a file, a drawer or a font. The field
takes the full path, or a font as name/size. Use the drawer image on
the button for a drawer, and the file image for a file.

![The drawer requester "Choose a folder" with RAM: open](images/popups-asl-folder.png)

*The drawer requester for Folder.*

The requester runs on its own: the window stays usable while it is
open, and the button is unavailable until it closes.

### Public screen (Popscreen)

A list of the public screens, for a program that lets the user choose
where it opens.

### Other controls

- A [cycle](cycle.md) when the user only picks from a few fixed values
  and never types one.
- A [List](list.md) in the window when the choice is the main task of
  the window.

## When to use which

| You need | Use |
|---|---|
| A value the user may type, or pick from a fixed list | Poplist |
| A value picked from a list the program builds | Popobject with a list |
| A file, drawer or font | Popasl |
| A public screen | Popscreen |
| One of a few fixed values, never typed | Cycle |

## How to use it

### Field and button

- Label the field as any [text field](text-fields.md): the label names
  the value, not the button.
- Make the field wide enough for the usual values. A pop-up list is as
  wide as the field and its button, and so is the font requester;
  longer entries are cut.
- Check what the user typed, as for any text field: a pop-up does not
  stop the user from typing a value that is not in it.

![The caption font requester, as wide as the Caption font field](images/popups-asl-font.png)

*The font requester takes the width of its field. A narrow field gives
a narrow requester with cut font names.*

### Choosing

| Action | Effect |
|---|---|
| Click on the button | Opens the pop-up. |
| Ctrl+P in the field | Opens the pop-up. |
| Double click on an entry | Writes it into the field and closes the pop-up. |
| Click on an entry, then Up, Down and Return | Moves through the list and writes the entry. |
| Esc | Closes the pop-up without a change. |

These are Zune's default keys. The list in a pop-up takes the arrow keys
and Return only after the user has clicked in it; until then they do
nothing. A click outside the pop-up does not close it.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Opens the pop-up under the field, and the requester in its own task. | Chooses the pop-up and the button image. |
| Poplist and Popscreen: select the current value, and write the chosen entry. | Popobject: selects the current value when the list opens, and writes the chosen entry when it closes. |
| Closes Poplist and Popscreen on a double click. | Closes a Popobject on a double click. |
| Popasl: fills the requester from the field and writes the result back. | Checks typed values; waits for open requesters before it quits. |

## Examples

[Download `popups.c`](../demos/popups.c), the Export picture window on
this page. Export only reports the fields; nothing is written.

## For developers

### Classes

```c
Child, Label2("Format"),
Child, PoplistObject,
    MUIA_Popstring_String, (IPTR)(StringObject, StringFrame,
        MUIA_CycleChain, 1, End),
    MUIA_Popstring_Button, (IPTR)PopButton(MUII_PopUp),
    MUIA_Poplist_Array, (IPTR)formats,
End,

Child, Label2("Folder"),
Child, PopaslObject,
    MUIA_Popstring_String, (IPTR)(StringObject, StringFrame,
        MUIA_CycleChain, 1, End),
    MUIA_Popstring_Button, (IPTR)PopButton(MUII_PopDrawer),
    MUIA_Popasl_Type, ASL_FileRequest,
    ASLFR_DrawersOnly, TRUE,
End,
```

Headers: `libraries/mui.h`, `libraries/asl.h`. Neither the field nor
the button is in the Tab order unless you set `MUIA_CycleChain`.

| Attribute | Use |
|---|---|
| `MUIA_Popstring_String` | The field. |
| `MUIA_Popstring_Button` | The button; `PopButton(MUII_PopUp)`, `MUII_PopFile` or `MUII_PopDrawer`. |
| `MUIA_Poplist_Array` | NULL-terminated array of entries. Zune does not copy it. |
| `MUIA_Popobject_Object` | The object in the pop-up, such as a Listview. |
| `MUIA_Popobject_StrObjHook` | Called when the pop-up opens: select the field's value in the object. Return FALSE to keep it closed. |
| `MUIA_Popobject_ObjStrHook` | Called when the pop-up closes with success: write the choice into the field. |
| `MUIA_Popasl_Type` | `ASL_FileRequest` or `ASL_FontRequest`. ASL tags such as `ASLFR_DrawersOnly` go to the requester. |
| `MUIA_Popasl_Active` | TRUE while the requester is open. |

### Minimal example

```c
/* A Popobject with a list: the hooks copy between field and list */
AROS_UFH3S(void, licence_close,
    AROS_UFHA(struct Hook *, hook, A0),
    AROS_UFHA(Object *, list, A2),
    AROS_UFHA(Object *, str, A1))
{
    AROS_USERFUNC_INIT
    char *e = NULL;
    DoMethod(list, MUIM_List_GetEntry, MUIV_List_GetEntry_Active, (IPTR)&e);
    if (e)
        set(str, MUIA_String_Contents, (IPTR)e);
    AROS_USERFUNC_EXIT
}

pop = PopobjectObject,
    MUIA_Popstring_String, (IPTR)str,
    MUIA_Popstring_Button, (IPTR)PopButton(MUII_PopUp),
    MUIA_Popobject_StrObjHook, (IPTR)&open_hook,
    MUIA_Popobject_ObjStrHook, (IPTR)&close_hook,
    MUIA_Popobject_Object, (IPTR)(lv = ListviewObject,
        MUIA_Listview_List, (IPTR)(ListObject, InputListFrame,
            MUIA_List_SourceArray, (IPTR)licences, End),
    End),
End;

/* A Popobject does not close itself */
DoMethod(lv, MUIM_Notify, MUIA_Listview_DoubleClick, TRUE,
         (IPTR)pop, 2, MUIM_Popstring_Close, TRUE);
```

The requester of a Popasl runs in its own task. Before the program
disposes the application, check `MUIA_Popasl_Active`: Zune does not
wait for an open requester.

### Demonstration

```text
popups [LOG <file>]
  LOG  write a line for every change, pop-up and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o popups popups.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's pop-up classes have MUI 3.8's attributes, with these differences
for a developer:

- Popscreen is a private class in the MUI 3.8 documentation; Zune
  builds it in.
- MUI 3.8 freezes the program until an open Popasl requester closes
  when the object is disposed. Zune does not wait.
- Zune calls a Popobject's `MUIA_Popobject_WindowHook` at every
  opening; MUI 3.8 describes one call, after the window is made.
- The MUI 5 autodocs of these classes repeat MUI 3.8's, apart from a
  note that Popasl's start replaces an initial file and drawer given at
  creation. Zune's default start does the same: it takes them from the
  field.

Sources: the headers and the Popstring, Popobject, Poplist, Popasl and
Popscreen autodocs of the MUI 3.8 developer archive and the MUI 5.0
release, linked under [Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| The list in a pop-up takes no keys until the user clicks in it. | The user cannot choose with the keyboard alone. | None in the program; Ctrl+P and Esc work. | *runtime* |
| A Popasl requester opens at the left of the screen, not over its field; the font requester is as wide as the field. | The user looks for the requester; a narrow field gives cut font names. | Make the field wide enough. | *runtime* |
| A click outside a pop-up does not close it. | The list stays open over the window. | None in the program; Esc or the button closes it. | *source* |
| Poplist and Popscreen use the strings they are given without copying them. | Strings freed while the window is open show as garbage. | Keep the array in memory. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Requesters"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/requesters.html)),
asks programs to use the standard ASL requesters where they can, so the
user does not learn a new one in every program. It has no pop-up
chooser; MUI added the pop-up classes, and its
3.8 autodoc recommends the PopUp, PopFile and PopDrawer images for the
three kinds of button.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-15, muimaster.library 19.81), on
2026-11-21, with the demonstration and default Zune settings: the
buttons, double clicks, Ctrl+P, the arrow keys and Return before and
after a click in the list, Esc, Tab in the pop-up, the drawer and font
requesters with typing in the window meanwhile, and the list of
screens. The demonstration also builds for ABIv11. Copying, closing and
the hooks were read in the Zune source at `af7c436f`.
