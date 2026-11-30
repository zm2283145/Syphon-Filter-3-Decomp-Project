# Supplied playable demo triage

The two newly supplied separate playable demo archives were extracted and
scanned locally with `tools/inspect_psx_disc.py`. Their raw tracks were also
searched for the characteristic Psy-Q text-map headers, `.MAP` names,
`__SN_ENTRY_POINT`, ELF debug-section names, and embedded object signatures.

| Disc label | BIN SHA-256 | Files | Main EXE | Payload bytes |
| --- | --- | ---: | --- | ---: |
| NTSC-U demo `SCUS-94661` | `72933d05e870256ead869a058feda2ebefe0597865b32900215dcc6bf5811374` | 17 | `SCUS_946.61` | 1,851,392 |
| PAL-S demo `SCED-03780` | `c1bd5be52f262d8ba6341e8d8d043c810ee1ee6a1f7a5c52f29e888d3bfe28af` | 16 | `SCED_037.80` | 1,839,104 |

Neither disc has a named `.MAP`, `.SYM`, source, object, or ELF file. The
whole-track scans found no recognizable linker-map text or embedded debug
section. This rules out the inspected formats and markers, not every
possible undocumented debug format.

The **NTSC-U demo has the same 30 distinct project source-path strings**
found in the August prototype's main executable, including `s/camera.c`,
`s/egshmd.c`, `s/egsmisc.c`, and `s/weapon.c`. The PAL-S demo has no such
project paths in its main executable. Those strings are useful for tracing
assertion or diagnostic references; they are not function symbols.

Searching each demo executable for full named SF2 prototype code intervals
of 32 to 2,048 bytes found 143 exact candidates in the NTSC-U demo and 140
in the PAL-S demo. All twelve currently reconstructed SF3 routines match the
two demos byte for byte at their build-specific addresses, recorded in
`config/shared_functions.json`. These counts include SDK code and aliases
and do not measure game-wide shared code or decompilation completion.
