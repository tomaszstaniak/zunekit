---
type: reference
updated: 2026-12-10
title: Groups and layout
group: windows
status: draft
classes: Group, Virtgroup, Balance (M); Flexgroup (Z, mainline only)
summary: Arrange objects in rows, columns and grids, and share the window's space between them.
---

# Groups and layout

Every Zune window is built from groups. A group places its objects in a
row, a column or a grid, spaces them by the user's settings, and shares
the space of the window between them. A group can have a frame and a
title. Groups nest: a window is usually a column of groups, each a row or
a grid of controls.

![An Export picture window: three framed groups with titles, each a grid of labels and fields, above a row with Export and Cancel](../guidelines/images/layout-export.png)

*One window, four groups: Format, Size and Destination are two-column
grids; the buttons are a row.*

There is one class, **Group**. HGroup, VGroup, ColGroup and the others
below are macros that create a Group with a different arrangement.

## What you can choose

### Row or column

A **vertical group** (VGroup) places its objects one under the other; a
**horizontal group** (HGroup) places them side by side. Most windows are a
vertical group of horizontal rows and other groups.

### Grid

A **column group** (ColGroup) places its objects in a grid with a given
number of columns, filling the grid row by row. Every cell of a column has
the same width, so a two-column group gives a column of labels and a
column of fields. A **row group** (RowGroup) does the same with a given
number of rows, filling the grid column by column.

### Pages

A **page group** shows one of its objects at a time and is as large as
the largest. Use it to swap one object for another in the same place, such
as a Stop button that becomes Close when the work ends (see
[Buttons and actions](../guidelines/buttons-and-actions.md#cancel-stop-and-close)).
The window does not change size when the page changes.

### Frame and title

Any group can have a frame, with a title in its top edge. A titled bar,
a horizontal line with a title, separates groups without framing them.

![The same settings separated by titled bars instead of frames](../guidelines/images/layout-noframes.png)

*Titled bars instead of frames.*

### Related elements

- **Scrollgroup** with a **Virtgroup** inside: a group larger than its
  space, with scroll bars. Use it for content that can be longer than the
  window, such as a long list of settings. The Scrolling page is planned.
- **Balance**: a bar between two objects of a group that the user drags to
  share the space between them, as between a drawer list and a file list.
- **Register**: a page group with a tab for each page. See
  [Tabs](tabs.md).
- **Flexgroup**: a group that places objects in one row or column, with a
  choice of gap, justification and alignment. It can wrap: objects that
  do not fit in the row move to the next line. It is a separate class in
  mainline AROS only. See [Wrapping rows](#wrapping-rows).

## When to use which

| You need | Use |
|---|---|
| Controls one under the other | Vertical group |
| A button row, or a field with a unit after it | Horizontal group |
| Labels beside fields, lined up | Column group with two columns |
| A grid of equal cells, such as a set of colour buttons | Column group, with the same size for all |
| A row of small objects whose number or width varies, such as filter buttons or tags | Flexgroup with wrapping |
| One of several objects in one place | Page group |
| Several pages of settings with tabs | Register |
| Content longer than the window | Scrollgroup |
| Two areas whose share the user chooses | Group with a Balance between them |

## Sizing and weights

Each object has a smallest, a usual and a largest size, computed from its
content and the user's fonts. A group is at least as large as the
smallest sizes of its objects plus the spacing between them; the window is
at least as large as its outer group. When the window is larger, the
group gives the extra space to its objects by their **weight**.

- **Weight** is 100 for every object unless the program sets another.
  Objects share extra space in proportion to their weights. An object with
  weight 0 stays at its smallest size.
- **A flexible space** (`HSpace(0)`, `VSpace(0)`, `HVSpace`) is an empty
  object with weight 100. Put it where extra space should go: between
  Export and Cancel it pushes them to the two edges.
- **A fixed size** stops an object from growing. Give it as text
  (`MUIA_FixWidthTxt`, `MUIA_FixHeightTxt`) so that it follows the font;
  a size in pixels does not.
- **The same size** for all objects of a group (`MUIA_Group_SameSize`,
  `SameWidth`, `SameHeight`) makes a row of buttons equally wide.
- **In a column group**, a column is at least as wide as its widest
  object. A column of labels stays at the width of the longest label, and
  the column of fields takes the extra width. Each column group sizes its
  own columns, so the fields of two framed groups can start at different
  places. [Layout and grouping](../guidelines/layout-and-grouping.md#alignment)
  describes when one label width for the whole window helps.

| Weights left as they are | Buttons with weight 0 |
|---|---|
| ![A wide window without groups: Export, the space between and Cancel each take a third of the width](../guidelines/images/layout-problem-wide.png) | ![A wide window with groups: fields and the slider take the width; the buttons keep their size at the two edges](../guidelines/images/layout-export-wide.png) |
| Export, the flexible space and Cancel each have weight 100, so each gets a third of the width. | The buttons have weight 0, so the flexible space takes all the extra width. |

On the other axis, an object smaller than its row or column is centred in
it.

## Spacing

The space between the objects of a group comes from the user's Zune
settings: 6 pixels across and 3 down unless the user changes it. A
program can set a group's spacing (`MUIA_Group_Spacing`,
`HorizSpacing`, `VertSpacing`); that value then replaces the user's setting
for that group. Set it where the group needs it, such as spacing 0
between objects that form one control, like a text editor and its
scroller. Elsewhere the user's setting is usually right. See [Layout and grouping](../guidelines/layout-and-grouping.md#spacing).

## Dynamic layout

![The Export picture window with a Metadata group shown: the window is taller](../guidelines/images/layout-export-metadata.png)

*A group hidden at first and shown by a checkbox. The window grew to make
room.*

- **Hide and show** an object with `MUIA_ShowMe`. The group lays itself
  out again without it; if the window is now too small, it grows.
- **Hide whole rows of a column group**, not a single cell: keep the
  optional rows in a separate group, as the Metadata group does (see
  [Known limitations](#known-limitations)).
- **Add or remove objects** in a window that is open between
  `MUIM_Group_InitChange` and `MUIM_Group_ExitChange`. The group is laid
  out again at ExitChange.
- **Replace an object with another in the same place** with a page group
  rather than by removing and adding: the window keeps its size.

## Wrapping rows

An ordinary horizontal group keeps all its objects in one row, so the
window cannot be narrower than the row. A Flexgroup with wrapping moves
the objects that do not fit to the next line, and takes them back when
the window grows.

![A Find pictures window, wide: nine filter buttons in one row](images/flexwrap-wide.png)

*Nine filter buttons in a wrapping row. The window is wide enough for
all of them.*

![The same window, narrower: the buttons stand in three lines](images/flexwrap-narrow.png)

*The same row in a narrower window: three lines.*

- Use it for objects that are alike and need no columns: filter
  buttons, tags, a toolbar. For labels beside fields use a column
  group, which keeps its columns.
- Give each object the weight 0 so it keeps its natural width. With a
  weight, the objects of a line share the room that is left, and the
  same button has a different width on each line.
- Each line starts at the left by default. It can also be centred, or
  spread over the width.
- The group gets taller as lines are added. Leave it room to grow: put
  a flexible space under it, or put it in a Scrollgroup when it can
  hold many objects.
- Without wrapping, the same group does not let the window get narrower
  than the row.

[Download `flexwrap.c`](../demos/flexwrap.c), the Find pictures window.
`NOWRAP` shows the row without wrapping and `CENTER` centres each line.

## For developers

### Classes and macros

| Name | Is | Creates |
|---|---|---|
| `Group` | Class, `MUIC_Group` | The class of every group below. |
| `GroupObject` | Macro | `MUI_NewObject(MUIC_Group, ...)`: a group, vertical unless `MUIA_Group_Horiz` is TRUE. |
| `VGroup`, `HGroup` | Macros | A vertical or horizontal Group. |
| `ColGroup(n)`, `RowGroup(n)` | Macros | A Group with `MUIA_Group_Columns` or `MUIA_Group_Rows` set to n. |
| `PageGroup` | Macro | A Group with `MUIA_Group_PageMode`. |
| `GroupFrameT(title)` | Macro (tags) | A group frame, its title and the group background. |
| `HSpace(n)`, `VSpace(n)`, `HVSpace` | Macros | A Rectangle: n pixels, or flexible when n is 0; `HVSpace` is flexible both ways. |
| `HCenter(obj)`, `VCenter(obj)` | Macros | A Group with spacing 0: space, the object, space. |
| `MUI_MakeObject(MUIO_BarTitle, title)` | Function | A Rectangle drawn as a line with a title. |
| `Label1`, `Label2`, `LLabel1`, ... | Macros | A Text label. Label1 lines up with a button, checkbox or cycle, Label2 with a text field; the L forms align left. |
| `Child`, `End` | Macros | The tag that adds an object, and the end of the tag list. |

The macros are in `<libraries/mui.h>`.

### Main attributes

- `MUIA_Group_Horiz` (at creation), `MUIA_Group_Columns`,
  `MUIA_Group_Rows`: the arrangement.
- `MUIA_Group_SameSize`, `SameWidth`, `SameHeight` (at creation): equal
  sizes.
- `MUIA_Group_Spacing`, `HorizSpacing`, `VertSpacing`: the program's own
  spacing, replacing the user's.
- `MUIA_Group_PageMode` (at creation), `MUIA_Group_ActivePage`: pages.
- `MUIA_Weight` (at creation), `MUIA_HorizWeight`, `MUIA_VertWeight` (on
  any object): its share of extra space.
- `MUIA_FixWidthTxt`, `MUIA_FixHeightTxt`, `MUIA_FixWidth`,
  `MUIA_FixHeight`, `MUIA_MaxWidth`, `MUIA_MaxHeight` (on any object):
  fixed or largest sizes.
- `MUIA_ShowMe` (on any object): show or hide it.

### Minimal example

```c
#include <libraries/mui.h>

WindowContents, VGroup,
    Child, VGroup, GroupFrameT("Size"),
        Child, ColGroup(2),
            Child, Label2("Width"),  Child, width = StringObject, StringFrame,
                MUIA_FixWidthTxt, "00000", End,
            Child, Label2("Height"), Child, height = StringObject, StringFrame,
                MUIA_FixWidthTxt, "00000", End,
            End,
        End,
    Child, HGroup,
        Child, HGroup, MUIA_HorizWeight, 0, Child, export_btn = SimpleButton("_Export"), End,
        Child, HSpace(0),
        Child, HGroup, MUIA_HorizWeight, 0, Child, cancel = SimpleButton("_Cancel"), End,
        End,
    End,

/* Add an object to an open window */
DoMethod(group, MUIM_Group_InitChange);
DoMethod(group, OM_ADDMEMBER, obj);
DoMethod(group, MUIM_Group_ExitChange);
```

These fragments build without warnings for mainline AROS and ABIv11. The
demonstration runs the same calls.

### Flexgroup

```c
#include <zune/flexgroup.h>

Child, FlexgroupObject,
    MUIA_Flexgroup_Direction, MUIV_Flexgroup_Direction_Row,
    MUIA_Flexgroup_Wrap, TRUE,
    MUIA_Flexgroup_Gap, 4,
    MUIA_Flexgroup_Align, MUIV_Flexgroup_Align_Start,
    Child, tag1,                /* each with MUIA_HorizWeight, 0 */
    Child, tag2,
End,
```

| Attribute | Use |
|---|---|
| `MUIA_Flexgroup_Direction` | `MUIV_Flexgroup_Direction_Row` or `_Column`. |
| `MUIA_Flexgroup_Wrap` | TRUE moves objects that do not fit to the next line. |
| `MUIA_Flexgroup_Gap` | The space between objects and between lines, in pixels. |
| `MUIA_Flexgroup_Justify` | Where the objects of a line go: `_Start`, `_End`, `_Center`, `_SpaceBetween`, `_SpaceAround`, `_SpaceEvenly`. |
| `MUIA_Flexgroup_Align` | Across the line: `_Stretch`, `_Start`, `_End`, `_Center`. |
| `MUIA_HorizWeight` on a child | 0 keeps the natural width in a row; `MUIA_VertWeight` does the same in a column. |

Set `MUIA_Group_Virtual` on a wrapping Flexgroup that goes into a
Scrollgroup. The class file is `SYS:Classes/Zune/Flexgroup.mcc`;
wrapping exists since 2026-11-19.

### Demonstration

[Download `layout.c`](../demos/layout.c), the Export picture window used on
this page and on [Layout and grouping](../guidelines/layout-and-grouping.md).
Its options show the same settings without groups (`PROBLEM`), with titled
bars instead of frames (`NOFRAMES`), with one label width for all groups
(`ALIGN`), in German (`GERMAN`), and at the smallest or a larger size
(`SMALL`, `WIDE`). Export only reports the settings.

```sh
x86_64-aros-gcc --sysroot <SDK> -O2 -Wall -Wno-pointer-sign -o layout layout.c
```

## Zune and MUI

Zune's Group follows MUI's, and MUI programs use the same macros and
attributes. Differences that matter when you build a layout:

- MUI 5 can align a smaller object to one side of its space
  (`MUIA_Group_HorizCenter`, `MUIA_Group_VertCenter`). Zune always
  centres it; put the object in a group with a flexible space to push it
  to one side.
- MUI 5 puts a window that does not fit on the screen into a scrollable
  area. Zune does not; use a Scrollgroup for content that can grow.
- MUI 5 can move one object to another position in its group
  (`MUIM_Group_MoveMember`). Zune has `MUIM_Group_Sort`, which puts all the
  objects in a new order, between InitChange and ExitChange.
- Flexgroup exists in mainline AROS only, as a separate class. MUI 5
  ships LayGroup.mcc for objects that are laid out in a space of
  varying width; Zune does not have LayGroup.

Sources: the MUI 3.8 developer archive and the MUI 5.0 release (autodocs,
ChangeLog), linked under [Sources](../sources.md). MUI itself was not run.

## Known limitations

| What happens | Effect | What to do | Checked |
|---|---|---|---|
| A hidden object still counts in a column group's grid. | The objects after it move one cell on. | Hide whole rows, each in its own group. | *source* |
| A column group whose number of objects is not a multiple of its columns is laid out as one row. | The grid collapses. | Fill every cell. In a label column, use `Label1("")` for an empty cell: an empty `HSpace(0)` there takes a share of the width and widens the column. | *source* |
| When content is hidden, the window keeps its size; it shrinks only if the remaining content cannot fill it. | The window can stay larger than its content after a group is hidden. | Expect it; the user can make the window smaller with its size gadget. Use a page group where the space should not change. | *source* |

## Tested on

ABIv11 2026.09 x86_64 and mainline AROS x86_64 (nightly of 2026-09-23), on
2026-10-27, with the demonstration: every option and the Metadata group
shown, with default Zune settings. A larger font and group spacing set in
Zune's preferences were checked with this demonstration on ABIv11, and on
mainline with its previous version, which had shortcut letters on the field
labels. Weights, column sizes and the rules for hidden
objects were read in the Zune source at mainline `827810f5f1`.

Wrapping rows: mainline AROS x86_64 (nightly of 2026-12-08), on
2026-12-10, with `flexwrap.c` and default Zune settings: the window
made narrower with and without wrapping, and the toggle buttons.
