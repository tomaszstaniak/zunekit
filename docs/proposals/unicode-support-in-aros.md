# Unicode support in AROS — a proposal for a gradual transition

Discussion draft by coffeecat for bsek and Kalamatee, December 13, 2026

bsek, Kalamatee,

I started by looking at how to combine bsek’s `utf8-text` branch with the work I’ve done on text editing in Zune. One question kept coming up. If I can type a name into an editor, what will it take to use that same name in a window title, save the file, and open it again from the Shell?

I propose making UTF-8 the preferred encoding for new AROS text interfaces and keeping the existing 8-bit interfaces usable throughout the transition. I’d start in the order Kalamatee suggested. The first changes would build on bsek’s font and keyboard work. BetterString and TextEditor would be two early clients, alongside existing applications that call graphics directly.

## 1. Why AROS needs a common approach

In ImageOptim, the file list displayed Polish correctly while menu labels in the same window had the wrong letters. I saw the same problem in Locale preferences, where “Dostępne języki” appeared as “Dostêpne jêzyki”. The file list used FreeType directly. The menu relied on the system font.

I tried the same ISO-8859-2 text with several fonts on AROS x86_64 ABIv1, nightly 20261201. The default bitmap Arial drew the bytes as Latin-1. ISO-ArialPL from `SYS:Storage/Fonts/AmigaPL` drew the Polish letters. Barlow and Open Sans still showed Latin-1 after I set `CHARSET` to ISO-8859-2 and switched to Polish after `Avail FLUSH`. That build predates `charset.library`. The test leaves open which component retained the old mapping.

In Limpet, two builds of the same C program produced different results with the same Shell settings. On nightly 20261202, the build linked with the November 24 SDK ignored the local `LANG=C.UTF-8` setting when it called `setlocale(LC_ALL, "")`. The December 2 SDK build picked it up and wrote UTF-8. A terminal can receive output from both programs in one session.

A file requester adds another constraint. If two names both display as `?.txt` in an old font, selecting one must still open the right file. Drawing a substitute glyph is acceptable in some circumstances. Passing that substitute back to DOS can change which file the program opens.

## 2. What already exists

Kalamatee’s [charset and locale work](https://github.com/aros-development-team/AROS/commit/46b7022a) gives AROS shared conversion tables for 26 single-byte character sets, Unicode character classes and simple case mappings. Locale preferences set `ENV:CHARSET`, and the C runtime uses the active locale for multibyte conversions. This gives applications a common way to interpret legacy text when its encoding is known.

[bsek’s branch](https://github.com/bsek/AROS/tree/387a49448b0279236b3e6d5ef76a8c3877d51c2f) already lets graphics measure and draw UTF-8 through a separate font instance. It adds font ranges to `.otag`, identifies the encoding of individual keymaps and supplies `MapRawKeyUTF8()`. The existing graphics entry points keep byte counts. `TextFit()` stops at a character boundary.

In [#2156](https://github.com/aros-development-team/AROS/pull/2156) and [#2158](https://github.com/aros-development-team/AROS/pull/2158), I added opt-in UTF-8 editing to BetterString and TextEditor. `unitext.library` uses HarfBuzz to shape runs and utf8proc to find grapheme boundaries for editing. It currently forces left-to-right direction. Arabic menu labels are one reason to make shaping and bidirectional layout available beyond editors.

As of December 13, both editor PRs are open. The font build rules in [#2157](https://github.com/aros-development-team/AROS/pull/2157) and [#1918](https://github.com/aros-development-team/AROS/pull/1918) have merged. They cover DejaVu Sans and Sans Mono, Noto Sans CJK, and monochrome and color Noto Emoji. Which fonts a default installation selects is a separate decision.

## 3. Proposed system-wide principles

- Give each text interface a documented encoding. Existing callers keep their byte-oriented conventions. A program opts into UTF-8 at an interface it controls, so two applications on one screen can migrate independently.
- State what a length or offset counts. I’d keep byte counts for UTF-8 buffers and return complete characters from fitting calls. An editor needs grapheme boundaries for cursor movement and deletion. For example, a letter followed by a combining mark can take two code points and one press of Backspace.
- Convert where the encoding is known. A keymap can identify its own character set, a catalog can identify another, and a C program can choose its own locale. The desktop language alone cannot tell a reader how every buffer was encoded.
- Define what happens when conversion fails. A display can use a missing-glyph marker while retaining the original text. A save or rename operation must report a lossy conversion before it changes anything. Binary streams pass through unchanged.

## 4. How text moves through AROS

Consider a user who types `Łódź`, pastes it into a file requester and later opens the file from the Shell. Each handoff needs an answer that also works for an application using Intuition directly.

| Handoff | What the receiving code needs to know |
|---|---|
| Keyboard to application | Which keymap produced the input, how dead keys were handled and whether the result is text or a control sequence. |
| Locale catalog to UI | The encoding of the returned string and how to request a UTF-8 version while old catalog readers continue to work. |
| Application to Intuition, Zune or another toolkit | Which title, menu, gadget or requester arguments accept UTF-8, and what encoding the application gets back. |
| UI to graphics and diskfont | How to measure and draw the same text with the selected fonts, including fallback and shaped runs. |
| Clipboard to another program | Which representation contains the full text and how to decode its 8-bit copy. |
| ASL or Wanderer to DOS | How to preserve the exact name or object reference supplied by the filesystem, even if the display cannot reproduce it. |
| Shell to a command, pipe or console | What encoding applies to arguments and text streams, and how an older command participates. |
| Application to an ARexx port | Which arguments and replies carry text and how a client discovers support for UTF-8. |

For each handoff, I’d test a UTF-8 client alongside an existing 8-bit client. Both should be able to use the same desktop settings.

## 5. The first implementation steps

### Step 1. Font ranges and designed styles

I’d start with bsek’s `OT_Spec10_FontRange`. The branch tries ranges in file order and then the main face. A catch-all face with broad coverage could therefore take over much of the main face’s text.

I suggest trying the main face first for ordinary fallback, then matching ranges in file order, with a catch-all last. An explicit override could give a range priority over the main face for a deliberate substitution. Is that distinction useful for the fonts bsek has in mind?

Each record should identify the file and face index, with a scale and baseline adjustment. Compute line ascent and descent across the adjusted faces so a fallback glyph fits the line. A collection needs a face index. Variable fonts also need a decision on named instances or axis settings.

A style record could associate a file and face index with each requested combination of `FSF_` bits. Diskfont would set the designed bits in `tf_Style` and let `WeighTAMatch()` prefer a real bold or italic face. Graphics could synthesize missing styles as it does today. The same range records could later describe system fallback after the font’s own choices.

For existing 8-bit callers, I’d also check how an outline font without an explicit code page picks up the Locale setting. The Polish test raises a practical question. After a language change, when should a newly opened font use the new mapping, and what happens to instances still in use?

### Step 2. Encoding and safe drawing

Kalamatee’s example puts a UTF-8 field beside an 8-bit window title with a bitmap font selected in preferences.

| Choice | How it works in that window | Cost or risk |
|---|---|---|
| Font instance, as in bsek’s branch | The field requests a UTF-8 instance. Intuition uses an 8-bit instance for the title. | Existing calls suffice. A caller borrowing a font must check what it received, especially after bitmap fallback. |
| Explicit UTF-8 calls | The field passes UTF-8 to the new calls. Intuition keeps its existing calls. | Graphics needs matching draw, measure, extent and fit entry points. UTF-8 clients must adopt them. |
| RastPort state | Each drawing operation uses the encoding selected on the port. | Callers sharing a port must agree on initialization, save and restore, including nested drawing. |

I favor explicit calls because the caller knows the encoding before it selects a font. Changing the font can then affect glyph coverage without changing how the bytes are decoded. That choice would require changes to bsek’s UTF-8 callers. A per-object preference in Zune can work with any of the three models.

If the font carries the encoding, I’d use a dedicated tag and a documented capability check. The meaning and value of `TA_CharSet` need checking against the AmigaOS 4 SDK first. I’d keep the graphics-to-diskfont hook in a documented `TextFontExtension` mechanism and keep private tags out of `graphics/text.h`.

I propose the following guarantees for `Text()`, `TextLength()`, `TextExtent()`, `TextFit()` and their UTF-8 equivalents. They must be safe under `LockLayers()` and from `input.device`, including on a cache miss. They must never call DOS through any path or wait on a lock held across I/O. Glyph data must stay valid for as long as graphics uses it. If rasterization fails, the pen must still advance by the measured amount.

In the branch, a first miss during `TextFit()` can reach `FT_New_Face()` through `TextExtent()`. I traced that path in the source. I have yet to test it under a layer lock.

One implementation would load the selected files at font open, share immutable bytes by reference and create memory-backed faces. A byte limit would bound each glyph cache. A low-memory handler could reclaim unpinned entries without waiting on the renderer. The current hook releases its semaphore before returning a pointer, so eviction requires a pin or a copy. The engine should follow the lifetime of the `TextFont`. A concurrent flush must also respect outstanding references. The cost of keeping large CJK and emoji files resident needs measuring.

### Step 3. Keyboard input, Zune and clipboard exchange

I’d use `MapRawKeyUTF8()` in the editors. The keymap’s declared encoding should take precedence over the system default. Obtain the conversion table before entering an input handler, since the first `ObtainCharset()` can involve disk access. I suggest returning U+FFFD for unmapped text bytes so a keystroke cannot silently disappear.

The Czech and Slovak maps use `0x9A` and `0x9E` for letters in Windows-1250. In the Russian map, `0xB9` on the 3 key gives № in Windows-1251 and ¹ in Amiga-1251. bsek, which character is intended there?

For Zune, I suggest an application default with a per-object override. This lets a program migrate one field at a time without a global `ENV:UTF8` switch. If the selected bitmap font cannot display the text, I’d try an outline fallback for that object and preserve its UTF-8 contents through editing and copying.

For clipboard exchange, I favor the [registered IFF UTF8 convention](https://wiki.amigaos.net/wiki/UTF8_IFF_UTF-8_Unicode_Text). A Unicode reader should use the complete valid `UTF8` representation regardless of chunk order. A writer should include the legacy `CHRS` copy in the system character set and label it with `CSET`. For untagged `CHRS` on the AROS clipboard I propose the system character set, without guessing from byte validity. An explicit zero means ECMA Latin-1 under the [CSET registration](https://wiki.amigaos.net/wiki/CSET_IFF_Text_Character_Set).

Limpet 0.16.2 writes its Latin-1 copy before `UTF8`. TextEditor in #2158 writes `UTF8` first. On AROS x86_64 ABIv1 nightly 20261201, copying “AżB” from Limpet into TextEditor preserved `41 c5 bc 42`. Copying between two TextEditor fields also passed. The reverse direction and the other application pairs still need testing.

## 6. Combining the existing implementations

The first interface I’d like to try with bsek is access to the face selected by diskfont. The branch’s hook returns a rendered glyph for one code point. HarfBuzz needs the font tables before it can determine which glyphs represent a run.

Could diskfont expose the ordered candidate faces for a font and style, with a reference to the resident bytes and the face index for each candidate? A shaping client could then try to keep a base letter and its combining marks in one face even when they fall in different ranges. It could release its reference when it finishes with the data. This would also let a client outside Zune use the same font choices.

I can prototype that in `unitext`, replace its hard-coded fallback list and move its file-backed faces to memory. I can also adapt BetterString and TextEditor to exercise the keyboard and clipboard rules. I’d start with the mixed-encoding window and a combining sequence that crosses a font range. A separate graphics test should exercise the first `TextFit()` miss under a layer lock.

## 7. Further stages

**Locale and the desktop.** I’d follow a translated label from the catalog through an Intuition menu and a Zune gadget on a clean installation. The same exercise should cover BOOPSI, GadTools and ReqTools. A caller needs to know the encoding of both the translated string and its fallback when a translation is missing. Search, case folding, normalization and locale-sensitive sorting need their own rules. A Polish and an Arabic label would also expose different gaps in font coverage and layout.

**Console and Shell.** Define how a program can discover or request the text encoding of a console session. Test a legacy command and a UTF-8 program in the same session, then repeat with output redirected to a file or pipe. The Limpet results give a reason to include binaries linked with older SDKs.

**File names and DOS.** Trace an existing name through directory enumeration, Wanderer, ASL, a Shell argument and reopening the file. Preserve the filesystem’s original identifier throughout. Test two distinct names that look identical after display conversion. Creating or renaming a file needs an explicit failure path when the target filesystem cannot represent the requested name.

**ARexx and other application protocols.** Start with one command that passes a file name and returns text. Define how a client discovers which encoding the port accepts and what a legacy caller receives. Test the same operation through the GUI and the port.

## 8. Decisions needed now

1. **bsek**, would you start with the range and style records, and would you prefer the current range-first behavior or an explicit override? I can try the proposed records with a shaping client before the format is fixed.
2. **bsek and Kalamatee**, is access to referenced font data a reasonable boundary for diskfont? Where should those references live so that a shaping client, the last `CloseFont()` and a memory flush can coexist safely?
3. **Kalamatee**, what constraints should guide the choice between new UTF-8 calls and the existing per-font prototype? Is there an AmigaOS 4 SDK reference for `TA_CharSet` that would settle the compatibility question?
4. **For clipboard compatibility**, should AROS writers use IANA MIBenum values for nonzero `CSET` fields and retain a separate `UTF8` copy? The registry specifies zero. [AmigaOS 4 clipboard dumps](https://www.amigans.net/modules/newbb/viewtopic.php?post_id=68602) show NetSurf and RA-OWB using 106 for UTF-8. I’d like to confirm which values AROS can safely write.
