# Level scripts (`<LEVEL>.SS`)

Every retail `FOG/<LEVEL>.FOG` container (marker `0x80000001`, 18 records of
28 bytes at offset 16: `name[20]`, start sector, sector count) stores the
level's script file in record 14, `<LEVEL>.SS`. The 19 files are compiled
script bytecode interpreted by MAIN. They are tracked as the ByteMatch
category `level_script` (145,916 bytes). All 19 are decompiled into
`src/scripts/<LEVEL>.ss` and rebuilt byte for byte by
`tools/level_script_asm.py`; a file is credited only while its source
assembles to the SHA-256 pinned in `config/level_script_scope.json`.

```sh
python tools/level_scripts.py "Syphon Filter 3 (USA).bin"   # extract -> local/level_scripts/
python tools/level_script_asm.py --survey                  # round-trip every extracted file
python tools/level_script_asm.py --disassemble [LEVEL ...]  # (re)write src/scripts/*.ss
python tools/level_script_asm.py --verify                  # assemble sources, check hashes (CI)
```

`--verify` needs no game files: it assembles the tracked sources and compares
size and SHA-256 with the scope file. The script sources are interpreter input
derived from the retail files, the same way `src/` C reproduces retail code.

## Container

All values little endian.

```
u32 count                       number of script records
u32 offset[count]               file offset of each record (records are contiguous)
record (size = header.size + 4):
  +0  u32 flags                 byte 0 = state/enable flags, byte 3 = timer count
  +4  u32 0                     runtime link
  +8  u32 events                -> event table (aligned 4: timers + 2*timerCount, rounded up)
  +12 u32 data                  -> u16 operand table ("DATA"), up to +16
  +16 u32 timers                -> s16 timer array (timerCount entries)
  +20 u32 0x24                  -> NUL-padded script name ("LEVEL", "NPCSWAP", ...)
  +24 u32 timers                (always equal to +16)
  +28 u32 start                 usually a position inside the event table; 62 of the 360
                                records hold a value past the record end (kept verbatim; open item)
  +32 u32 size                  offset of the record's last u32 word
  +36 name[]                    padded to 4
  data[], timers[], pad to 4
  event table, terminated by 0xFF00, padded to 4 with one u16 (old buffer contents)
  u32 leftover                  old compiler-buffer contents, kept verbatim
```

`ScriptInit` (INIT.OVL) turns the offsets into pointers. Runtime state (SF2
prototype names): `ssScriptArray`/`ssScriptCount` hold the loaded records,
`ssLevelScript` is the record named `LEVEL`, `ssCurrentScript`, `ssThis`,
`ssData` the interpreter state.

## Events (`iScriptEvent`, retail `0x800B6894`)

The event table is a list of entries of u16 words:

```
w0: high byte = 0xC0 | event id (6 bits; the top two bits are not read), 0xFF ends the table;
    low byte = entry length in words (including w0, w1)
w1: filter: 0x3FFF = any; bit 0x8000 = range of DATA entries (evgobjCheck 0x800B6754);
    bit 0x4000 = members of a generator (evgenCheck 0x800B67B8); bit 0x2000 = through DATA;
    otherwise the value must equal the event parameter
w2...: command block run by ssBlockExecute (ends with 0xFF00)
```

Only the first matching entry runs. Before dispatch, event 0 counts every timer
down by one and raises event 8 (parameter = timer index) for each timer that
reaches 0; events 5, 6, 9, 25, 29 unpack object/parameter values into
`ssThis`/`ssData` (0x800B68C8). `ScriptEvent` (`0x800B6AE0`) broadcasts an event
to every loaded script.

## Command blocks (`ssBlockExecute`, retail `0x800B6330`)

A block is a stream of u16 words executed until the word `0xFF00`:

| Word | Meaning | Text form |
| --- | --- | --- |
| `0xFF00` | end of block | `end` |
| `0xFE ll`, `ss`, conditions, body | `if`: `ssEvaluateIf` (`0x800B5CF8`) on the conditions at +4; true: continue at word `ss` (the body), false: skip `ll` words | `if` / `cond ...` / `then` / body / `endif` |
| `0xFD ll` | skip `ll` words (including itself). As the last word of an `if` (counted in `ll` of the `if`) it is the jump over the `else` body | `else` inside an `if`; a stand-alone one is `skip` ... `endskip` |
| `0xFC ll` text | `InterfaceMessage(0, text, 0)`, then skip `ll` words | `message "..."` |
| `0xFA ll` text | `SubtitleRequest(text, 80, 0)` | `subtitle "..."` |
| `0xF9 ll` text | `SubtitleRequest(text, 80, 1)` (waits) | `subtitle_wait "..."` |
| other | command `ssCmdArray[hi & 0x7F]` | `<handler> <op1> [<op2>]`; `!` prefix keeps a set bit 7 of the high byte |

Text payloads are NUL-terminated and padded to whole words; the text form uses
`\"`, `\\` and `\xNN` escapes, an explicit word count when the padding is
longer than one NUL, and `.words` when bytes after the NUL are not zero.

Command operands. Operand 1 is always read: if bit 7 of the low byte is set it
is the low 7 bits (`#n`), otherwise the next word. Operand 2 is read only when
the table's second kind is not 255: if operand 1 was a word and bit 6 of the low
byte is set it is the low 6 bits (`#n`), otherwise the next word. Low-byte bits
the decoder does not consume are kept as `/lo=0xNN`. At run time operands of
kind 0 or 254 with bit `0x2000` are read through the DATA table (bit `0x8000`:
the `LEVEL` script's table); an operand-1 of kind 0 fans the command out:
`0x1FFF` = `THIS` (the event's object), `0x1FFE` = `NPCS` (every active NPC),
bit `0x4000` = every NPC of generator `n`, bit `0x8000` = `count<<8 | first`
DATA entries. The handler at `0x800B5634` is special-cased: it sends event 11
with operand 1 to the current script.

Conditions (`ssEvaluateIf`): `[0x80 | index] [flags]`, operand 1 word, operand 2
word if the table's second kind is not 255. The list ends at the first word
whose high byte lacks bit 7 or is `>= 0xF9` (the `if` body follows). Flag bits:
`0x80` not (negate), `0x40` and (stop with false if the result so far is false),
`0x20` or (stop with true if the result so far is true), `0x08`/`0x04` evaluate
over a DATA range and require all/any of the results. Other bits are kept as
`x=0x....`. Text form: `cond <handler> <op1> [<op2>] [/not,and,or,all,any]`.

Shared design: the SF2 data agent's draft (agents/_wip/data/level_script.py on
the SF2 side) uses the same text syntax for commands, `if`/`cond`/`then`/`endif`
and `end`; this tool adds the record header, events, `else`, escapes and the
condition flag names.

## Handler tables

Both tables are reconstructed as source: `src/data/ss_cmd_array.c` (`0x80117F50`)
and `src/data/ss_cond_array.c` (`0x80117DD0`). The text form names every
instruction after its handler; a handler that occupies several slots is written
`name@index`.

### Commands (`ssCmdArray`, 128 entries)

Index = high byte & 0x7F of the instruction word. Kinds: `-` = operand not read (operand 1 is
always read by `ssBlockExecute`), `word` = literal or variable word, number = operand class
(0 = NPC/object, with the THIS/NPCS/generator/data-range fan-out). Uses = occurrences in the 19
SF3 retail scripts. Name source as in `src/data/ss_cmd_array.c`.

| Index | Handler | Arg 1 | Arg 2 | Uses | Name source |
| ---: | --- | --- | --- | ---: | --- |
| 0x00 | `ssCmd00` | 36 | - | 28 | new in SF3 (SF2 slot unused) |
| 0x01 | `ssVarSet` | 4 | word | 1931 | SF2 |
| 0x02 | `ssTimerSet` | 10 | 41 | 886 | SF2 |
| 0x03 | `ssNpcSetHeadShot` | 0 | word | 126 | repo |
| 0x04 | `ssNpcSetMissFire` | 0 | word | 29 | repo |
| 0x05 | `ssNpcSetCoverFire` | 0 | word | 3 | repo |
| 0x06 | `ssNpcEnable` | 0 | - | 486 | repo |
| 0x07 | `ssNpcDisable` | 0 | - | 586 | repo |
| 0x08 | `ssCmd08` | 37 | 13 | 261 | guess, SF2 slot: ssObjectiveCompleted |
| 0x09 | `ssCmd09` | 0 | word | 749 | guess, SF2 slot: ssObjectiveFailed |
| 0x0A | `ssCmd0A` | word | - | 3 | guess, SF2 slot: ssObjectiveAdd |
| 0x0B | `ssScriptEnable` | 9 | - | 390 | SF2 |
| 0x0C | `ssScriptDisable` | 9 | - | 205 | SF2 |
| 0x0D | `ssBoxEnable` | 3 | - | 435 | SF2 |
| 0x0E | `ssBoxDisable` | 3 | - | 942 | SF2 |
| 0x0F | `ssVarInc` | 4 | - | 263 | SF2 |
| 0x10 | `ssVarDec` | 4 | - | 15 | SF2 |
| 0x11 | `ssGeneratorEnable` | 1 | - | 460 | SF2 |
| 0x12 | `ssGeneratorDisable` | 1 | - | 239 | SF2 |
| 0x13 | `ssNpcSetTarget` | 0 | 0 | 403 | SF2 |
| 0x14 | `ssNpcSetFireMode` | 0 | 12 | 319 | SF2 |
| 0x15 | `ssNpcSetTargetNormal` | 0 | - | 86 | SF2 |
| 0x16 | `ssXAPlayGobj` | 11 | 0 | 27 | guess |
| 0x17 | `ssXAPlay` | 11 | - | 181 | guess |
| 0x18 | `ssGobjUseTerrainModel` | 0 | 23 | 0 | guess |
| 0x19 | `ssNpcForcePath` | 0 | 26 | 474 | SF2 |
| 0x1A | `ssNpcDestinationPoint` | 0 | 26 | 62 | SF2 |
| 0x1B | `ssNpcCrouch` | 0 | word | 339 | guess |
| 0x1C | `ssNpcMoveNormal` | 0 | - | 166 | repo |
| 0x1D | `ssCmd1D` | 0 | - | 0 | guess, SF2 slot: ssObjectiveFailedFlag |
| 0x1E | `ssCmd1E` | 38 | 14 | 63 | guess, SF2 slot: ssParameterFailed |
| 0x1F | `ssCmd1F` | 0 | - | 8 | guess, SF2 slot: ssParameterAdd |
| 0x20 | `ssCmd20` | 40 | - | 4 | guess, SF2 slot: ssParameterRemove |
| 0x21 | `ssNpcStop` | 0 | - | 228 | repo |
| 0x22 | `ssNpcSetHitpoints` | 0 | word | 51 | repo |
| 0x23 | `ssNpcGetHitpointsFcn` | 0 | - | 7 | SF2 |
| 0x24 | `ssGobjEnable` | 0 | - | 211 | repo |
| 0x25 | `ssGobjDisable` | 0 | - | 22 | repo |
| 0x26 | `ssGobjDamage` | 0 | word | 237 | repo |
| 0x27 | `ssGobjMessage` | 0 | 15 | 112 | guess |
| 0x28 | `ssDo` | 17 | - | 470 | guess |
| 0x29 | `ssXARadio` | 11 | word | 111 | guess |
| 0x2A | `ssNpcThrowGrenade` | 0 | 26 | 8 | repo |
| 0x2B | `ssNpcChangeWeapon` | 0 | 16 | 338 | SF2 |
| 0x2C | `ssGeneratorDeactivate` | 1 | - | 52 | SF2 |
| 0x2D | `ssGobjSetDisableNever` | 0 | word | 209 | repo |
| 0x2E | `ssNpcFollowGabe` | 0 | 26 | 18 | guess |
| 0x2F | `ssNpcDeath` | 0 | 18 | 6 | repo |
| 0x30 | `ssCheckpoint` | - | - | 80 | guess |
| 0x31 | `ssNightVision` | word | - | 5 | SF2 |
| 0x32 | `ssGabeAddAmmo` | 16 | word | 16 | guess |
| 0x33 | `ssNpcSurrender` | 0 | word | 75 | SF2 |
| 0x34 | `ssNpcInvulnerable` | 0 | - | 52 | repo |
| 0x35 | `ssGeneratorBegone` | 1 | - | 155 | repo |
| 0x36 | `ssGobjRadarBlink` | 0 | word | 61 | guess |
| 0x37 | `ssNpcRadarBlink` | word | - | 0 | guess |
| 0x38 | `ssGobjSetActivationDist` | 0 | - | 117 | repo |
| 0x39 | `ssNpcMakeCop` | 0 | - | 33 | guess |
| 0x3A | `ssNpcMakeRobber` | 0 | - | 13 | repo |
| 0x3B | `ssNpcFakeChangeWeapon` | 0 | 16 | 3 | SF2 |
| 0x3C | `ssNpcFakeSetTargetNormal` | 0 | - | 2 | repo |
| 0x3D | `ssNpcFakeSetTarget` | 0 | 0 | 28 | repo |
| 0x3E | `ssNpcFakeSetFireMode` | 0 | 12 | 49 | SF2 |
| 0x3F | `ssNpcFakeMakeCop` | 0 | word | 0 | SF2 |
| 0x40 | `ssFogTerrain` | word | word | 18 | SF2 |
| 0x41 | `ssCmd41` | 0 | 0 | 14 | guess, SF2 slot: ssFogObjects |
| 0x42 | `ssNpcSetAwareness` | 0 | 22 | 249 | guess |
| 0x43 | `ssNpcWalk` | 0 | word | 36 | repo |
| 0x44 | `ssNpcRun` | 0 | word | 214 | repo |
| 0x45 | `ssGobjShow` | 0 | - | 227 | repo |
| 0x46 | `ssGobjHide` | 0 | - | 370 | repo |
| 0x47 | `ssNpcSetOnFire` | 0 | - | 1 | SF2 |
| 0x48 | `ssCmd48` | 0 | word | 0 | guess, SF2 slot: ssMonitorLink |
| 0x49 | `ssCmd49` | - | - | 1 | guess, SF2 slot: ssMonitorOn |
| 0x4A | `ssCmd4A` | word | - | 0 | guess, SF2 slot: ssMonitorOff |
| 0x4B | `ssCmd4B` | 39 | - | 156 | guess, SF2 slot: ssCameraSector |
| 0x4C | `ssCmd4C` | 39 | 0 | 214 | guess, SF2 slot: ssCameraObjectOn |
| 0x4D | `ssCmd4D` | 39 | - | 217 | guess, SF2 slot: ssCameraObjectOff |
| 0x4E | `ssCmd4E` | - | - | 3 | guess, SF2 slot: ssCameraLens |
| 0x4F | `ssGobjSetState` | 0 | 24 | 1 | repo |
| 0x50 | `ssGobjClearState` | 0 | 24 | 1 | repo |
| 0x51 | `ssSceneryOp` | 25 | word | 0 | SF2 |
| 0x52 | `ssNpcSetAggression` | 0 | word | 23 | repo |
| 0x53 | `ssNpcSetHeadAimingTarget` | 0 | 0 | 121 | repo |
| 0x54 | `ssGeneratorSetMaxActive` | 1 | word | 47 | SF2 |
| 0x55 | `ssGabeForceWalk` | word | - | 0 | SF2 |
| 0x56 | `ssNpcTeleportToPoint` | 0 | 26 | 52 | SF2 |
| 0x57 | `ssLevelDisableNPCs` | - | - | 34 | SF2 |
| 0x58 | `ssLevelDisableGenerators` | - | - | 38 | SF2 |
| 0x59 | `ssNpcSetTargetHitProbability` | 0 | word | 98 | repo |
| 0x5A | `ssVarAdd` | 4 | word | 0 | SF2 |
| 0x5B | `ssVarSub` | 4 | word | 0 | SF2 |
| 0x5C | `ssVarSetPoint` | 4 | - | 0 | SF2 |
| 0x5D | `ssVarSetRandom` | 4 | word | 34 | SF2 |
| 0x5E | `ssNpcSetVisibilityDistances` | word | word | 34 | repo |
| 0x5F | `ssNpcFakeSetMissFire` | 0 | word | 6 | SF2 |
| 0x60 | `ssGabeTeleport` | 0 | 23 | 119 | repo |
| 0x61 | `ssVarSetPoint` | 4 | - | 18 | SF2 |
| 0x62 | `ssNpcRadio` | 0 | word | 35 | SF2 |
| 0x63 | `ssGobjDistanceFcn` | 0 | 0 | 8 | repo |
| 0x64 | `ssNpcSetTargetModifier` | 0 | word | 26 | SF2 |
| 0x65 | `ssNpcGetAmmoCountFcn` | 0 | 16 | 4 | repo |
| 0x66 | `ssSndSetReverb` | word | word | 0 | repo |
| 0x67 | `ssNpcBlind` | 0 | word | 2 | repo |
| 0x68 | `ssNpcBeating` | 0 | - | 16 | repo |
| 0x69 | `ssGobjLookAt` | 0 | 0 | 74 | SF2 |
| 0x6A | `ssXAStop` | - | - | 172 | SF2 |
| 0x6B | `ssHumanSetDirection` | 0 | 0 | 0 | SF2 |
| 0x6C | `ssHelicopterAttachNpc` | 0 | 0 | 0 | SF2 |
| 0x6D | `ssOnScreenTimerStop` | - | - | 10 | SF2 |
| 0x6E | `ssOnScreenTimerStart` | word | - | 15 | SF2 |
| 0x6F | `ssOnScreenTimerSetParameterAndDeath` | word | word | 0 | SF2 |
| 0x70 | `ssMoviePlay` | 31 | - | 0 | SF2 |
| 0x71 | `ssNpcActivateImmediate` | 0 | - | 26 | SF2 |
| 0x72 | `ssNpcTrackElevator` | 0 | 0 | 5 | guess |
| 0x73 | `ssNpcRadarVisible` | 0 | word | 6 | SF2 |
| 0x74 | `ssNpcFlashlight` | 0 | word | 0 | SF2 |
| 0x75 | `ssNpcCASAction` | 0 | 18 | 73 | SF2 |
| 0x76 | `ssNpcReport` | 0 | word | 0 | repo |
| 0x77 | `ssXAPlayGobjLow` | 11 | 0 | 230 | guess |
| 0x78 | `ssXAPlayLow` | 11 | - | 117 | guess |
| 0x79 | `ssModelOp` | 29 | 0 | 194 | guess |
| 0x7A | `ssNpcSetCluelessAiming` | 0 | word | 0 | repo |
| 0x7B | `ssGobjChangeData` | 0 | word | 2 | repo |
| 0x7C | `ssSectorOp` | 30 | 23 | 16 | SF2 |
| 0x7D | `ssXASetTimer` | word | - | 0 | SF2 |
| 0x7E | `ssGobjForceSorting` | 0 | 34 | 34 | SF2 |
| 0x7F | `ssVarSetInfo` | 4 | 35 | 17 | guess |

### Conditions (`ssCondArray`, 48 entries)

Index = high byte & 0x3F of the condition word; operand 1 is always read, operand 2 only when
its kind is not `-`.

| Index | Handler | Arg 1 | Arg 2 | Uses | Name source |
| ---: | --- | --- | --- | ---: | --- |
| 0x00 | `ssXAIsPlaying` | 11 | - | 24 | repo |
| 0x01 | `ssXAIsDone` | 11 | - | 0 | guess |
| 0x02 | `ssNpcIsEnabled` | 0 | - | 0 | repo |
| 0x03 | `ssNpcIsAlive` | 0 | - | 66 | repo |
| 0x04 | `ssVarIsEqual` | 4 | word | 1796 | SF2 |
| 0x05 | `ssTimerIsEqual` | 10 | word | 0 | repo |
| 0x06 | `ssObjectiveIsCompleted` | 13 | - | 68 | SF2 |
| 0x07 | `ssVarIsZero` | 4 | - | 0 | repo |
| 0x08 | `ssGeneratorIsEmpty` | 1 | - | 0 | SF2 |
| 0x09 | `ssGeneratorIsInactive` | 1 | - | 1 | SF2 |
| 0x0A | `ssGeneratorIsDead` | 1 | - | 37 | repo |
| 0x0B | `ssVarIsGreaterThan` | 4 | word | 5 | repo |
| 0x0C | `ssVarIsLessThan` | 4 | word | 12 | repo |
| 0x0D | `ssGabeIsNear` | 0 | word | 218 | SF2 |
| 0x0E | `ssObjectiveIsEnabled` | 13 | - | 10 | repo |
| 0x0F | `ssObjectiveIsFailed` | 13 | - | 0 | SF2 |
| 0x10 | `ssParameterIsFailed` | 14 | - | 0 | SF2 |
| 0x11 | `ssNpcIsIncapacitated` | 0 | - | 0 | repo |
| 0x12 | `ssVarIsNonZero` | 4 | - | 1 | repo |
| 0x13 | `ssBoxIsInUse` | 3 | - | 167 | SF2 |
| 0x14 | `ssDATAIsEqual` | 26 | - | 282 | repo |
| 0x15 | `ssNpcIsDead` | 0 | - | 125 | repo |
| 0x16 | `ssNpcTargetIsLOS` | 0 | - | 50 | repo |
| 0x17 | `ssProbIsPct` | word | - | 0 | repo |
| 0x18 | `ssNpcIsActive` | 0 | - | 200 | repo |
| 0x19 | `ssGabeIsRunning` | - | - | 5 | SF2 |
| 0x1A | `ssGabeIsWalking` | - | - | 5 | repo |
| 0x1B | `ssGabeIsCrouching` | - | - | 7 | SF2 |
| 0x1C | `ssDATAIsEqual` | 27 | - | 0 | repo |
| 0x1D | `ssTHISIsEqual` | 0 | - | 0 | repo |
| 0x1E | `ssHARD` | - | - | 32 | SF2 |
| 0x1F | `ssNpcIsDown` | 0 | - | 421 | repo |
| 0x20 | `ssDATAIsEqual` | 18 | - | 0 | repo |
| 0x21 | `ssModelIsLoaded` | 28 | - | 0 | repo |
| 0x22 | `ssGabeIsClimbing` | - | - | 1 | SF2 |
| 0x23 | `ssDATAIsEqual` | word | - | 0 | repo |
| 0x24 | `ssWeaponIsEqual` | 4 | 16 | 280 | SF2 |
| 0x25 | `ssCond25` | 36 | - | 0 | new in SF3 (SF2 slot unused) |
| 0x26 | `ssCond26` | - | - | 0 | new in SF3 (SF2 slot unused) |
| 0x27 | `ssCond27` | 0 | - | 145 | new in SF3 (SF2 slot unused) |
| 0x28 | `ssCond28` | 0 | word | 2 | new in SF3 (SF2 slot unused) |
| 0x29 | `ssCond29` | - | - | 1 | new in SF3 (SF2 slot unused) |
| 0x2A | `SysSoundGetStereoFlag` | - | - | 3 | repo |
| 0x2B | `0` | 0 | 0 | 0 | unused |
| 0x2C | `0` | 0 | 0 | 0 | unused |
| 0x2D | `0` | 0 | 0 | 0 | unused |
| 0x2E | `0` | 0 | 0 | 0 | unused |
| 0x2F | `0` | 0 | 0 | 0 | unused |
