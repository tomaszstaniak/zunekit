---
type: guide
---

# Development

zunekit is a set of Zune components compiled into each program that uses them; there is no shared library to install. A program compiles the component files from `src/` together with its own sources, at a pinned revision of this repository. The interfaces and the files each component needs are listed in [Usage](usage.md).

## Setup

Copy `local.env.example` to `local.env` and set the toolchain and SDK for each target you build:

| Target | Variables |
|---|---|
| AROS x86_64 ABIv1 (mainline) | `ZUNEKIT_TOOLCHAIN_V1` (directory with `x86_64-aros-gcc`), `ZUNEKIT_SDK_V1` |
| AROS x86_64 ABIv11 | `ZUNEKIT_TOOLCHAIN_ABIV11`, `ZUNEKIT_SDK_ABIV11` |
| AROS Raspberry Pi AArch64 ABIv1 | `ZUNEKIT_CC_PI` (the `aarch64-aros-clang` compiler), `ZUNEKIT_SDK_PI` |

An SDK root is the directory that contains `include/` and `lib/`. `scripts/env.sh`, sourced by every script, loads `local.env` without overriding variables that are already set and resolves relative paths from the repository root. `AROS_CC` and `AROS_SDK` override the compiler and SDK of `build-tests.sh` for one run.

## Test programs

Each script builds into `build/<target>/` and fails when a program has unresolved symbols.

```sh
scripts/build-tests.sh v1|v11|pi     # zk-toolbar-test, zk-imageview-test, zk-dragout-test,
                                     # zk-present-probe, zk-glarea-test, zk-table-test
scripts/build-linktext.sh v1|v11     # zk-linktext-test, zk-utf8demo, zk-editdemo, zk-listdemo
scripts/build-abiv11.sh              # zk-table-test, zk-steps-test, zk-drop-test (ABIv11)
```

`build-tests.sh` compiles with warnings as errors. `zk-glarea-test` is built only when the SDK has `libGL.a`; the Raspberry Pi SDK does not. `build-linktext.sh` first builds the shared text layer (`zk_text`, utf8proc, HarfBuzz) as `libzktext.a` with `scripts/build-textlib.sh`; programs using Linktext's UTF-8 mode or `zk_edit` link it with `-lfreetype2 -lm`. With `TEST=1` the Linktext build can fail allocations on request.

Some test programs take arguments:

- `zk-table-test [rows] [LOG file]` opens a window with a table. The line under it, and the log file when given, show what the table reported (selection, Amiga+A, drag start and end).
- `zk-steps-test [LOG file] [HIDE|DISABLE]` opens a window with a step slider (2, 3 or 4 steps, chosen with the cycle gadget above it) and a disabled one. The line under them and the log show each value the slider reported; the log also records every press (pointer x, tick centres, step). With HIDE or DISABLE the slider is hidden or disabled the first time it reports step 0, while a drag may still hold the button; Restore brings it back.
- `zk-drop-test [ICON name] [LOG file]` opens an AppWindow with an icon (by default its own, `PROGDIR:zk-drop-test`) and a drop area. The names of files dropped on the window appear in the area's second line and, with LOG, in the file; "Busy" swaps the area's lines and back.

## Host tests

```sh
scripts/test-host.sh
```

Builds and runs the tests of the components' portable logic (image view, list, glass, resampling, JSON, widget snapshots, HTTPS, Linktext, text layout, editing) on the host with AddressSanitizer and UBSan. It needs a C and C++ compiler, FreeType (`pkg-config freetype2`) and libcurl. The colour emoji checks of `zk_text` run when `ZUNEKIT_COLOR_FONT` (and optionally `ZUNEKIT_MONO_EMOJI_FONT`) name font files in `local.env`; otherwise they are skipped.

## Zune UI Guide

Run the following commands from the repository root with Node.js 22 and npm.

```sh
cd site
npm ci
npm run dev
```

VitePress reads the Markdown files in `docs/zune-ui-guide/`. Edit those files to update the guide. The catalogue and navigation use the metadata at the top of each page.

Run `GUIDE_BASE=/zunekit/ npm run build` from `site/` to reproduce the GitHub Pages build in `build/zune-ui-guide-site/`. Run `GUIDE_BASE=/zunekit/ npm run preview` to check the result locally. Changes to the guide, site or deployment workflow on `main` trigger publication.
