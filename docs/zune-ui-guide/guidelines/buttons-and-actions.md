---
type: guideline
updated: 2026-11-17
title: Buttons and actions
status: draft
summary: Labels, order and alignment of action buttons; Cancel, Stop and Close; preferences windows; keyboard use.
---

# Buttons and actions

Action buttons start, confirm or cancel what a window is for. They usually
sit in a row along the bottom edge of the window. This page covers their
labels, order and alignment, the difference between Cancel, Stop and Close,
preferences windows, and how they are used from the keyboard.

![A Save as window: a Name field, Save at the lower left and Cancel at the lower right](images/actions-save-as.png)

*Save on the left; Cancel on the right.*

## Button labels

Use an action verb such as Save, Print or Delete. Prefer a specific label
over OK or Yes when the user is making a choice: the label then states the
result, and the user does not have to read the question again to know what
the button does. Keep labels to one to three words.

A message that only informs, with a single button to acknowledge it, can
use OK.

## Button order

Place the button that confirms the action first, on the left, and the
button that cancels it last, on the right. Other actions go between them.

![The question "Save the changes to Letter before quitting?" with Save, Discard and Cancel](images/actions-unsaved-changes.png)

*Save, Discard, Cancel.*

This is the order of the Amiga User Interface Style Guide (1991) and of the
examples in the MUI documentation, and AROS's preferences windows use it.
GNOME uses the reverse order, with cancellation first. Zune programs keep the
Amiga order, the one AROS's own windows use.

## Button alignment

Order and alignment are separate choices: the same order can be spread
across the window or grouped at one side.

- **Dialogs** such as Save as: the confirming button at the left edge, Cancel
  at the right edge, empty space between them. This follows the 1991 style
  guide.
- **Preferences windows**: Save, Use and Cancel grouped at the right, as
  described under [Preferences windows](#preferences-windows).

## Cancel, Stop and Close

- **Cancel** closes the window and leaves everything as it was before the
  window opened. Use it only when that is true.
- **Stop** ends work in progress. What is already done stays done; say what
  was done.
- **Close** closes the window when there is nothing left to cancel, for
  example after the work has ended.

![Copying files: a bar part way, "Copying file 27 of 50" and a Stop button](images/actions-copy-running.png)

*While the copy runs: Stop.*

![After Stop: "Stopped: files 1-30 of 50 were copied." and a Close button](images/actions-copy-stopped.png)

*After the copy has ended: Close, in the same place.*

A Cancel button during a copy would promise that nothing has changed, while
some files are already on the disk.

## Confirmation and applying changes

A window that carries out one action confirms it with a button named after
that action, such as Save or Print, and closes once the action is done.

AROS's preferences windows also let the user try settings before deciding,
with **Test** and **Revert**:

- **Test** makes the edited settings active. The window stays open, and the
  change is temporary.
- **Revert** returns to the settings that were active when the window
  opened. It is available only after Test.
- **Cancel** after Test does the same as Revert, then closes the window.
- **Use** or **Save** after Test keeps the tested settings.

Use the label Test only for this behaviour: a change that Cancel undoes. A
button whose change stays after Cancel is a different action and needs a
different name.

## Preferences windows

A preferences window ends with three choices:

- **Save**: apply the settings and keep them after a restart;
- **Use**: apply them until the next restart;
- **Cancel**: close the window and change nothing, including anything
  tried with Test.

Offer Use only when the settings can be applied without being kept.

Follow the layout of AROS's own preferences windows: Test and Revert at the
lower left, Save, Use and Cancel together at the lower right, in that order.

![AROS Locale Preferences: Test and an unavailable Revert at the lower left; Save, Use and Cancel at the lower right](images/actions-locale-prefs.png)

*Locale Preferences: Test and Revert at the left; Save, Use and Cancel at
the right. Revert is unavailable until Test has been used.*

![A small Settings window with "Keep a backup copy", and Save, Use and Cancel at the lower right](images/actions-settings.png)

*A program's own settings window in the same layout, without Test.*

## Ellipsis in labels

End a label with three full stops when the action needs more information
or a decision from the user before it is carried out: "Save as...",
"Print...", "Settings...". A button that carries out its action at once has
no ellipsis: "Save", "Copy files".

## Keyboard interaction

- **Focus**: Tab moves the keyboard focus from button to button. Return
  presses the button that has the focus.
- **Default button**: in a question made with Zune's requester, one button
  can be marked as the default. It has the focus when the question opens, so
  Return presses it. Make the default an action that loses no data, never
  Discard or Delete. When the question confirms a destructive action, make
  Cancel the default.
- **Return in text fields**: in a single-line field, Return may activate
  the dialog's default action when this is expected, as in Save as. In a
  multiline field, it inserts a line break. Use Tab to move between fields.
  Zune does not connect Return in a field to any button: the program decides
  what it does (see [Implementation](#implementation)).
- **Esc and the close gadget** ask to close the window. Handle that request
  as Cancel, or as Stop while work runs.
- **Shortcut letters**: the underlined letter in a label presses the button.
  Choose letters that are unique in the window. Do not make a letter the
  only keyboard way to a control: in Zune, a letter can stop working while
  another control has the focus (see [Known limitations](#known-limitations)).

In Zune's requester, Esc and the shortcut letters have no effect; Tab and
Return work. See [Known limitations](#known-limitations).

The 1991 style guide advised against pressing OK with Return. MUI's requester
and GNOME's dialogs press a default button with Return, and GNOME exempts
destructive actions. Zune programs use a default button, with the rule above.

## Destructive actions

Separate destructive actions from frequently used controls to reduce
accidental activation. Give them explicit labels such as Discard or Delete,
and never make them the default.

In your own windows, leave extra space between a destructive button and the
confirming one. Zune's requester spaces all its buttons evenly, so there the
label and the choice of default are what set a destructive button apart.

## Unavailable actions

Disable a button that cannot be used at the moment, and keep it in place.
The window keeps its layout, and the user can see that the action exists.
Revert in Locale Preferences is an example: unavailable until settings have
been tested.

## Implementation

| Zune | Your program |
|---|---|
| Lays out the buttons in the group you give. | Chooses the labels, the order and the alignment. |
| Underlines the shortcut letter and presses the button when the letter is typed (in ordinary windows). | Picks letters that are unique in the window. |
| Moves the focus with Tab; Return presses the focused button. | Adds the buttons to the cycle chain and sets where the focus starts. |
| Turns Esc and the close gadget into a close request. | Handles the close request as Cancel, or as Stop while work runs. |
| Reports Return in a single-line field (`MUIA_String_Acknowledge`). | Decides whether Return there activates the default action, and connects it. |
| Gives the requester's default button the focus. | Chooses a default that loses no data. |
| | Replaces Stop with Close when the work ends, and disables buttons that cannot be used. |

The calls behind each part:

```c
/* A labelled button with a shortcut letter, in the Tab order */
save = SimpleButton("_Save");
set(save, MUIA_CycleChain, 1);

/* A dialog: Save at the left edge, Cancel at the right edge */
Child, HGroup,
    Child, save,
    Child, HSpace(0),
    Child, cancel,
    End,

/* A preferences window: Save, Use and Cancel grouped at the right */
Child, HGroup,
    Child, HSpace(0),
    Child, HGroup, MUIA_Group_SameWidth, TRUE,
        Child, save, Child, use, Child, cancel,
        End,
    End,

/* Esc and the close gadget: treat as Cancel */
DoMethod(win, MUIM_Notify, MUIA_Window_CloseRequest, TRUE,
         app, 2, MUIM_Application_ReturnID, ID_CANCEL);

/* Return in a single-line field: Zune reports it as MUIA_String_Acknowledge;
   connect it to the default action only where that is expected */
DoMethod(name, MUIM_Notify, MUIA_String_Acknowledge, MUIV_EveryTime,
         app, 2, MUIM_Application_ReturnID, ID_SAVE);

/* A question: '*' marks the default, the last button returns 0 */
r = MUI_Request(app, win, 0, "Quit", "*_Save|_Discard|_Cancel",
                "Save the changes to \"Letter\" before quitting?");

/* Stop and Close in one place: two pages of a page group */
Child, buttons = VGroup, MUIA_Group_PageMode, TRUE,
    Child, stop, Child, close,
    End,
set(buttons, MUIA_Group_ActivePage, 1);   /* the work has ended */

/* An unavailable action */
set(revert, MUIA_Disabled, TRUE);
```

AROS's preferences programs build their windows with the Zune classes
PrefsWindow and SystemPrefsWindow, which provide Test, Revert, Save, Use and
Cancel with the behaviour described above.

## Known limitations

| In Zune's requester (`MUI_Request`) | Effect | What remains |
|---|---|---|
| The underlined letters do not press the buttons. | The shortcut letters shown on the buttons cannot be used. | Tab and Return. For a question that needs shortcut letters, build a small window instead. |
| Esc does nothing. | The question cannot be cancelled with a single key. | Tab to Cancel, then Return. |

| In ordinary windows | Effect | What remains |
|---|---|---|
| A checkbox's underlined letter did nothing while a button, a cycle, a text field or another checkbox had the keyboard focus, and a button's letter did nothing while another button had it. Both worked when no object had the focus. | After the user has moved with Tab or clicked into a field, the letter may not work. | Tab to the control. Choose the object that has the focus when the window opens for the user's work, not to keep the letters working. |

Seen on mainline AROS and on ABIv11 2026.09; the button letters on mainline AROS (2026-11-17), see [Button](../catalogue/button.md).

## References

- [Amiga User Interface Style Guide](https://amigaos.exec.pl/amiga_user_interface_style_guide/index.html)
  (Commodore, 1991): "Action gadget", "Requesters", "Keyboard equivalents",
  "Conventions for your application's prefs".
- MUI 3.8 developer documentation: `MUIdev.guide` and the `MUI_RequestA`
  autodoc, in the [MUI 3.8 developer archive](https://aminet.net/package/dev/mui/mui38dev).
- [GNOME HIG: Dialogs](https://developer.gnome.org/hig/patterns/feedback/dialogs.html),
  for the reverse button order and Return on the confirming button.
- [KDE HIG: Text and labels](https://develop.kde.org/hig/text_and_labels/),
  for action verbs in labels and the ellipsis.

## Example program

[Download `actions.c`](../demos/actions.c). Its main window opens the four
windows on this page: Save as, Settings, a copy with Stop and Close, and the
unsaved-changes question. The actions are simulated: nothing is saved or
copied. `actions LOG <file>` writes a line for every choice.

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o actions actions.c
```

`<SDK>` is the ABIv11 SDK, or the Developer directory of a mainline build.

## Tested on

ABIv11 2026.09 x86_64 and mainline AROS x86_64 (nightly of 2026-09-23), on
2026-10-25, with default Zune settings: shortcut letters, Return, Esc, Tab
and the requester's default button in the example program, and Esc in
Locale Preferences. The behaviour of Test, Revert and Cancel was read in the
Zune source. On 2026-10-27, on the same systems, a small test program
checked a checkbox's letter with and without another control focused. On
2026-11-17, on mainline AROS (nightly of 2026-11-13), the
[Button](../catalogue/button.md) demonstration checked button letters
while another button had the focus.
