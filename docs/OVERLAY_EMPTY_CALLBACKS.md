# Independent retail empty callbacks

These twelve eight-byte functions each consist of `jr ra; nop`. Their identities
come from original callback-table pointers and complete native boundaries.
Identical return instructions elsewhere receive no additional credit.

| Retail file | Entry offset | Callback role | Pointer offsets |
|---|---|---|---|
| TITLE | `0x4F20` | mode 6 initialize | `0x6BB8` |
| TITLE | `0x5348` | mode 6 update | `0x6BBC` |
| TITLE | `0x5590` | mode 9 update | `0x6C1C` |
| TITLE | `0x55E8` | mode 1 leave | `0x6B20` |
| TITLE2 | `0x7850` | mode 0 update | `0xC3AC` |
| TITLE2 | `0x7858` | mode 10 update | `0xC4EC` |
| TITLE2 | `0x7D54` | mode 9 update | `0xC4CC` |
| TITLE2 | `0x7DAC` | mode 1 leave | `0xC3D0` |
| TITLE2 | `0xA658` | multiplayer modes 4/5 execute | `0xC86C`, `0xC88C` |
| TITLE2 | `0xB6DC` | multiplayer mode 1 leave | `0xC820` |
| MENU | `0x329C` | menu enter | `0x91AC` |
| MENU2 | `0x3204` | menu enter | `0x8CA8` |

Every entry follows a complete preceding `jr ra; nop`. A scan of each file's
scoped code finds no conditional branch or direct jump into either instruction.
The only direct call is TITLE2 `+0x8C80` to `+0xB6DC`; it supplies a player
argument and overwrites the return register at `+0x8C88`. Each positive table
pointer lies in file-backed data. Stored pointer biases are `0x80150950` for
TITLE/TITLE2 and `0x80146950` for MENU/MENU2. These describe native reference
values, without claiming where an overlay later executes after loading.

The original dispatchers establish the void callback contracts:

- TITLE initialization at `+0x5B1C` reads mode field `+0x14`; update at
  `+0x636C` reads field `+0x18`, and leave at `+0x10E8` reads field `+0x1C`.
- TITLE2 update at `+0x95C4` and leave at `+0x2058` use the corresponding
  fields. The frame dispatchers ignore callback return values.
- TITLE2 multiplayer execute at `+0x8DE8` reads field `+8` and passes a player
  argument. Its void wrapper at `+0x8794` is called from `+0x9318`; the caller
  overwrites `v0` at `+0x9324`.
- MENU enter at `+0x1388/+0x13E4` and MENU2 at `+0x1368/+0x13C4` use field
  `+0x18`, pass a mode argument and ignore the return value.

Names follow SF2 MAP and committed callback-table role correspondence where
established. MENU keeps a neutral offset name. No original SF3 MAP name is
claimed. TITLE2 `+0xB6DC` retains its existing export and source alongside the
preceding 136-byte sprite-fade function; it is not defined twice. That source's
unused player formal produces unchanged bytes in all five regional builds.

Only TITLE2 `+0x7850/+0x7858` are grouped into a new contiguous 16-byte source
allocation. Other new standalone sources emit 16-byte `.text` sections containing
eight exact function bytes and eight explicitly unowned zero alignment bytes.
Progress adds 96 function bytes, with no padding or data credit.

`verify_empty_callback` in `tools/verify_overlay_scope.py` checks the native
boundary, pointer and complete code-scan certificates before accepting these
repeated bodies. Ordinary repeated bodies retain the existing exhaustive
placement check. Rejection tests cover missing boundaries, wrong pointers,
branches, jumps, interior calls and undeclared calls. This gate establishes
native entry identity. It does not infer a C signature or prove return-value
use from metadata strings; the dispatcher/ABI source review is recorded above.
