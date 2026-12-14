---
type: reference
updated: 2026-10-25
title: Sources
---

# Sources

Reference documentation for Zune and MUI, the Amiga interface guidelines,
and examples from other platforms.

Links checked on 25 October 2026 unless noted otherwise.

## Amiga heritage

### Amiga User Interface Style Guide (Commodore, 1991)

The original Amiga human interface guidelines, written for AmigaOS 2.0.
Chapters: basics, screens, windows and requesters, gadgets, menus, Workbench,
the Shell, ARexx, the keyboard, data sharing, preferences.

| Copy | Link | Notes |
|---|---|---|
| AmigaOS Documentation Wiki | <https://wiki.amigaos.net/wiki/User_Interface_Style_Guide> | One page per chapter (`UI_Style_Guide_Gadgets` and so on). Being updated for AmigaOS 4, so not the 1991 text. © Hyperion Entertainment and contributors. |
| HTML conversion of the 1991 text | <https://amigaos.exec.pl/amiga_user_interface_style_guide/index.html> | The original wording, one page per chapter. © 1991 Commodore Electronics Ltd. |
| Scan, Internet Archive | <https://archive.org/details/amiga-user-interface-style-guide> | Page-faithful PDF of the printed book. No licence stated. |

When the guide cites the style guide, it cites the 1991 text and says so.

### ROM Kernel Reference Manuals

The technical side of the same rules. The AmigaOS Documentation Wiki carries
the updated RKRM text.

- Intuition: [Screens](https://wiki.amigaos.net/wiki/Intuition_Screens),
  [Windows](https://wiki.amigaos.net/wiki/Intuition_Windows),
  [Gadgets](https://wiki.amigaos.net/wiki/Intuition_Gadgets),
  [Menus](https://wiki.amigaos.net/wiki/Intuition_Menus)
- [GadTools Library](https://wiki.amigaos.net/wiki/GadTools_Library)
- [BOOPSI: Object Oriented Intuition](https://wiki.amigaos.net/wiki/BOOPSI_-_Object_Oriented_Intuition)
  and the [BOOPSI class reference](https://wiki.amigaos.net/wiki/BOOPSI_Class_Reference)
- [Developer standards](https://wiki.amigaos.net/wiki/DeveloperDoc:Standards)
- [Autodocs](https://wiki.amigaos.net/wiki/Autodocs:Main)
- [ReAction](https://wiki.amigaos.net/wiki/ReAction), the AmigaOS 4 toolkit:
  a class list, no style rules.

### MUI (Magic User Interface)

- **MUI 3.8 developer archive** (Stefan Stuntz, 1997):
  <https://aminet.net/package/dev/mui/mui38dev>. Autodocs for every class and
  for muimaster.library, `libraries/mui.h`, examples, `MUIdev.guide` and a
  Policies file. `MUIdev.guide` and the Policies are the nearest thing to a MUI
  style guide; we have not found a separate one. Its ReadMe allows the
  complete, unmodified archive to be redistributed, not sold; the guide
  links to it and quotes it briefly.
- **MUI 4 and 5** documentation and releases:
  <https://github.com/amiga-mui/muidev>, with developer pages in its
  [wiki](https://github.com/amiga-mui/muidev/wiki).
  The Progress page compares with the
  [MUI 5.0-20210831 release](https://github.com/amiga-mui/muidev/releases/tag/MUI-5.0-20210831):
  its autodocs (`SDK/MUI/Autodocs`) and its ChangeLog.
- **MCC classes** maintained by the amiga-mui group, also shipped with AROS:
  [NList and NListtree](https://github.com/amiga-mui/nlist),
  [TextEditor](https://github.com/amiga-mui/texteditor),
  [BetterString](https://github.com/amiga-mui/betterstring),
  [TheBar](https://github.com/amiga-mui/thebar).
- **Third-party MCCs** on Aminet: <https://aminet.net/dev/mui/>. Among them
  the original [Busy.mcc 2.4](https://aminet.net/package/dev/mui/MCC_Busy2_4)
  by Klaus Melchior, which Zune's Busy class follows (freely distributable
  in its original form, per its documentation).
- SASG, the company behind MUI: <http://www.sasg.com/> (content not reviewed).

### Zune and AROS

- **Zune source**, mainline:
  <https://github.com/aros-development-team/AROS/tree/master/workbench/libs/muimaster>
  (standard classes in `classes/`) and `workbench/classes/zune` for the
  additional classes (NList, TextEditor, Busy and others).
- **Zune Application Development Manual**:
  <https://developers.aros.org/documentation/zune-dev/zune-application-development.html>
  (to check: did not load from here on 2026-10-25). The older copy at
  `aros.sourceforge.io/documentation/developers/zune-dev` now returns 404; a
  [Wayback Machine copy](https://web.archive.org/web/20241229070950/https://aros.sourceforge.io/documentation/developers/zune-dev/)
  exists. The manual describes itself as unfinished.
- **Wikibooks**: [Aros/Developer/Zune](https://en.wikibooks.org/wiki/Aros/Developer/Zune),
  with [examples](https://en.wikibooks.org/wiki/Aros/Developer/Zune/Examples)
  and [custom classes](https://en.wikibooks.org/wiki/Aros/Developer/Zune/CustomClasses).
  Community-written, CC BY-SA.
- The old AROS developer site also listed a "UI style guide". We have not
  found a working copy yet (to check).

### Related systems of the same era

- **Haiku Human Interface Guidelines** (2006): <https://www.haiku-os.org/docs/HIG/>.
  Guidelines for desktop applications on Haiku.
- **RISC OS Style Guide**: <https://www.riscosopen.org/wiki/documentation/show/Style%20Guide>
  (page title confirmed, content not reviewed).
- **IBM Common User Access** (CUA, 1989 to 1991) shaped the Amiga style guide
  and early Windows and OS/2. No verified online copy yet; see
  [EDM2's CUA page](https://www.edm2.com/index.php/CUA) (not reviewed).

## Other platforms' guidelines

Further reading on component design, layout, keyboard interaction and accessibility.

| Guideline | Link | Useful for |
|---|---|---|
| GNOME HIG | <https://developer.gnome.org/hig/> | Component selection and usage. |
| libadwaita reference | <https://gnome.pages.gitlab.gnome.org/libadwaita/doc/main/> | Widget pages with screenshots. |
| KDE HIG | <https://develop.kde.org/hig/> | Desktop density, forms, keyboard rules; split into components, patterns and style. |
| Apple HIG | <https://developer.apple.com/design/human-interface-guidelines/> | Foundations plus one page per component; platform conventions. |
| Windows app design | <https://learn.microsoft.com/en-us/windows/apps/design/> | Keyboard, focus and layout guidance for desktop programs. |
| Microsoft Fluent 2 | <https://fluent2.microsoft.design/> | Component specs: anatomy, states, accessibility. |
| WinUI Gallery | <https://github.com/microsoft/WinUI-Gallery> | Interactive controls with source examples. |
| IBM Carbon | <https://www.carbondesignsystem.com/> | Dense, data-heavy components; each page has usage, style, code and accessibility. |
| Material 3 | <https://m3.material.io/components> | Component anatomy and state specs. Less suited to dense desktop use. |
| elementary OS HIG | <https://docs.elementary.io/hig> | A short desktop guide. |
| Qt Widget Gallery | <https://doc.qt.io/qt-6/gallery.html> | Each widget shown in each platform style. |
| W3C ARIA Authoring Practices | <https://www.w3.org/WAI/ARIA/apg/> | Keyboard behaviour written down per widget pattern. |
| W3C accessibility fundamentals | <https://www.w3.org/WAI/fundamentals/> | Basics of accessible design. |
