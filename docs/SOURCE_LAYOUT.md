# Finding and building SF3 code

The US build uses 123 C modules containing 2,609 compiler inputs. Five PAL
builds reuse those inputs and select localized variants from 27 more modules
(153 inputs). These are reading groups, not claims about the original filenames.

| Code | Location |
| --- | --- |
| Resident systems, engine, audio and script handlers | [MAIN](../src/main/) |
| Disc overlays and shared MENU/TITLE routines | [Overlays](../src/overlays/) |
| Level-specific code | [Missions](../src/missions/) |
| Packed objects, including inherited SCEN | [BNR](../src/bnr/) |
| Localized MAIN and overlay variants | [Regional](../regional/src/) |

Search for a symbol in the manifest for its build and placement, then open
`source_path` and find the `/* SF3 unit: ... */` line listing that symbol.
For example, `Title2Function_0160C`, `Title2Function_017F4` and `iSetSelection`
share `title2_window_reveal_160c` in [title2.c](../src/overlays/title2.c).
Historical `source_file` and `sf2_source` fields still identify upstream files.

## Reading the TITLE overlays

Some symbols still use offsets. These pairs have similar roles but different
placements; the names below describe behavior, not recovered debug symbols.

| Role | [TITLE](../src/overlays/title.c) | [TITLE2](../src/overlays/title2.c) |
| --- | --- | --- |
| Encode a memory-card title as Shift-JIS | `TitleFunction_026E4` | `Title2Function_036B8` |
| Rebuild the active mode's query windows | `TitleFunction_00D10` | `Title2Function_01C0C` |

The encoders write byte-swapped halfwords, replacing unsupported characters
with a space and reporting failure. The window builders remove old windows
before adding prompts. TITLE2 also handles mode 15 with two fixed rectangles.

## Editing a module

Do not compile a whole module as one translation unit. Each marker gives the
stable object stem, a `|`, and the space-separated manifest symbols compiled
together. Keep the marker at column one and preserve the single separator
newline after each input, including the last. The selector removes that
separator after normalizing CRLF, preserving whether the input itself ended
in a newline. Local quoted includes resolve relative to the module.

Build tools use [source_units.py](../tools/source_units.py): `key(row)` groups
rows, `stem(row)` locates build products and `contents(row)` returns the exact
input for source pins and audits. Compiler flags, addresses and bindings stay
in the manifests. Assembly, SDK, data and scripts retain their own build paths.
Run the relevant matcher from the [workflow](../.github/workflows/bytematch.yml)
and verify all affected placements, including regional consumers, after edits.
