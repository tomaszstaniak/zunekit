---
type: reference
updated: 2026-10-25
title: Catalogue
groups:
  - id: windows
    title: Windows and structure
    description: Windows, groups, tabs and menus.
  - id: text
    title: Text and images
    description: Labels, text and images.
  - id: actions
    title: Actions and choices
    description: Buttons, checkboxes and selection controls.
  - id: values
    title: Entering values
    description: Text fields, numbers, colours and file choosers.
  - id: data
    title: Lists, tables and files
    description: Lists, tables, trees and file drops.
  - id: feedback
    title: Status and progress
    description: Progress bars, level meters and status displays.
  - id: program
    title: Program windows
    description: About and preferences windows.
  - id: other
    title: Other classes
elements:
  - { name: Window, group: windows, classes: "Window, Application (M)" }
  - { name: Groups and layout, group: windows, classes: "Group, Virtgroup, Balance (M); Flexgroup (Z, mainline only)" }
  - { name: Scrolling, group: windows, classes: "Scrollgroup, Scrollbar, Prop (M)" }
  - { name: Collapsible panel, group: windows, classes: "Panel, Panelgroup (M)" }
  - { name: Tabs, group: windows, classes: "Register, Title (M)" }
  - { name: Separator and spacer, group: windows, classes: "Rectangle (M)" }
  - { name: Menus, group: windows, classes: "Menustrip, Menu, Menuitem (M)" }
  - { name: Label and static text, group: text, classes: "Text (M)" }
  - { name: Multi-line text, group: text, classes: "Floattext (M); NFloattext (Z)" }
  - { name: Image, group: text, classes: "Image, Bitmap, Bodychunk, Dtpic, Pixmap, Chunkyimage (M); Iconimage, Rawimage (Z); zk_icon (K)" }
  - { name: Button, group: actions, classes: "Text with button macros (M)" }
  - { name: Checkbox, group: actions, classes: "Image with checkmark macros (M)" }
  - { name: Radio buttons, group: actions, classes: "Radio (M)" }
  - { name: Cycle (choice of one), group: actions, classes: "Cycle (M)" }
  - { name: Switch, group: actions, classes: "SlideSwitch (Z, mainline only)" }
  - { name: Text fields, group: values, classes: "String (M); BetterString (Z)" }
  - { name: Number choice, group: values, classes: "Numeric, Numericbutton, Slider, Knob (M); Stepper (Z, mainline only)" }
  - { name: Pop-up choosers, group: values, classes: "Popstring, Popobject, Poplist, Popasl, Popscreen (M)" }
  - { name: Text editor, group: values, classes: "TextEditor (Z)" }
  - { name: "Colour, pen and frame pickers", group: values, classes: "Colorfield, Coloradjust, Palette, Penadjust, Pendisplay, Poppen, Popframe, Popimage, Frameadjust, Framedisplay, Imageadjust, Imagedisplay (M)" }
  - { name: List, group: data, classes: "List, Listview (M)" }
  - { name: Table, group: data, classes: "NList, NListview (Z); zk_table (K)" }
  - { name: Tree, group: data, classes: "Listtree, NListtree (Z)" }
  - { name: File and drawer lists, group: data, classes: "Dirlist, Volumelist (M)" }
  - { name: Drop area, group: data, classes: "zk_drop (K)" }
  - { name: Progress, group: feedback, classes: "Gauge (M); Busy (Z)" }
  - { name: Scale, group: feedback, classes: "Scale (M)" }
  - { name: Level meter, group: feedback, classes: "Levelmeter (M)" }
  - { name: Status lamp, group: feedback, classes: "Lamp (Z)" }
  - { name: Duration, group: feedback, classes: "Duration (Z, mainline only)" }
  - { name: Waveform, group: feedback, classes: "Waveform (Z, mainline only)" }
  - { name: About and preferences windows, group: program, classes: "Aboutmui, Settingsgroup, Mccprefs (M); Aboutbox, Aboutwindow, Prefseditor, Prefswindow, Systemprefswindow (Z)" }
  - { name: Other Zune classes, group: other, classes: "Crawling (M); Calendar, Clock, Graph, QRCode, Calltips, Loginwindow (Z)" }
not_visible: "Not visible on their own, recorded for completeness: Notify, Family, Dataspace, Semaphore, Process, Configdata, Settings, Boopsi (M)."
---

# Catalogue

The elements of Zune, grouped by what they are for. Open an element to see
when to use it, how it behaves and how to build it. Elements marked "Listed
only" have no page yet; they show the Zune classes behind them.

Where a class comes from:

- **M**: built into muimaster.library, so every Zune program has it;
- **Z**: a separate Zune class shipped with AROS (in `SYS:Classes/Zune/`),
  installed as its own file;
- **K**: a zunekit component, compiled into the program that uses it.

## Elements

<ZuneCatalogue />

## For contributors

### Page template

[Progress](progress.md) is the model. A page answers the reader's questions
in this order; leave a section out only when it does not apply.

1. **Introduction**: what the element is for, in two or three sentences, and
   a screenshot of it in a real window.
2. **What you can choose**: the classes or variants, each with a screenshot
   and what it tells the user. Include the options without the element.
3. **When to use which**: real tasks and the element that fits each.
4. **How to use it**: the parts of a good layout, the states (working,
   stopped, done, failed, disabled), what Zune does and what the program must
   do, and rules for layout, size and text.
5. **Examples**: a demonstration program and what it shows. Say plainly what
   it only simulates.
6. **Zune, MUI 3.8 and MUI 5**: differences that matter for using the
   element. Name built-in classes, separate MCCs and their versions. Give the
   source of every difference; mark what is not verified.
7. **For developers**: classes, headers, the main attributes, a minimal
   example that builds, and the demonstration to download.
8. **Limits and development**: the current behaviour, its effect on a program
   or a user, what to do now, and how it was found. Then prepared fixes (say
   that they are not released) and possible improvements (not plans).
9. **Background**: what the Amiga style guide and the MUI documentation say,
   briefly, with links.
10. **Tested on**: the systems and versions the screenshots and tested
    behaviour come from.

Write for designers first. Show a system or library version only where it
decides whether something is available, how far a bug reaches, or how two
systems differ. Test logs, measurements and machine details belong in the
project's technical notes, not on the page. In tables of limits, mark how a
fact was found: `*runtime*` (seen running), `*source*` (read in the code) or
`*to check*` (not confirmed).

### Adding a page

1. Create `catalogue/<name>.md` and start it with metadata:

   ```yaml
   ---
   title: Progress            # the element's name in the list above
   group: feedback            # one of the groups above
   status: draft              # draft, or reviewed after review
   classes: Gauge (M); Busy (Z)
   summary: One line for the catalogue.
   updated: 2026-10-25
   ---
   ```

2. Put screenshots in `catalogue/images/`, as PNG files at the size they were
   captured. An animation made of real frames is `<name>-anim.png`, with its
   frames as `<name>-a.png`, `<name>-b.png`; readers who ask for reduced
   motion see the first frame.
3. Write the sections.

The page then appears in this list and in the site's navigation. A title that
matches an element above replaces that entry.
