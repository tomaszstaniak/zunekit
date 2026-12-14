---
type: guideline
updated: 2026-10-27
title: Layout and grouping
status: draft
summary: Grouping controls by task, label alignment, spacing, frames, and windows that change size, font or language.
---

# Layout and grouping

A window is easier to use when the controls that belong together sit
together, labels and fields line up, and the window still works when the
user changes its size, its font or its language. This page covers how to
group and order controls, align labels, space and frame groups, and how a
Zune window follows the user's settings.

![An Export picture window: Format, Size and Destination groups, each with a title; Export at the lower left and Cancel at the lower right](images/layout-export.png)

*Settings grouped by subject: the format of the file, the size of the
picture, where it goes.*

## Grouping

Put controls together when the user sets them together, and separate
subjects into groups. In the window above, the format, the size and the
destination are three decisions; each has its own group.

- **Keep dependent controls next to what they depend on.** Quality applies
  only to JPEG, so it sits under File format and is disabled for other
  formats. Keep proportions sits under Width and Height, which it links.
- **Name each group** after its subject with a noun: Format, Size,
  Destination.
- **Hide what most users do not need** behind a checkbox or a separate
  window, rather than adding it to every group.

![The same window with "Show metadata" checked: a Metadata group with Author and "Include the date" appears above the checkbox](images/layout-export-metadata.png)

*Optional settings shown on request. The window grows to fit the new group.*

## Order

Arrange groups and controls in the order the user works through them:
from top to bottom, and from left to right within a row. Put the
choice that changes other controls first: here the file format decides
whether Quality and Keep transparency apply.

The keyboard follows the same order. Tab moves through the controls that
the program has added to the Tab order, in the order they appear in the
window, so a window laid out in reading order needs no extra work for the
keyboard. See
[Buttons and actions](buttons-and-actions.md#keyboard-interaction).

## Alignment

Put labels in a column on the left, aligned to the right, and start every
field at the same place. The eye then finds each label beside its field,
and the fields read as one column.

| Fields placed one row at a time | Labels in a column |
|---|---|
| ![Every field starts where its label ends, so the fields start at four different places; no groups](images/layout-problem.png) | ![The grouped window: labels aligned to the right in one column per group, fields starting at one edge](images/layout-export.png) |
| Each field starts where its label ends. Nothing shows which settings belong together. | A label column in each group, and the groups by subject. |

- **Checkboxes** go in the field column, with their text on the right.
  Leave the label column empty beside them.
- **Units** such as "pixels" follow the field they describe.
- **Labels line up with the text in the field.** Zune's label helpers place
  the text of a label on the same line as the text of the field beside it,
  whatever frames the user has chosen.

Each group has its own label column, as wide as its longest label. In the
window above, the fields of Format therefore start further right than
those of Size. Separate columns are normal for separate groups.

One label width for the whole window is a variant of the layout. It helps
when the groups read as one form from top to bottom and their labels have
similar lengths. It does not help when one long label would leave a wide
empty space beside the short labels of the other groups. To use it, give
the labels of all groups the width of the longest one:

![The same window with one label width for all three groups: every field starts at the same place](images/layout-align.png)

*One label width for the whole window: all fields start at the same place.*

## Spacing

Spacing is the user's setting. Zune's preferences set the space between
the objects of a group and around the edge of a window, and the inner space
of each kind of frame. A Zune window takes these values from the user's
settings, so different users see the same window with different spacing.

- **Start from the user's spacing.** A spacing set by the program replaces
  the user's setting for that group, so set one only when the group needs
  it. A common case is spacing 0 between objects that form one control,
  such as a text editor and its scroller. Check such a group with other
  spacing settings too.
- **Separate groups with frames, titled bars or the group spacing**
  rather than with spacers of a fixed size: frames and groups take their
  space from the settings.
- **Use a flexible spacer to push objects apart**: the space between
  Export and Cancel takes whatever width is left.

## Frames and group titles

A frame with a title tells the user that a set of controls is one subject.
Use one when a window has several subjects with several controls each, as
the Export picture window does.

Leave frames out when a window has one subject. A Save as window with a
name field and two buttons needs no frame: the window title already names
the subject.

Not every group needs a frame or a title. Most groups only arrange
controls, such as a row with a field and its unit, or the row of buttons,
and have neither. Avoid a frame inside a frame where it adds a border but
no new subject; inside a framed group, a titled bar or the group spacing
usually separates the parts well enough.

![The same settings separated by thin bars with the titles Format, Size and Destination, without frames](images/layout-noframes.png)

*A lighter alternative: a titled bar above each group instead of a frame.*

A titled bar takes less room than a frame and draws less. It suits a
window with a few small groups that follow each other in one column.

## Actions

Put the buttons that act on the whole window in a row along the bottom,
below and outside the groups. The order and alignment of the buttons are
described in [Buttons and actions](buttons-and-actions.md).

Keep each button at its own width. If the buttons take a share of the
window's width, they grow with the window:

| Buttons that take a share of the width | Buttons at their own width |
|---|---|
| ![A wide window with no groups: the Export and Cancel buttons are each about a third of the window wide](images/layout-problem-wide.png) | ![The grouped window made wide: fields and the slider stretch; labels, number fields, checkboxes and buttons keep their size](images/layout-export-wide.png) |
| Export, the space between and Cancel each get a third of the width. | Only the space between the buttons takes the extra width. |

## Resizing

Decide for each control whether it should take extra space:

- **Stretch** fields for text of unknown length (a file name), sliders, and
  lists.
- **Keep their size** for labels, checkboxes, buttons and number fields.

The wide window above shows both. The file name and the slider take the
width; the number fields stay as wide as five digits.

A Zune window cannot be made smaller than its contents need: the smallest
width and height come from the controls in it. The Export picture window
opens at that size, since nothing in it asks for more.

Limiting the size of a control is right when its content has a known
length. A width or height field holds at most five digits, so a field five
digits wide shows the whole number and tells the user what it holds. Give
such a field a width measured as text, not in pixels: the width then
follows the user's font. Check the window with a larger font and with
longer labels, as below.

## Longer labels and translations

Labels in other languages are often longer. The same window in German:

| German labels | German labels, one label width |
|---|---|
| ![The window in German: the label column and the window are wider; the Format, Size and Destination groups start their fields at different places](images/layout-german.png) | ![The German window with one label width: all fields start at the same place](images/layout-german-align.png) |

The label column grows to the longest label, and the window grows with
it. Nothing has to change in the layout as long as:

- no text is placed in an object of a fixed width, except a width measured
  from the longest label in the language in use, as for aligned labels;
- labels and buttons are not given a width that fits one language;
- the window is not given a fixed size.

The Amiga style guide (1991) asks the same: allow for German text that is
"bound to grow 30-50%".

## Preferences and application settings

![The Export picture window with Arial 16 as the normal font and the largest group spacing: all text larger, more space between rows](images/layout-large-font.png)

*The same window with a larger font and the largest group spacing, set in
Zune's preferences. The program was not changed.*

![The German window with one label width, a larger font and larger spacing: the fields still line up](images/layout-large-font-german.png)

*German labels, one label width, larger font: the alignment holds,
because the label width is measured in the font in use.*

Zune's preferences decide most of the look of a window. The program
decides its structure:

| The user, in Zune's preferences | Zune, when the user has set nothing | The program |
|---|---|---|
| Fonts: normal, tiny, big, fixed-width, and the font of group titles. | The screen's font. | Which of the user's fonts a special object uses, such as the fixed-width font for a hex view. |
| Space between objects in a group, and around the edge of a window. | 6 pixels across and 3 down in a group; 4 at the sides and 3 at the top and bottom of a window. | Its own spacing for a group that needs it, such as 0 between an editor and its scroller. |
| Frames and their inner space; the position and colour of group titles. | A frame and inner space for each kind of object. | Which groups have a frame and a title. |
| | | The grouping, the order, which controls stretch, the size of the window when it first opens. |

![Zune's preferences, Groups page: Title (position, colour, font), Spacing (Horizontal 9, Vertical 9)](images/prefs-groups.png)

*Zune's preferences, Groups page. The spacing set here applies to the
groups of programs that do not set their own.*

The user sets these in **Prefs/Zune**. By default, use them: a program
that sets its own fonts or spacing throughout looks different from the
rest of the system and can ignore a user who needs larger text. Where a
program has a reason for a font or spacing of its own, such as the text
of a document, keep it to the objects that need it, and check the window
with other settings of the user, such as a larger font.

## Implementation

| Zune | Your program |
|---|---|
| Places the objects of a group in a row, a column or a grid, and spaces them by the user's settings. | Chooses the groups and the order of the objects in them. |
| Gives extra space to objects by their weight; keeps objects with weight 0 at their smallest size. | Gives weight 0 to buttons that should not grow; uses a flexible space to push objects apart. |
| Sizes text, labels and fields from the user's fonts. | Gives a field a width as text (`MUIA_FixWidthTxt`) when its content has a known length. |
| Computes the smallest window from its contents; grows the window when a hidden group is shown. | Hides and shows optional groups (`MUIA_ShowMe`). |
| Draws frames and titles as the user has set them. | Chooses which groups get a frame and a title, or a titled bar. |

The calls behind the window on this page:

```c
/* A framed group with a title, and a column of labels beside its fields */
Child, VGroup, GroupFrameT("Size"),
    Child, ColGroup(2),
        Child, Label2("Width"),    /* Label2: beside a text field */
        Child, HGroup,
            Child, width = StringObject, StringFrame,
                MUIA_String_Accept, "0123456789",
                MUIA_FixWidthTxt, "00000",     /* as wide as five digits */
                End,
            Child, LLabel2("pixels"),
            Child, HSpace(0),
            End,
        Child, Label1(""),          /* empty label cell beside a checkbox */
        Child, HGroup,
            Child, keep = MUI_MakeObject(MUIO_Checkmark, "Keep _proportions"),
            Child, LLabel1("Keep _proportions"),
            Child, HSpace(0),
            End,
        End,
    End,

/* A titled bar instead of a frame */
Child, MUI_MakeObject(MUIO_BarTitle, "Size"),

/* Buttons at their own width: Export at the left, Cancel at the right */
Child, HGroup,
    Child, HGroup, MUIA_HorizWeight, 0, Child, export = SimpleButton("_Export"), End,
    Child, HSpace(0),
    Child, HGroup, MUIA_HorizWeight, 0, Child, cancel = SimpleButton("_Cancel"), End,
    End,

/* An optional group, shown by a checkbox */
Child, meta = VGroup, GroupFrameT("Metadata"), MUIA_ShowMe, FALSE, ... End,
DoMethod(show, MUIM_Notify, MUIA_Selected, MUIV_EveryTime,
         meta, 3, MUIM_Set, MUIA_ShowMe, MUIV_TriggerValue);
```

For one label width across groups, make each label a Text object with the
width of the longest label (`MUIA_FixWidthTxt`); `field_label()` in the
example program shows how. Groups, columns, weights and spacers are
described in [Groups and layout](../catalogue/groups-and-layout.md).

## Known limitations

| What happens | Effect | What to do |
|---|---|---|
| A text display is at least as wide as the text it shows when the window opens. | A long value can make the window wider than the rest needs. | For text that changes, create the display with `MUIA_Text_SetMin, FALSE` and let it stretch with the window. |

## References

- [Amiga User Interface Style Guide](https://amigaos.exec.pl/amiga_user_interface_style_guide/index.html)
  (Commodore, 1991): "Application gadgets" (grouping gadgets according to
  function), "Basics of the GUI", sections "Fonts" and
  "Internationalization" (the user's fonts, longer text in other
  languages).
- MUI 3.8 developer documentation: `MUI_Group.doc` (spacing set by the
  program only "if you have a good reason"), in the
  [MUI 3.8 developer archive](https://aminet.net/package/dev/mui/mui38dev).

## Example program

[Download `layout.c`](../demos/layout.c). It opens the Export picture
window shown on this page. Export does not write a file; it only reports
the chosen settings.

```text
layout [PROBLEM] [NOFRAMES] [ALIGN] [GERMAN] [SMALL|WIDE] [LOG <file>]
  PROBLEM   the same settings without groups or a label column
  NOFRAMES  titled bars instead of frames
  ALIGN     one label width for all groups
  GERMAN    German labels
  SMALL     open at the smallest size; WIDE: wider than needed
```

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o layout layout.c
```

`<SDK>` is the ABIv11 SDK, or the Developer directory of a mainline build.

## Tested on

ABIv11 2026.09 x86_64 and mainline AROS x86_64 (nightly of 2026-09-23), on
2026-10-27: every option of the example program and the Metadata group
shown, with default Zune settings. Arial 16 as the normal font with the
largest group spacing, set in Zune's preferences, was checked with this
example program on ABIv11, and on mainline with its previous version, which
had shortcut letters on the field labels. The spacing defaults, the effect
of a program's own spacing and the smallest width of a text display were
read in the Zune source at mainline `827810f5f1`.
