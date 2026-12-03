# Level scripts (`<LEVEL>.SS`)

Every retail `FOG/<LEVEL>.FOG` container (marker `0x80000001`, 18 records of
28 bytes at offset 16: `name[20]`, start sector, sector count) stores the
level's script file in record 14, `<LEVEL>.SS`. The 19 files are **compiled
script bytecode** (data), not MIPS code: MAIN interprets them. They are
tracked as the ByteMatch category `level_script` (145,916 bytes, all
target-only until a script compiler reproduces them).

Extract and verify them (no game bytes go into Git):

```sh
python tools/level_scripts.py "Syphon Filter 3 (USA).bin"   # -> local/level_scripts/
```

`config/level_script_scope.json` pins each file (FOG, sectors, record count,
meaningful size, SHA-256). The meaningful size ends with the last script
record; the rest of the last sector is `0xCD` fill and is excluded.

## File layout

All values little endian. Offsets inside a record are relative to the record
start; the loader (`ScriptInit`, in `INIT.OVL`) turns them into pointers.

```
u32 count                       number of scripts
u32 offset[count]               file offset of each script record (ascending)
script record:
  +0  u8  flags                 (enable/state bits)
  +1  u8  ?
  +2  u8  ?
  +3  u8  timerCount            number of s16 timers at +16
  +4  u32 0                     runtime link field
  +8  u32 events                -> event table
  +12 u32 data                  -> u16 operand table (DATA / indirect operands)
  +16 u32 timers                -> s16 timer array (timerCount entries)
  +20 u32 name                  -> NUL-terminated script name, e.g. "NPCSWAP", "LEVEL"
  +24 u32 ?                     -> (same area as +12 in all files seen)
  +28 u32 ?                     -> end of the event table
  +32 u32 last                  -> last 4-byte word of the record (record size = last + 4)
```

Runtime structures (SF2 prototype names): `ssScriptArray` / `ssScriptCount`
hold the loaded records, `ssLevelScript` is the record named `LEVEL`,
`ssCurrentScript`, `ssThis`, `ssData` hold the interpreter state.

## Events (`iScriptEvent`, retail `0x800B6894`)

The event table is a list of entries of u16 words:

```
w0: high byte = event id (low 6 bits), 0xFF ends the table; low byte = entry length in words
w1: event filter: 0x3FFF = any; 0x8000 = game object (evgobjCheck 0x800B6754);
    0x4000 = generator (evgenCheck 0x800B67B8); 0x2000 = operand via the data table
w2...: bytecode block executed by ssBlockExecute
```

`ScriptEvent` (`0x800B6AE0`) broadcasts an event to every loaded script;
event 8 is a timer expiring (timers at +16 count down each tick), event 5 and
6/9/25/29 carry packed object/parameter values (see `0x800B68C8`).

## Bytecode (`ssBlockExecute`, retail `0x800B6330`)

A block is a stream of u16 words, executed until a word whose high byte is
`0xFF`:

| High byte | Meaning |
| --- | --- |
| `0xFF` | end of block |
| `0xFE` | `if`: condition expression at +4 (`ssEvaluateIf`, `0x800B5CF8`, table `ssCondArray` at `0x80117DD0`); true: continue after `low byte` words, false: skip `w1` words |
| `0xFD` | skip `low byte` words (`else` jump) |
| `0xFC` | subtitle (`0x80063870`, text follows) |
| `0xFA` / `0xF9` | XA speech with/without wait (`0x800B5FF0`) |
| `0x00`-`0x7F` (bit 7 = short form) | command `ssCmdArray[hi & 0x7F]` (`0x80117F50`) |

Command operands: each table entry gives two operand kinds (`255` = none,
`254` = plain word, other values name the operand class: object, generator,
box, variable, objective, ...). If bit 7 of the low byte is set the first
operand is the low 7 bits; otherwise it is the next word. The second operand
is the low 6 bits when bit 6 is set and the first operand was a word, else
the next word. Operand values `0x1FFF` (`THIS`, the current object),
`0x1FFE` (every active NPC), bit `0x4000` (every object of a generator),
bit `0x8000` with a count (a range of data-table entries) and bit `0x2000`
(indirect through the script's or `LEVEL`'s data table) fan a command out
over several objects. Both tables are reconstructed as source:
`src/data/ss_cmd_array.c` and `src/data/ss_cond_array.c`.

## Decompiling

The files are interpreter input, so "decompiling" them means a script
disassembler/assembler pair that round-trips each `.SS` byte for byte. That
tool does not exist yet; until then every byte counts as unmatched in
`level_script`. Code and data percentages are unaffected.
