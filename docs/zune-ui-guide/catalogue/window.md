---
type: reference
updated: 2026-11-21
title: Window
group: windows
status: draft
classes: Window, Application (M)
summary: Open a program's windows at a useful size, close them safely, and keep them responsive while the program works.
---

# Window

Every Zune program shows its controls in windows. A **Window** object
holds one group of controls and opens an Intuition window for it; the
**Application** object holds the windows, the menus and the program's
connection to the system.

![A Notes window with a list of three notes, New and Delete buttons and the line "3 notes"](images/window-notes.png)

*The main window of a small program: a list, two buttons and a status
line. The list takes the room the window gains when the user makes it
larger.*

## What you can choose

### Main window

One window that stays open while the program runs. Closing it ends the
program. Give it the program's name as its title.

### Secondary window

A window for settings, details or a tool, opened from the main window
or a menu. Open it over the window it belongs to, and let the user close
it without ending the program.

![A Notes settings window centred over the Notes window, with Sort by, Confirm deleting and Save, Use and Cancel](images/window-settings.png)

*Settings opens centred over the main window. Its title is cut because
the window is only as wide as its contents.*

### Requester

A short question with buttons, such as "Save the changes?", opened with
`MUI_Request()`. It blocks the window until the user answers. See
[Buttons and actions](../guidelines/buttons-and-actions.md) for the
wording of the buttons.

## When to use which

| You need | Use |
|---|---|
| The program's work area | Main window |
| Settings or details the user opens and closes | Secondary window |
| A yes or no question before an action | Requester |
| A short choice from a list beside a field | A [pop-up chooser](pop-up-choosers.md) |

## How to use it

### Size and position

Zune opens a window centred on the screen, at the size its contents ask
for. Controls with no natural size, such as lists and text areas, ask
for little, so the window opens small:

![The same Notes window without a default size: narrow, with "Ideas for the garden" cut](images/window-nosize.png)

*Without a default size the window is narrow, and the longer entries
are cut.*

Set a default size for such windows, as a share of the visible screen
(`MUIV_Window_Width_Visible(40)`). The user can then make the window
larger or smaller. A window whose contents cannot change size gets no
size gadget.

### Remembering size and position

Give every window an ID (`MUIA_Window_ID`). Zune uses it to remember
where the user put the window and how large it was, if the user has
chosen this in the Zune settings. By default Zune forgets both when the
program ends.

### Title

- Name the main window after the program, or after the open document.
- Name a secondary window after what it shows: "Notes settings".
- Keep titles short. A window is as wide as its contents, not its title,
  so a long title is cut.
- `MUIA_Window_ScreenTitle` replaces the screen's title bar while the
  window is active; use it for the program's name and version.

### Closing

The close gadget and Esc both ask the program to close the window; Zune
does not close it. The program closes it, or asks first. When the user
would lose work, ask, and offer to save:

![A requester over the Notes window: "The notes have changed. Save them before closing?" with Save, Don't save and Cancel](images/window-close-question.png)

*The question before closing. Cancel keeps the window open.*

Close a secondary window on Esc or its close gadget as Cancel does:
without applying its changes.

### While the program works

When the program does something that takes a while, put the window to
sleep (`MUIA_Window_Sleep`, or `MUIA_Application_Sleep` for all
windows). Zune shows the busy pointer and ignores input, but still
redraws the window. Say what is happening in the window.

![The Notes window asleep: the busy pointer over the list and "Saving..." in the status line](images/window-sleep.png)

*Saving: the busy pointer, and "Saving..." in the status line.*

Sleep counts: every TRUE needs its own FALSE before the window wakes.

### Keyboard

| Key | Effect |
|---|---|
| Tab, Shift+Tab | Next or previous control in the window's Tab order. |
| Ctrl+Tab | No control has the focus. |
| Esc | Asks to close the window. |
| Right Amiga + letter | The menu item with that shortcut. |

These are Zune's default keys; the user can change them in the Zune
settings. Return does not press a default button by itself.

When no control has the focus, Zune can send the keys to one control of
your choice (`MUIA_Window_DefaultObject`). The MUI documentation
suggests the list of a window that has one list.

### What Zune does, and what your program does

| Zune | Your program |
|---|---|
| Opens the window, lays out the controls and redraws them. | Sets a default size where the contents need one. |
| Reports the close gadget and Esc (`MUIA_Window_CloseRequest`). | Closes the window, or asks first. |
| Shows the busy pointer and blocks input while the window sleeps. | Puts the window to sleep and wakes it, and says what it does. |
| Remembers size and position when the user's settings say so. | Gives every window an ID. |

## Examples

[Download `window.c`](../demos/window.c), the Notes window on this page
and on [Menus](menus.md). Save only waits a moment with the window
asleep; nothing is stored. `NOSIZE` opens the window without a default
size.

## For developers

### Classes

```c
app = ApplicationObject,
    MUIA_Application_Title, (IPTR)"Notes",
    MUIA_Application_Base, (IPTR)"NOTES",
    SubWindow, (IPTR)(win = WindowObject,
        MUIA_Window_Title, (IPTR)"Notes",
        MUIA_Window_ID, MAKE_ID('M', 'A', 'I', 'N'),
        MUIA_Window_Width, MUIV_Window_Width_Visible(40),
        MUIA_Window_Height, MUIV_Window_Height_Visible(50),
        WindowContents, (IPTR)contents,
    End),
End;
```

Header: `libraries/mui.h`.

| Attribute | Use |
|---|---|
| `MUIA_Window_ID` | Four characters that name the window, unique in the program. |
| `MUIA_Application_Base` | The program's base name; Zune stores remembered windows under it. |
| `MUIA_Window_Width`, `_Height` | Default size. `MUIV_Window_Width_Visible(p)` is p per cent of the visible screen. |
| `MUIA_Window_LeftEdge`, `_TopEdge` | Position. Default `MUIV_Window_LeftEdge_Centered`. |
| `MUIA_Window_RefWindow` | Centre on this window instead of the screen. Takes effect at the next opening. |
| `MUIA_Window_CloseRequest` | Set when the user asks to close. Notify on it. |
| `MUIA_Window_Sleep` | Busy pointer, no input. Counts nested calls. |
| `MUIA_Window_DefaultObject` | The control that gets the keys while no control has the focus. |
| `MUIA_Window_ScreenTitle` | The screen title while the window is active. |

### Minimal example

```c
/* Close only after asking */
DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE,
         (IPTR)app, 2, MUIM_Application_ReturnID, ID_CLOSE);

/* in the input loop */
case ID_CLOSE:
    if (!changed || MUI_Request(app, win, 0, "Notes",
            "_Save|_Don't save|_Cancel",
            "The notes have changed.\nSave them before closing?") != 0)
        running = FALSE;
    break;

/* A settings window centred over the main window */
set(setwin, MUIA_Window_RefWindow, (IPTR)win);
set(setwin, MUIA_Window_Open, TRUE);

/* Busy while saving */
set(app, MUIA_Application_Sleep, TRUE);
save_notes();
set(app, MUIA_Application_Sleep, FALSE);
```

`MUI_Request()` returns 1 for the first button, 2 for the second, and 0
for the last one.

### Demonstration

```text
window [NOSIZE] [LOG <file>]
  NOSIZE  no default size: the window opens as small as its contents
  LOG     write a line for every menu choice, window event and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o window window.c
```

`<SDK>` is the Developer directory of a mainline build, or the ABIv11 SDK.
The demonstration builds without warnings for both.

## Zune and MUI

Zune's Window and Application have MUI 3.8's attributes, with these
differences for a developer:

- The MUI 3.8 and MUI 5 autodocs say that a window with an ID remembers
  its size and position. In Zune this depends on the user's Zune
  settings, and the default forgets them when the program ends.
- MUI 5 adds `MUIA_Window_ActiveObject` values for moving the focus left,
  right, up and down. Zune has only next and previous.
- `MUIA_Window_Menu`, `MUIA_Window_FancyDrawing` and
  `MUIA_Window_UseLeftBorderScroller` are in Zune's headers but have no
  effect.

Sources: the headers and the Window and Application autodocs of the MUI
3.8 developer archive and the MUI 5.0 release, linked under
[Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| Size and position are forgotten when the program ends, unless the user changes the Zune settings. | Windows open at the default place every time. | Give a sensible default size; keep the IDs, so the user's choice works. | *runtime*, *source* |
| A window is as wide as its contents, not its title. | Long titles are cut. | Short titles, or a default width. | *runtime* |
| The close gadget and Esc only ask to close. | A program that ignores the request cannot be closed with them. | Notify on `MUIA_Window_CloseRequest` in every window. | *runtime* |
| Commodities Exchange's Show and Hide are not handled by default. | The user cannot hide or show the program from Exchange. | Handle them with `MUIA_Application_BrokerHook` if the program needs them. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Windows"
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/windows.html)):
give windows a sensible default size and position, keep the user's
changes for the session, and give a window with a work area a size
gadget. MUI added remembering size and position by window ID.

## Tested on

Mainline AROS x86_64 (nightly of 2026-11-15, muimaster.library 19.81), on
2026-11-21, with the demonstration and default Zune settings: the
default size and the window without one, the menus, Esc and the close
gadget with and without changes, the question before closing, the
settings window over the main window, sleeping while saving, Tab, and
reopening after a change of size. The demonstration also builds for
ABIv11. Remembering windows, the gadgets and the keys were read in the
Zune source at `af7c436f`.
