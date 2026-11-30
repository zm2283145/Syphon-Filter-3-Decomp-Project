# Initial disc and shared-engine investigation

The three supplied archives were opened locally. Their BIN tracks were scanned
as raw 2352-byte-sector PlayStation discs with `tools/inspect_psx_disc.py`.
The archive labels are used below as build names; the disc metadata alone does
not establish a precise build date.

| Build | BIN SHA-256 | Files | Main PS-X EXE | Payload bytes |
| --- | --- | ---: | --- | ---: |
| USA retail | `2c36429649e50036fd5c9187bdc3ff23e04039499e7cdf1aba5cfd5a3badcb38` | 96 | `SCUS_946.40` | 1,884,160 |
| August PAL prototype | `9d0f2efd87489c2ff546ebd5ab36d9cc93677ffbe645f4dbab6e30df72aa8804` | 96 | `SCES_036.97` | 1,898,496 |
| October PAL review prototype | `d25db16f1753fad749b8250279542a7392917bc96bd4c12cfd1ca6b0bfd49465` | 95 | `SCES_036.97` | 1,886,208 |

All three main executables load at `0x80010000`. Each disc has six named
`BIN/*.OVL` overlay files: `INIT`, `MENU`, `MENU2`, `MOVIE`, `TITLE`, and
`TITLE2`. The August and retail inventories have 95 paths in common; 43 of
those files are byte-identical. October and retail have 94 paths in common;
42 are byte-identical. These counts include assets and do not measure code
similarity.

## Debug and symbol evidence

Neither prototype directory contains a `.MAP`, `.SYM`, ELF, object, library,
or source file. Scans of the directory files and entire raw tracks found no
obvious ELF, Psy-Q LNK, MIPS `.mdebug`, or DWARF `.debug_info` signature. This
is a negative result for these signatures, not proof that no other debug data
exists. The common assertion message (`Assertion Failed in file %s on line
%d:`) is present in all three executables.

The August executable alone contains **30 distinct plausible project source
paths** as readable strings:

```text
bin/../s/objinit.c  bin/init.c     bin/movie.c    bin/title.c
h/object.h
s/camera.c         s/cas.c        s/cobj.c       s/egsdev.c
s/egsdisp.c        s/egsfile.c    s/egshmd.c     s/egsmisc.c
s/egstex.c         s/game.c       s/gtegeo.c     s/intrface.c
s/level.c          s/main.c       s/movement.c   s/obj_scen.c
s/object.c         s/path.c       s/pickup.c     s/save.c
s/script.c         s/stream.c     s/system.c     s/terrain.c
s/weapon.c
```

The first path is stored with backslashes on disc and normalized here for
readability. Retail and October retain only unrelated SDK `$Id` C-file
strings in their main executables. The August paths are likely assertion or
diagnostic references; they can guide source module attribution after code
cross-references are established. They are not function names.

## Relationship to SF1 and SF2

The sibling SF1 November 1998 prototype has `SIPHON.MAP`; an SF2 prototype
has `SYPHON.MAP`. Their mapped core text regions contain 1,884 and 2,247
unique non-underscore named addresses respectively. They share 1,073 names.
Of equal-sized, nontrivial mapped intervals, 105 have identical bytes between
SF1 and SF2 (8,164 bytes total). Names can include SDK routines, aliases,
and labels, so these are candidate code landmarks rather than a count of
recovered game functions.

For the SF3 check, `tools/compare_mapped_code.py` takes each unique mapped
SF1 or SF2 core name, uses the bytes up to the next mapped address, and
requires a full exact match in the SF3 executable payload. It considers only
4-byte-aligned intervals of 32 to 2,048 bytes with at least five distinct
32-bit words. This intentionally misses code changed by relocation, compiler
options, or gameplay edits. The target payload is not yet section-mapped, so
matched addresses still need disassembly review.

| Source map | Eligible named intervals | SF3 retail matches | August matches | October matches |
| --- | ---: | ---: | ---: | ---: |
| SF1 `SIPHON.MAP` | 1,562 | 57 | 59 | 57 |
| SF2 `SYPHON.MAP` | 2,022 | 141 | 143 | 141 |

Examples of named SF2 intervals matching SF3 retail include
`CobjAddCollisionBoxGobj` (80 bytes), `CollisionGetHumanSphereCenter`
(56 bytes), `EGSAnimGetBox` (80 bytes), `EGSDisplayFixupMPC` (772 bytes),
and `EGSDisplayGetPointSector` (208 bytes). These support a shared engine
and give concrete addresses to inspect. SDK math calls also match, so the
counts must not be interpreted as decompilation progress or a percentage of
shared gameplay code.

## Next research steps

1. Map SF2 named matches to SF3 addresses, review MIPS instructions, and
   prioritize game and EGS engine routines over SDK functions.
2. Find code references to the August source-path strings and assertion sites
   to connect SF3 functions to original source modules.
3. Identify the SF3 overlay load scheme and build a separate address map for
   each overlay before assigning names there.
4. Compare August, October, and retail executables at function granularity.
   The executable sizes and source-path evidence show that a single address
   map will not apply to all three builds.

The SF1 and SF2 linker maps and disc images remain local research inputs.
No original map or game content is included in this repository.

Subsequent work verified six matching C routines across SF1, SF2, and SF3;
see [the shared-code report](SHARED_CODE.md). Two playable demos were also
scanned; see [demo findings](DEMOS.md).
