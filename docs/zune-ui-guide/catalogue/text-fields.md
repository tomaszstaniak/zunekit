---
type: reference
updated: 2026-10-27
title: Text fields
group: values
status: draft
classes: String (M); BetterString (Z)
summary: Enter or edit a short text, such as a name, a host or a number; TextEditor for multiline text.
---

# Text fields

A text field holds one line of text that the user types or edits: a name,
a host name, a number. Zune's built-in field is the **String** class.
**BetterString** is a separate class with the same attributes and more
editing functions. For multiline text, use **TextEditor**.

![A Server connection window: Name, Host, Port, Anonymous login, User, Password, a multiline Note, the Address it builds, and Save and Cancel](images/textfields-window.png)

*A window for one saved server: single-line fields, a password field, a
multiline note, and an address the user can read but not edit.*

## What you can choose

### Single-line field

A String shows one line in a recessed frame. It scrolls sideways when the
text is longer than the field. Use it for a short text the user types:
names, host names, search words, numbers.

A field can accept only some characters (only digits for a port number),
and can show its text as `*` for a password.

### BetterString

BetterString takes the same attributes as String, so a program can use
either. It adds:

- undo and redo of the last change;
- placeholder text: a hint shown while the field is empty and does not
  have the cursor, such as "Search";
- text of any length (a String has a maximum length);
- completion of file names.

Use it when one of these matters. It is a separate file
(`SYS:Classes/Zune/BetterString.mcc`); if it is missing, the field cannot
be created, so check for it as for any other separate class.

### Multiline text: TextEditor

TextEditor is a separate class for multiline text: a note, a
message, a description. Return starts a new line in it, and Tab inserts a
tab. A scroll bar is a separate object that the program attaches to it.

### Text the user does not edit

A value the program computes, such as the Address in the window above,
can be shown in two ways:

- A **text display**: a Text object with a text frame. It looks recessed
  like a field, has no cursor, and its text cannot be selected or copied.
- A **read-only String** (`MUIA_String_NoInput`). The user can select and
  copy its text, but it looks exactly like an editable field, so the user
  may try to type into it.

Choose by what the user does with the value. An address, a path or a
checksum is often copied into another program: use a read-only String,
since copying matters more there than the look. A value the user only
reads, such as a count or a status, is clearer in a text display. The
window above shows the Address in a text display; the demonstration's
`NOINPUT` option shows it in a read-only String.

### Other controls

- A file or drawer name: a field with a button that opens a file requester
  (Popasl). See Pop-up choosers.
- A number in a known range: a Slider or a numeric button. See Number
  choice.
- One of a fixed set of words: a Cycle, not a field.

## When to use which

| You need | Use |
|---|---|
| A short text: a name, a host, a search word | String |
| A number the user types, such as a port | String that accepts only digits |
| A password | String with `MUIA_String_Secret` |
| Undo, text of unknown length, or placeholder text | BetterString |
| Multiline text | TextEditor |
| A value the program computes, for reading | Text display |
| A value the program computes, which the user may copy | Read-only String |
| A file name | String with a file requester button (Popasl) |
| One of a few fixed values | Cycle or radio buttons |

## Labels and initial values

- **Label every field** with a visible label, on its left, in the
  window's label column (see
  [Layout and grouping](../guidelines/layout-and-grouping.md#alignment)).
  Use a noun: Name, Host, Port. The one common exception is a search
  field above a list or in a toolbar, where its place makes the purpose
  clear; it can go without a label and show "Search" as placeholder text.
- **Start with a useful value** when there is one: the current name of the
  file, the port most servers use. An empty field is right when there is
  no sensible default.
- **Do not put instructions in placeholder text.** Zune's String has no
  placeholder text. BetterString has it (`InactiveContents`), but it
  disappears when the field gets the cursor, so the user cannot read it
  while typing. Put what the user must know in the label, or in a line
  under the field.
- **Make the field as wide as its content** when the content has a known
  length: a port number needs room for five digits, not a whole line.

## Keyboard interaction

- **Tab** moves to the next field or control, **Shift+Tab** to the
  previous one, in the order they appear in the window. A field the user
  clicks gets the cursor.
- **Return** ends the editing of a single-line field. The field loses the
  cursor, and the program is told (see
  [Buttons and actions](../guidelines/buttons-and-actions.md#keyboard-interaction)
  for when Return should also save). The next Tab starts again at the
  first field.
- **In a TextEditor**, Return starts a new line and Tab inserts a tab;
  Shift+Tab leaves the editor. Put the editor last among the fields.
- **The underlined letter of a field's label does not move the cursor
  into the field** in Zune, so do not underline a letter in a field's
  label. See [Known limitations](#known-limitations).

Editing keys of Zune's String:

| Key | Does |
|---|---|
| Left, Right | Move the cursor. |
| Ctrl+Left, Ctrl+Right | Move by a word. |
| Shift+Left, Shift+Right | Go to the start or the end. |
| Backspace, Del | Delete the character before or after the cursor. |
| Shift+Backspace, Shift+Del | Delete to the start or to the end. |
| Ctrl+X | Delete the whole text. |
| Alt with the cursor keys | Mark text. |
| Right Amiga+C, X, V | Copy, cut, paste. |

A String has no undo. BetterString undoes the last change with Right
Amiga+Z.

## Focus and selection

- A field reached with Tab does not select its text; the cursor is at the
  start. To replace the whole text, the user presses Ctrl+X first.
- A double click selects a word, a triple click the whole text.
- Marked text stays marked when the field loses the cursor.

## Disabled and read-only

![The Server connection window with "Anonymous login" checked: User and Password are drawn faded](images/textfields-disabled.png)

*Disabled: with Anonymous login checked, User and Password do not apply.
They keep their text and are drawn faded.*

- **Disable** a field that does not apply now, and keep it in its place.
  Tab skips it, and clicks do nothing. Say why it is disabled if that is
  not clear from the window, as the checkbox does here.
- **Use a text display or a read-only String** for a value the user can
  read but not edit (see [Text the user does not edit](#text-the-user-does-not-edit)).
  Do not disable a field to make it read-only: a disabled field says that
  the value could be edited in another state, and its faded text is harder
  to read.

![The Address shown in a String with NoInput: it looks like an editable field](images/textfields-noinput.png)

*The Address in a read-only String (`NoInput`): it cannot be told from an
editable field.*

## Validation

Zune's String can stop the user typing characters that are never valid
(`MUIA_String_Accept`, `MUIA_String_Reject`) and limit the length. Every
other check is the program's: whether a number is in its range, whether a
name is free, whether a host exists.

![The Port field holding 99999, with the message "Enter a port number from 1 to 65535." beside it; the field has the cursor again](images/textfields-port-error.png)

*An invalid port: the message beside the field says what is allowed, and
the cursor goes back to the field.*

- **Check when the user finishes**: when they press Return in the field,
  and again when they confirm the window. Do not report an error while
  the user is still typing.
- **Show the message next to the field**, and say what is valid, not only
  what is wrong: "Enter a port number from 1 to 65535."
- **Put the cursor back** in the field, and keep the user's text in it.
- **Clear the message** when the value is valid.
- **Check the whole text.** Accept and Reject act on typed characters
  only; text pasted from the clipboard is not filtered. A conversion such
  as `strtol()` stops at the first character that is not a digit and reads
  "80abc" as 80, so check that every character is valid before checking
  the range, as the example below does.

## Long text and narrow windows

![The window at its smallest width: Host shows the start of a long host name, the Note wraps its lines](images/textfields-narrow.png)

*A narrow window: the Host field shows the start of a long name and
scrolls as the cursor moves; the note wraps its lines.*

- A field shows as much text as fits and scrolls sideways with the cursor.
  The user cannot see the whole value at once, so make fields for long
  values stretch with the window.
- A String holds up to 79 characters unless the program sets another
  maximum (`MUIA_String_MaxLen`, at creation). Set it for longer values
  such as paths, or use BetterString.
- A String works with the 8-bit character set of the system; it has no
  UTF-8 support, and each byte counts as one character.

## The field and the program

| The field | The program |
|---|---|
| Edits the text with the keys above; scrolls it when it is longer than the field. | Gives the initial text, the maximum length and the characters it accepts. |
| Tells the program about every change of the text (`MUIA_String_Contents`) and about Return (`MUIA_String_Acknowledge`). | Checks the value and shows a message; decides whether Return also confirms the window. |
| Takes part in the Tab order when the program adds it. | Adds the field to the Tab order and chooses the field that has the cursor when the window opens. |
| Shows `*` for each character of a password field. | Disables fields that do not apply. |
| Draws itself with the colours and frame of the user's settings. | Labels it and chooses its width. |

## For developers

### Classes

| Element | Class | Header | Installed as |
|---|---|---|---|
| String | `MUIC_String`, `StringObject` | `<libraries/mui.h>` | part of muimaster.library |
| BetterString | `"BetterString.mcc"` | `<mui/BetterString_mcc.h>` | `SYS:Classes/Zune/BetterString.mcc` |
| TextEditor | `"TextEditor.mcc"` | `<mui/TextEditor_mcc.h>` | `SYS:Classes/Zune/TextEditor.mcc` |

Main attributes of String:

- `MUIA_String_Contents`: the text; notifies on every change.
- `MUIA_String_Acknowledge`: set when the user presses Return.
- `MUIA_String_MaxLen` (at creation): the buffer size, 80 bytes by default
  including the terminating zero.
- `MUIA_String_Accept`, `MUIA_String_Reject`: the characters the user may
  or may not type.
- `MUIA_String_Integer`: the text as a number; 0 if it is not one.
- `MUIA_String_Secret` (at creation): show `*` for every character.
- `MUIA_String_Format` (at creation): left, centred or right.
- `MUIA_String_AdvanceOnCR`: Return moves the cursor to the next object
  instead of leaving the field.
- `MUIA_CycleChain`: put the field in the Tab order. `MUIA_Disabled`:
  disable it.

### Minimal example

```c
#include <libraries/mui.h>

Child, ColGroup(2),
    Child, Label2("Host"),
    Child, host = StringObject, StringFrame,
        MUIA_String_Contents, "ftp.example.org",
        MUIA_String_Reject, " /:",          /* never valid in a host name */
        MUIA_CycleChain, 1,
        End,
    Child, Label2("Port"),
    Child, HGroup,
        Child, port = StringObject, StringFrame,
            MUIA_String_Accept, "0123456789",
            MUIA_String_MaxLen, 6,
            MUIA_FixWidthTxt, "000000",     /* five digits and the cursor */
            MUIA_CycleChain, 1,
            End,
        Child, port_msg = TextObject, MUIA_Text_Contents, "", End,
        End,
    End,

/* Check the port when the user presses Return in it */
DoMethod(port, MUIM_Notify, MUIA_String_Acknowledge, MUIV_EveryTime,
         app, 2, MUIM_Application_ReturnID, ID_PORT);

/* The whole text must be a number from 1 to 65535. Check every
   character: pasted text is not filtered by Accept. */
static BOOL valid_port(CONST_STRPTR s)
{
    ULONG v = 0;

    if (*s == '\0')
        return FALSE;
    for (; *s; s++) {
        if (*s < '0' || *s > '9')
            return FALSE;
        v = v * 10 + (*s - '0');
        if (v > 65535)
            return FALSE;
    }
    return v >= 1;
}

/* in the main loop, on ID_PORT and before saving */
get(port, MUIA_String_Contents, &text);
if (!valid_port(text)) {
    set(port_msg, MUIA_Text_Contents, "Enter a port number from 1 to 65535.");
    set(win, MUIA_Window_ActiveObject, port);
} else
    set(port_msg, MUIA_Text_Contents, "");
```

These fragments build without warnings for mainline AROS and ABIv11. The
demonstration runs the same calls.

### Demonstration

[Download `textfields.c`](../demos/textfields.c), the Server connection
window on this page. Save does not save anything; it reports the values.

```text
textfields [BETTER] [NOINPUT] [LONG] [SMALL] [LOG <file>]
  BETTER   single-line fields made with BetterString
  NOINPUT  the address in a read-only String instead of a text display
  LONG     a long host name
  SMALL    open the window at its smallest size
  LOG      write a line for every change of focus, Return and action
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o textfields textfields.c
```

## Zune and MUI

Zune's String has MUI 3.8's attributes. MUI 4 and 5 rewrote their String
class; these MUI 5 features are not in Zune's String:

- placeholder text (`MUIA_String_Placeholder`);
- undo, redo and "select all" in the field's context menu;
- numbers of 64 bits (`MUIA_String_Integer64`);
- a password field that cannot be copied.

BetterString gives Zune programs placeholder text and undo. Sources: the MUI
3.8 developer archive and the MUI 5.0 release (autodocs, ChangeLog), linked
under [Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| The underlined letter of a field's label does not move the cursor into the field. | The user cannot reach a field by its letter. | Do not underline letters in field labels; the user reaches fields with Tab or the mouse. | *runtime* |
| A checkbox's underlined letter did nothing while a button, a cycle or a text field had the keyboard focus. It worked when no object had the focus. Other controls and letters were not tested. | After the user has moved with Tab or clicked into a field, the checkbox's letter may not work. | Do not make the letter the only way to the checkbox from the keyboard: Tab reaches it too. Choose the object that has the focus when the window opens for the user's work, not for the letters. | *runtime* |
| Return in a String leaves the field; the next Tab starts at the first field. | The user who presses Return and then Tab starts over. | Set `MUIA_String_AdvanceOnCR` where Return should move on. | *runtime* |
| In a TextEditor, Tab inserts a tab instead of moving on. | Tab never reaches the controls after the editor, such as Save and Cancel. | Put the editor after the other fields. The user reaches the buttons with the mouse, or with Shift+Tab from the first field. | *runtime* |
| Selecting text in a password field and pressing Right Amiga+C copies the real password. | The password can reach the clipboard. | Clear the field after use, and do not fill it with a stored password. | *source* |
| Text pasted into a String is not filtered by Accept and Reject. | Invalid characters can reach the program, such as letters in a field for digits. | Check every character of the value before using it. | *runtime* |
| A read-only String (`NoInput`) looks the same as an editable one. | The user may try to type into it. | Use it where copying the value matters; otherwise use a text display. | *runtime* |
| A String has no undo and no placeholder text. | The user cannot take back a change. | Use BetterString where they matter. | *source* |

## Background

The **Amiga User Interface Style Guide** (Commodore, 1991), chapter
"Application gadgets by type", section on string gadgets
([1991 text](https://amigaos.exec.pl/amiga_user_interface_style_guide/application_gadgets_by_type.html)):
activate the first text gadget of a window when that makes sense, the one
in the upper left; Tab moves to the next and Shift+Tab to the previous;
read-only text should "appear recessed". Zune follows the rule for Tab
and Shift+Tab; which field is active when the window opens is the
program's choice. The guide also asks for Right Amiga+X to erase the text and Right
Amiga+Q to undo; Zune's String uses Ctrl+X to erase and has no undo.

The [KDE HIG](https://develop.kde.org/hig/getting_input/) also places the
message about an invalid value beside the field.

## Tested on

ABIv11 2026.09 x86_64 and mainline AROS x86_64 (nightly of 2026-09-23), on
2026-10-27, with the demonstration and a small test program: Tab and
Shift+Tab, Return, Ctrl+X, the port check (on 2026-10-28 also with pasted
text), the disabled fields, a long host
name in a narrow window, BetterString's undo, the read-only String, Tab in
the TextEditor, and shortcut letters with and without a focused control.
Default Zune settings. A larger font set in Zune's preferences was checked
with the demonstration on ABIv11, and on mainline with its previous
version. The other editing keys and the limits marked *source* were read
in the Zune source at mainline `827810f5f1`.
