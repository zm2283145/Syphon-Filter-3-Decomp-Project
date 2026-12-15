; JUNGLE2.SS: 26 level scripts (format: docs/LEVEL_SCRIPTS.md)

script EOLCHECKER
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x5453
  start event 0 +14
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0000
      cond ssObjectiveIsCompleted 0x0002 /and
      cond ssObjectiveIsCompleted 0x0005 /and
      cond ssObjectiveIsCompleted 0x0006 /and
      cond ssObjectiveIsCompleted 0x0007 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0014
    endif
    end
  endevent
  event 8 0x0000
    ssCmd4D #12
    ssGobjEnable #127
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPSGUARD
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x5547
  start event 1 +9
  event 8 0x0000
    ssVarSet #0 0x0000
    end
  endevent
  event 25 0x008D
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x008D
    endif
    end
  endevent
  event 25 0x008E
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x008E
    endif
    end
  endevent
  event 25 0x008F
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x008F
    endif
    end
  endevent
  event 25 0x0090
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x0090
    endif
    end
  endevent
  event 25 0x0091
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x0091
    endif
    end
  endevent
  event 25 0x0092
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x0092
    endif
    end
  endevent
  event 25 0x0093
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x0093
    endif
    end
  endevent
  event 25 0x0094
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x0094
    endif
    end
  endevent
  event 25 0x0095
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x0095
    endif
    end
  endevent
  event 25 0x0096
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x0096
    endif
    end
  endevent
  event 25 0x0097
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x0097
    endif
    end
  endevent
  event 25 0x0098
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x0098
    endif
    end
  endevent
  event 25 0x0099
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x0099
    endif
    end
  endevent
  event 25 0x009A
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x009A
    endif
    end
  endevent
  event 25 0x009B
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x009B
    endif
    end
  endevent
  event 25 0x009C
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x009C
    endif
    end
  endevent
  event 25 0x009D
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x009D
    endif
    end
  endevent
  event 25 0x009E
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x009E
    endif
    end
  endevent
  event 25 0x009F
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x009F
    endif
    end
  endevent
  event 25 0x00A0
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x00A0
    endif
    end
  endevent
  event 25 0x00A1
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x00A1
    endif
    end
  endevent
  event 25 0x00A2
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x00A2
    endif
    end
  endevent
  event 25 0x00A3
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x00A3
    endif
    end
  endevent
  event 25 0x00A4
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x00A4
    endif
    end
  endevent
  event 25 0x00A5
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x0210 0x00A5
    endif
    end
  endevent
  event 25 0x00A6
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01F6 0x00A6
    endif
    end
  endevent
  event 25 0x00A7
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01C0 0x00A7
    endif
    end
  endevent
  event 25 0x00A8
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayGobjLow 0x01E5 0x00A8
    endif
    end
  endevent
  leftover 0xD90FFF00
endscript

script XAQUIPSSCI
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x120
  event 0 0x0000
    if
      cond ssGabeIsNear 0x00C3 0x0010
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssXAPlayGobjLow 0x01AA 0x00C3
    endif
    if
      cond ssGabeIsNear 0x00C4 0x0010
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #1 0x0063
      ssXAPlayGobjLow 0x01AB 0x00C4
    endif
    if
      cond ssGabeIsNear 0x00C5 0x0010
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #2 0x0063
      ssXAPlayGobjLow 0x01F7 0x00C5
    endif
    if
      cond ssGabeIsNear 0x00C6 0x0010
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #3 0x0063
      ssXAPlayGobjLow 0x01AA 0x00C6
    endif
    if
      cond ssGabeIsNear 0x00C7 0x0010
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet #4 0x0063
      ssXAPlayGobjLow 0x01AB 0x00C7
    endif
    if
      cond ssGabeIsNear 0x00C8 0x0010
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet #5 0x0063
      ssXAPlayGobjLow 0x01F7 0x00C8
    endif
    if
      cond ssVarIsEqual 0x0006 0x0006
    then
      ssVarSet #6 0x0063
      ssScriptDisable #2
    endif
    end
  endevent
  leftover 0x00000000
endscript

script MISCAFFAIRS
  flags 0x00FF0001
  start events +0
  event 3 0x003C
    ssBoxDisable #60
    ssGobjDamage 0x00BB 0x03E8
    ssGobjDamage 0x00BB 0x03E8
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0092
      cond ssNpcIsDown 0x0091 /and
      cond ssVarIsEqual 0x8001 0x0000 /and
    then
      ssVarSet 0x8001 0x0063
    endif
    end
  endevent
  leftover 0x00000000
endscript

script FILLERGENS
  flags 0x00FF0001
  start events +0
  event 3 0x0010
    ssDo #0
    end
  endevent
  event 3 0x0011
    ssDo #1
    end
  endevent
  event 3 0x0012
    ssDo #0
    end
  endevent
  event 3 0x0013
    ssDo #1
    end
  endevent
  event 11 0x0000
    ssGeneratorEnable #23
    ssGeneratorEnable #24
    ssGeneratorEnable #25
    ssGeneratorEnable #26
    ssGeneratorEnable #27
    ssGeneratorEnable #28
    end
  endevent
  event 11 0x0001
    ssGeneratorDisable #23
    ssGeneratorDisable #24
    ssGeneratorDisable #25
    ssGeneratorDisable #26
    ssGeneratorDisable #27
    ssGeneratorDisable #28
    end
  endevent
  leftover 0x00000000
endscript

script AFTERELSA
  flags 0x00000201
  data 0x0000 0x0000
  start event 4
  event 1 0x0000
    ssScriptEnable #0
    ssXARadio #31 0x0000
    ssBoxDisable #43
    ssBoxDisable #45
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    ssGeneratorEnable #2
    ssGeneratorEnable #8
    ssGeneratorEnable #13
    end
  endevent
  event 3 0x002A
    ssBoxDisable #42
    ssBoxEnable #43
    ssNpcEnable 0x00A5
    end
  endevent
  event 3 0x002B
    ssNpcEnable 0x00A5
    end
  endevent
  event 4 0x002B
    ssNpcDisable 0x00A5
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssBoxEnable #45
    ssNpcEnable 0x00A6
    ssNpcRun 0x00A6 #1
    ssNpcSetFireMode 0x00A6 #3
    ssNpcForcePath 0x00A6 #4
    end
  endevent
  event 3 0x002D
    ssNpcEnable 0x00A6
    end
  endevent
  event 4 0x002D
    ssNpcDisable 0x00A6
    end
  endevent
  event 9 0x00A6
    ssNpcCrouch 0x00A6 #1
    end
  endevent
  event 3 0x002E
    ssNpcEnable 0x00A7
    end
  endevent
  event 4 0x002E
    ssNpcDisable 0x00A7
    end
  endevent
  event 3 0x002F
    ssNpcEnable 0x00A8
    end
  endevent
  event 4 0x002F
    ssNpcDisable 0x00A8
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00A5
      cond ssNpcIsInViewCone 0x00A5 /not,and
      cond ssNpcIsActive 0x00A5 /and
    then
      ssNpcDisable 0x00A5
      ssBoxDisable #43
    endif
    if
      cond ssNpcIsDown 0x00A6
      cond ssNpcIsInViewCone 0x00A6 /not,and
      cond ssNpcIsActive 0x00A6 /and
    then
      ssNpcDisable 0x00A6
      ssBoxDisable #45
    endif
    if
      cond ssNpcIsDown 0x00A7
      cond ssNpcIsInViewCone 0x00A7 /not,and
      cond ssNpcIsActive 0x00A7 /and
    then
      ssNpcDisable 0x00A7
      ssBoxDisable #46
    endif
    if
      cond ssNpcIsDown 0x00A8
      cond ssNpcIsInViewCone 0x00A8 /not,and
      cond ssNpcIsActive 0x00A8 /and
    then
      ssNpcDisable 0x00A8
      ssBoxDisable #47
    endif
    end
  endevent
  event 6 0x0001
    ssVarSet #0 THIS
    ssNpcForcePath 0x2000 #6
    end
  endevent
  event 9 0x2000
    ssNpcMoveNormal 0x2000
    end
  endevent
  event 6 0x000B
    ssVarSet #1 THIS
    ssNpcRun 0x2001 #1
    ssNpcForcePath 0x2001 #3
    end
  endevent
  event 9 0x2001
    ssNpcMoveNormal 0x2001
    end
  endevent
  leftover 0x070000A8
endscript

script ELSAFREE
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4956
  start event 2 +1
  event 1 0x0000
    if
      cond ssBoxIsInUse 0x006B
    then
      ssDo #0
    endif
    end
  endevent
  event 3 0x006B
    ssBoxDisable #107
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssBoxDisable #107
      ssNpcSetAwareness #99 0x0000
      ssGobjEnable #104
    endif
    end
  endevent
  event 33 0x0068
    ssXAPlay #15
    ssGabeTeleport #118 0x0016
    ssNpcCrouch #99 0x0000
    ssGobjLookAt #99 0x00BB
    ssTimerSet #0 0x017C
    end
  endevent
  event 8 0x0000
    ssNpcRun #99 0x0001
    ssNpcForcePath #99 0x0002
    end
  endevent
  event 34 0x0068
    ssXAStop #0
    ssGobjSetDisableNever #99 0x0000
    ssNpcDisable #99
    ssCmd08 #0 0x0005
    ssBoxDisable #62
    ssCmd08 #4 0x0004
    ssScriptEnable #5
    ssScriptDisable #6
    end
  endevent
  tail 0x178F
  leftover 0x001660F6
endscript

script RESCUEELSA
  flags 0x02020E01
  data 0x00A3 0x00A4 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 7 +6
  event 1 0x0000
    ssGobjEnable #100
    ssNpcEnable 0x8200
    ssNpcEnable #99
    ssNpcTeleportToPoint #99 0x0000
    ssNpcTeleportToPoint 0x00A3 #0
    ssNpcTeleportToPoint 0x00A4 #1
    ssNpcStop #99
    ssNpcStop 0x8200
    ssGobjLookAt #99 0x00A4
    ssGobjLookAt 0x00A3 0x0063
    ssGobjLookAt 0x00A4 0x0063
    end
  endevent
  event 9 0x0063
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop #99
      ssNpcCrouch #99 0x0001
    endif
    end
  endevent
  event 9 0x00A3
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcMoveNormal 0x00A3
    endif
    end
  endevent
  event 9 0x00A4
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcMoveNormal 0x00A4
    endif
    end
  endevent
  event 33 0x0064
    ssTimerSet #1 0x003C
    ssGabeTeleport #119 0x0028
    end
  endevent
  event 8 0x0001
    ssNpcSetVisibilityDistances #1 0x0001
    ssXAPlay #29
    subtitle_wait .words 0x6147 0x6472 0x2065 0x203A 0x5222 0x6F68 0x6D65 0x7265 0x7620 0x7565 0x2074 0x6173 0x6F76 0x7269 0x6F20 0x20F9 0x6573 0x6320 0x6361 0x6568 0x6C20 0x2065 0x7270 0x666F 0x7365 0x6573 0x7275 0x4620 0x6572 0x6469 0x222E 0x352F 0x2F30 0x5022 0x7261 0x656C 0x207A 0x7465 0x5220 0x6F68 0x6D65 0x7265 0x7620 0x756F 0x2073 0x70E9 0x7261 0x6E67 0x7265 0x2E61 0x2F22 0x3035 0x452F 0x736C 0x3A61 0x4E22 0x6E6F 0x202E 0x654A 0x6E20 0x2065 0x7274 0x6861 0x7269 0x6961 0x6A20 0x6D61 0x6961 0x2073 0x6F6D 0x206E 0x656D 0x746E 0x726F 0x222E 0x372F 0x2F30 0x6147 0x6472 0x2065 0x203A 0x5422 0xE872 0x2073 0x6962 0x6E65 0x202E 0x7554 0x7A65 0x6C2D 0x2C61 0x6520 0x2074 0xE972 0x7564 0x7369 0x7A65 0x6320 0x2065 0x6574 0x706D 0x656C 0x6520 0x206E 0x6F6D 0x6372 0x6165 0x7875 0x7320 0x6927 0x206C 0x656C 0x6620 0x7561 0x2074 0x6F70 0x7275 0x7420 0x6F72 0x7675 0x7265 0x4620 0x6572 0x6469 0x002E 0x4547
    end
  endevent
  event 34 0x0064
    ssBoxEnable #62
    ssTimerSet #1 0x0000
    ssXAStop #0
    ssCmd08 #0 0x0004
    ssCheckpoint #0
    ssGobjLookAt #99 0x00A4
    ssGobjLookAt 0x00A3 0x0063
    ssGobjLookAt 0x00A4 0x0063
    ssNpcSetVisibilityDistances 0x0640 #0
    ssTimerSet #0 0x0258
    ssXARadio #50 0x0000
    end
  endevent
  event 5 0x0032
    ssXAPlayLow 0x01DA
    subtitle_wait "Garde:\"A genoux.\"" 10
    ssNpcSurrender #99 0x0001
    end
  endevent
  event 3 0x0073
    ssBoxDisable #115
    ssXAPlayGobjLow 0x00A3 0x0063
    subtitle_wait .words 0x6147 0x6472 0x2065 0x203A 0x4322 0x6527 0x7473 0x7620 0x746F 0x6572 0x6420 0x7265 0x696E 0x72E8 0x2065 0x6863 0x6E61 0x6563 0x6420 0x2065 0x6F6E 0x7375 0x6420 0x7269 0x2065 0xF96F 0x7320 0x2065 0x7274 0x756F 0x6576 0x4620 0x6572 0x6469 0x222E 0x6900
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssXAPlayGobjLow 0x0167 0x00A3
    endif
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetTargetHitProbability 0x8200 #3
    ssNpcSetTargetModifier 0x8200 #7
    ssNpcSetTarget 0x8200 0x0063
    end
  endevent
  event 4 0x003E
    ssBoxDisable #62
    ssCmd08 #2 0x0004
    end
  endevent
  event 25 0x00A3
    ssDo #0
    end
  endevent
  event 25 0x00A4
    ssDo #0
    end
  endevent
  event 40 0x00A3
    ssDo #0
    end
  endevent
  event 40 0x00A4
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssBoxDisable #115
      ssNpcSetAwareness #99 0x0002
      ssVarSet #2 0x0001
      ssNpcSurrender #99 0x0000
      ssTimerSet #0 0x0000
      ssTimerSet #0 0x03E8
      ssVarSet #13 0x0063
      ssNpcSetVisibilityDistances #0 0x0000
      ssNpcSetAwareness 0x8200 #2
      ssNpcWalk 0x8200 #0
      ssNpcRun 0x8200 #1
      ssNpcForcePath 0x00A3 #11
      ssNpcForcePath 0x00A4 #5
      ssNpcForcePath #99 0x0001
      ssGeneratorEnable #19
      ssGeneratorEnable #20
      ssGeneratorEnable #21
      ssGeneratorEnable #22
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00A3
      cond ssNpcIsInViewCone 0x00A3 /not,and
      cond ssNpcIsActive 0x00A3 /and
    then
      ssNpcDisable 0x00A3
    endif
    if
      cond ssNpcIsDown 0x00A4
      cond ssNpcIsInViewCone 0x00A4 /not,and
      cond ssNpcIsActive 0x00A4 /and
    then
      ssNpcDisable 0x00A4
    endif
    if
      cond ssGeneratorIsDead 0x0013
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet #5 0x0001
      ssVarInc #4
    endif
    if
      cond ssGeneratorIsDead 0x0014
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0001
      ssVarInc #4
    endif
    if
      cond ssGeneratorIsDead 0x0015
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #7 0x0001
      ssVarInc #4
    endif
    if
      cond ssGeneratorIsDead 0x0016
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0001
      ssVarInc #4
    endif
    if
      cond ssNpcIsDown 0x00A3
      cond ssNpcIsDown 0x00A4 /and
      cond ssVarIsEqual 0x0004 0x0004 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #3 0x0001
      ssScriptEnable #6
      ssScriptDisable #7
    endif
    end
  endevent
  event 6 0x0013
    ssNpcRun THIS #1
    ssNpcSetAwareness THIS #2
    ssGobjLookAt THIS 0x00BB
    ssNpcSetTarget THIS 0x00BB
    ssVarSet #9 THIS
    ssNpcForcePath 0x2009 #4
    end
  endevent
  event 6 0x0014
    ssNpcRun THIS #1
    ssNpcSetAwareness THIS #2
    ssGobjLookAt THIS 0x00BB
    ssNpcSetTarget THIS 0x00BB
    ssVarSet #10 THIS
    ssNpcForcePath 0x200A #7
    end
  endevent
  event 6 0x0015
    ssNpcRun THIS #1
    ssNpcSetAwareness THIS #2
    ssGobjLookAt THIS 0x00BB
    ssNpcSetTarget THIS 0x00BB
    ssVarSet #11 THIS
    ssNpcForcePath 0x200B #8
    end
  endevent
  event 6 0x0016
    ssNpcRun THIS #1
    ssNpcSetAwareness THIS #2
    ssGobjLookAt THIS 0x00BB
    ssNpcSetTarget THIS 0x00BB
    ssVarSet #12 THIS
    ssNpcForcePath 0x200C #10
    end
  endevent
  event 9 0x2009
    ssNpcMoveNormal 0x2009
    end
  endevent
  event 9 0x200A
    ssNpcMoveNormal 0x200A
    end
  endevent
  event 9 0x200B
    ssNpcCrouch 0x200B #1
    end
  endevent
  event 9 0x200C
    ssNpcMoveNormal 0x200C
    ssGobjLookAt 0x200C 0x0063
    ssNpcSetTarget 0x200C 0x0063
    end
  endevent
  leftover 0x0005FE08
endscript

script ENEMIESBUSTEDLIAN
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    ssGeneratorEnable #17
    ssGeneratorEnable #18
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x009B
      cond ssNpcIsInViewCone 0x009B /not,and
      cond ssNpcIsActive 0x009B /and
    then
      ssNpcDisable 0x009B
    endif
    if
      cond ssNpcIsDown 0x009C
      cond ssNpcIsInViewCone 0x009C /not,and
      cond ssNpcIsActive 0x009C /and
    then
      ssNpcDisable 0x009C
    endif
    if
      cond ssNpcIsDown 0x009D
      cond ssNpcIsInViewCone 0x009D /not,and
      cond ssNpcIsActive 0x009D /and
    then
      ssNpcDisable 0x009D
    endif
    if
      cond ssNpcIsDown 0x009E
      cond ssNpcIsInViewCone 0x009E /not,and
      cond ssNpcIsActive 0x009E /and
    then
      ssNpcDisable 0x009E
    endif
    if
      cond ssNpcIsDown 0x009F
      cond ssNpcIsInViewCone 0x009F /not,and
      cond ssNpcIsActive 0x009F /and
    then
      ssNpcDisable 0x009F
    endif
    end
  endevent
  leftover 0x00000000
endscript

script ENEMYATTHEGATES
  flags 0x04050901
  data 0x009B 0x009C 0x009D 0x009E 0x009F 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 15
  event 1 0x0000
    ssCheckpoint #0
    ssTimerSet #0 0x0064
    end
  endevent
  event 3 0x000F
    ssNpcEnable 0x8500
    end
  endevent
  event 4 0x000F
    ssNpcDisable 0x8500
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssControllerShake #0
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssCmd4B #37
      ssNpcSetAwareness 0x8500 #0
      ssTimerSet #1 0x00F0
      ssTimerSet #2 0x0078
      ssVarSet #7 0x0001
      ssTimerSet #3 0x0078
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssCmd4B #37
      ssNpcSetAwareness 0x8500 #0
      ssTimerSet #0 0x00DC
      ssTimerSet #2 0x0078
      ssVarSet #7 0x0001
      ssTimerSet #3 0x0078
    endif
    end
  endevent
  event 8 0x0003
    ssVarSet #7 0x0000
    end
  endevent
  event 8 0x0002
    ssNpcSetAwareness 0x8500 #3
    end
  endevent
  event 25 0x8500
    ssVarSet #6 0x0001
    ssXAPlayLow 0x01E5
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssNpcSetAwareness 0x8500 #2
    ssScriptEnable #8
    ssScriptDisable #9
    end
  endevent
  event 3 0x0079
    ssBoxDisable #121
    ssBoxDisable #122
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssGobjEnable #121
      ssNpcSetVisibilityDistances #1 0x0001
    endif
    end
  endevent
  event 33 0x0079
    ssGabeTeleport #122 0x0027
    ssXARadio #81 0x0001
    end
  endevent
  event 34 0x0079
    ssXAStop #0
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 3 0x007A
    ssBoxDisable #121
    ssBoxDisable #122
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssGobjEnable #124
      ssNpcSetVisibilityDistances #1 0x0001
    endif
    end
  endevent
  event 33 0x007C
    ssGabeTeleport #125 0x002E
    ssXARadio #81 0x0001
    end
  endevent
  event 34 0x007C
    ssXAStop #0
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 3 0x0072
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
    endif
    end
  endevent
  event 3 0x006A
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssTimerSet #0 0x00DC
      ssVarSet #8 0x0000
    endif
    end
  endevent
  leftover 0x00000000
endscript

script PANTRYWING
  flags 0x00FF0201
  data 0x0093 0x0094
  start event 5 +2
  event 1 0x0000
    ssBoxDisable #58
    ssBoxDisable #56
    end
  endevent
  event 3 0x0037
    ssBoxDisable #55
    ssBoxEnable #58
    ssBoxEnable #56
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x003A
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x0038
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x003B
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x0039
    ssNpcDisable 0x8200
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable 0x00A0
    endif
    end
  endevent
  event 3 0x0042
    if
      cond ssHARD 0x0000
    then
      ssNpcEnable 0x00A0
    endif
    end
  endevent
  event 3 0x0041
    if
      cond ssHARD 0x0000
    then
      ssNpcDisable 0x00A0
    endif
    end
  endevent
  leftover 0xFF008200
endscript

script TORTURESCIFO
  flags 0x00FF0201
  data 0x0091 0x0092
  start event 3
  event 1 0x0000
    ssGobjEnable #56
    ssNpcMakeRobber 0x00C3
    end
  endevent
  event 33 0x0038
    ssNpcSetFireMode 0x8200 #1
    ssNpcSetAwareness 0x00C3 #0
    ssGabeTeleport #60 0x0024
    ssNpcEnable 0x8200
    ssNpcEnable 0x00C3
    ssNpcForcePath 0x0091 #2
    ssNpcForcePath 0x0092 #3
    ssNpcForcePath 0x00C3 #2
    end
  endevent
  event 9 0x0091
    ssNpcStop 0x0091
    end
  endevent
  event 9 0x0092
    ssNpcStop 0x0092
    end
  endevent
  event 9 0x00C3
    ssXAPlay 0x01DA
    subtitle_wait .words 0x6147 0x6472 0x2065 0x203A 0x4122 0x6720 0x6E65 0x756F 0x2E78 0x0022 0x1942
    ssNpcStop 0x00C3
    end
  endevent
  event 34 0x0038
    ssNpcCrouch 0x00C3 #1
    ssBoxEnable #117
    ssBoxEnable #116
    ssCheckpoint #0
    end
  endevent
  event 40 0x0091
    ssDo #0
    end
  endevent
  event 40 0x0092
    ssDo #0
    end
  endevent
  event 25 0x8200
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcMakeCop 0x00C3
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget 0x8200 0x00C3
    ssNpcSetTargetHitProbability 0x8200 #3
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetTargetModifier 0x8200 #7
    end
  endevent
  event 40 0x00C3
    ssNpcSetHeadShot 0x8200 #0
    end
  endevent
  leftover 0x0092E804
endscript

script SAVESCIFOA
  flags 0x02070A01
  data 0x0091 0x0092 0x0095 0x0096 0x0097 0x0098 0x0099 0x0000 0x0000 0x0000
  timers 0 0
  start event 8 +25
  event 1 0x0000
    ssBoxDisable #77
    ssBoxDisable #117
    ssBoxDisable #116
    end
  endevent
  event 3 0x0076
    ssBoxDisable #118
    ssVarSet #7 0x0001
    ssScriptEnable #11
    end
  endevent
  event 3 0x0008
    ssBoxDisable #8
    ssNpcEnable 0x8502
    ssNpcCrouch 0x0095 #1
    ssNpcCrouch 0x0097 #1
    end
  endevent
  event 3 0x0007
    ssBoxDisable #7
    ssNpcSetTarget 0x8502 0x00BB
    ssNpcSetAwareness 0x8502 #2
    ssNpcSetFireMode 0x8502 #3
    ssNpcSetTargetHitProbability 0x8502 #3
    ssNpcSetTargetModifier 0x8502 #7
    ssNpcSetHeadShot 0x0099 #1
    ssNpcSetHeadShot 0x0098 #1
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssCheckpoint #0
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8502 /all
      cond ssVarIsEqual 0x0008 0x0000 /and
      cond ssVarIsEqual 0x8001 0x0000 /and
    then
      ssVarSet #8 0x0001
      ssBoxDisable #1
      ssGobjEnable #57
    endif
    if
      cond ssNpcIsDead 0x8502 /all
      cond ssVarIsEqual 0x0008 0x0000 /and
      cond ssVarIsEqual 0x8001 0x0063 /and
    then
      ssVarSet #8 0x0001
      ssDo #0
    endif
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssGobjSetDisableNever 0x8200 #0
      ssVarSet #9 0x0063
    endif
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    if
      cond ssNpcIsDead 0x8502 /not,all
    then
      ssGobjDamage 0x00BB 0x03E8
      ssGobjDamage 0x00BB 0x03E8
    endif
    end
  endevent
  event 11 0x0000
    ssNpcEnable 0x00C4
    ssNpcTeleportToPoint 0x00C4 #5
    ssNpcTeleportToPoint 0x00C3 #2
    ssNpcStop 0x00C3
    ssNpcStop 0x00C4
    ssNpcSurrender 0x00C3 #1
    ssNpcSurrender 0x00C4 #1
    ssBoxEnable #83
    ssNpcMakeCop 0x00C3
    ssNpcMakeCop 0x00C4
    ssNpcMakeCop 0x00C5
    ssNpcMakeCop 0x00C6
    ssNpcMakeCop 0x00C7
    ssNpcMakeCop 0x00C8
    ssScriptDisable #11
    end
  endevent
  event 33 0x0039
    ssGabeTeleport #58 0x0020
    ssNpcEnable 0x00C4
    ssGobjSetDisableNever 0x8200 #1
    ssGobjSetDisableNever 0x00C3 #1
    ssNpcTeleportToPoint 0x00C4 #5
    ssNpcTeleportToPoint 0x00C3 #2
    ssNpcStop 0x00C3
    ssNpcStop 0x00C4
    ssNpcSurrender 0x00C3 #1
    ssNpcTeleportToPoint 0x0091 #2
    ssNpcTeleportToPoint 0x0092 #3
    ssNpcSurrender 0x00C4 #1
    ssNpcEnable 0x8200
    ssNpcEnable 0x00C3
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget 0x8200 0x00BB
    ssNpcSetTargetHitProbability 0x8200 #0
    ssNpcSetHeadShot 0x8200 #0
    ssNpcSetFireMode 0x8200 #0
    ssNpcDestinationPoint 0x0091 #13
    ssNpcDestinationPoint 0x0092 #17
    ssBoxEnable #83
    ssBoxDisable #118
    ssNpcMakeCop 0x00C3
    ssNpcMakeCop 0x00C4
    ssNpcMakeCop 0x00C5
    ssNpcMakeCop 0x00C6
    ssNpcMakeCop 0x00C7
    ssNpcMakeCop 0x00C8
    ssScriptDisable #11
    ssXAPlay 0x0210
    end
  endevent
  event 34 0x0039
    ssXAStop #0
    end
  endevent
  event 9 0x0091
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcCrouch 0x0091 #1
      ssTimerSet #0 0x00C8
    endif
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcCrouch 0x0091 #1
      ssNpcSetTarget 0x0091 0x00C3
      ssNpcSetTargetHitProbability 0x0091 #3
      ssNpcSetHeadShot 0x0091 #1
      ssNpcSetFireMode 0x0091 #3
      ssNpcSetTargetModifier 0x0091 #7
    endif
    end
  endevent
  event 9 0x0092
    if
      cond ssDATAIsEqual 0x0011
    then
      ssNpcCrouch 0x0092 #1
      ssTimerSet #1 0x00C8
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcCrouch 0x0092 #1
      ssNpcSetTarget 0x0092 0x00C3
      ssNpcSetTargetHitProbability 0x0092 #3
      ssNpcSetHeadShot 0x0092 #1
      ssNpcSetFireMode 0x0092 #3
      ssNpcSetTargetModifier 0x0092 #7
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssHARD 0x0000
      cond ssNpcIsDown 0x0091 /not,and
    then
      ssNpcCrouch 0x0091 #0
      ssNpcForcePath 0x0091 #16
      ssTimerSet #1 0x0000
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssHARD 0x0000
      cond ssNpcIsDown 0x0092 /not,and
    then
      ssNpcCrouch 0x0092 #0
      ssNpcForcePath 0x0092 #21
      ssTimerSet #0 0x0000
    endif
    end
  endevent
  event 3 0x0075
    ssNpcEnable 0x8200
    end
  endevent
  event 3 0x0074
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x004C
    ssNpcEnable 0x00C4
    end
  endevent
  event 4 0x004C
    ssNpcDisable 0x00C4
    end
  endevent
  event 3 0x004D
    ssNpcEnable 0x00C4
    end
  endevent
  event 4 0x004D
    ssNpcDisable 0x00C4
    end
  endevent
  tail 0x3341
  leftover 0x334100C3
endscript

script AFTERPC
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start events +48
  event 1 0x0000
    ssGeneratorEnable #29
    ssGeneratorEnable #30
    ssGeneratorEnable #31
    end
  endevent
  event 6 0x001D
    ssVarSet #0 THIS
    ssNpcRun 0x2000 #1
    ssNpcForcePath 0x2000 #15
    end
  endevent
  event 9 0x2000
    ssNpcMoveNormal 0x2000
    end
  endevent
  event 6 0x001E
    ssVarSet #1 THIS
    ssNpcRun 0x2001 #1
    ssNpcForcePath 0x2001 #5
    end
  endevent
  event 9 0x2001
    ssNpcCrouch 0x2001 #1
    end
  endevent
  event 6 0x001F
    ssVarSet #2 THIS
    ssNpcRun 0x2002 #1
    ssNpcForcePath 0x2002 #1
    end
  endevent
  event 9 0x2002
    ssNpcMoveNormal 0x2002
    end
  endevent
  leftover 0x119E119D
endscript

script OBJECTIVEBIZ
  flags 0x09041201
  data 0x00C5 0x00C6 0x00C7 0x00C8 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 17 +5
  event 1 0x0000
    ssVarSet #5 0x0006
    ssBoxDisable #83
    ssNpcSurrender 0x00C5 #1
    ssNpcSurrender 0x00C6 #1
    ssNpcSurrender 0x00C7 #1
    ssNpcSurrender 0x00C8 #1
    ssGobjHide 0x00B1
    ssBoxDisable #10
    ssBoxDisable #11
    ssBoxDisable #12
    ssBoxDisable #13
    ssBoxDisable #52
    ssBoxDisable #53
    ssGobjHide #79
    ssGobjHide #80
    ssGobjHide #81
    ssGobjHide #82
    ssGobjHide #83
    ssGobjHide #84
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0011 0x0001
    then
      ssOnScreenTimerStart #5
    endif
    end
  endevent
  event 10 0x002F
    ssCheckpoint #0
    ssDo #0
    ssGobjShow #79
    end
  endevent
  event 10 0x0030
    ssCheckpoint #0
    ssDo #0
    ssGobjShow #80
    end
  endevent
  event 10 0x0031
    ssCheckpoint #0
    ssDo #0
    ssGobjShow #81
    end
  endevent
  event 10 0x0032
    ssCheckpoint #0
    ssDo #0
    ssGobjShow #82
    end
  endevent
  event 10 0x0033
    ssCheckpoint #0
    ssDo #0
    ssGobjShow #83
    end
  endevent
  event 10 0x0034
    ssCheckpoint #0
    ssDo #0
    ssGobjShow #84
    end
  endevent
  event 11 0x0000
    ssOnScreenTimerStart #5
    ssVarSet #17 0x0001
    if
      cond ssBoxIsInUse 0x000A
    then
      ssBoxDisable #10
      ssGobjHide #47
      ssVarSet #10 0x0001
    endif
    if
      cond ssBoxIsInUse 0x000B
    then
      ssBoxDisable #11
      ssGobjHide #48
      ssVarSet #11 0x0001
    endif
    if
      cond ssBoxIsInUse 0x000C
    then
      ssBoxDisable #12
      ssGobjHide #49
      ssVarSet #12 0x0001
    endif
    if
      cond ssBoxIsInUse 0x000D
    then
      ssBoxDisable #13
      ssGobjHide #50
      ssVarSet #13 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0035
    then
      ssBoxDisable #52
      ssBoxDisable #53
      ssGobjHide #51
      ssGobjHide #52
      ssVarSet #14 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0034
    then
      ssBoxDisable #52
      ssBoxDisable #53
      ssGobjHide #51
      ssGobjHide #52
      ssVarSet #15 0x0001
    endif
    end
  endevent
  event 27 0x0000
    ssOnScreenTimerStop #0
    ssTimerSet #1 0x000A
    ssNpcInvulnerable 0x8400
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssGobjDamage #79 0x03E8
      ssVarSet #10 0x0063
      ssGobjHide #95
      ssVarSet #17 0x0000
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssGobjDamage #80 0x03E8
      ssVarSet #11 0x0063
      ssGobjHide #96
      ssVarSet #17 0x0000
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssGobjDamage #81 0x03E8
      ssVarSet #12 0x0063
      ssGobjHide #97
      ssVarSet #17 0x0000
    endif
    if
      cond ssVarIsEqual 0x000D 0x0001
    then
      ssGobjDamage #82 0x03E8
      ssVarSet #13 0x0063
      ssGobjHide #98
      ssVarSet #17 0x0000
    endif
    if
      cond ssVarIsEqual 0x000E 0x0001
    then
      ssGobjDamage #83 0x03E8
      ssVarSet #14 0x0063
      ssGobjHide 0x00AA
      ssGobjHide 0x00AB
      ssVarSet #17 0x0000
    endif
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssGobjDamage #84 0x03E8
      ssVarSet #15 0x0063
      ssGobjHide 0x00AA
      ssGobjHide 0x00AB
      ssVarSet #17 0x0000
    endif
    end
  endevent
  event 8 0x0001
    ssNpcSetHitpoints 0x00C5 0x012B
    ssNpcSetHitpoints 0x00C6 0x012B
    ssNpcSetHitpoints 0x00C7 0x012B
    ssNpcSetHitpoints 0x00C8 0x012B
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0002
    then
      ssVarSet #9 0x0063
      ssScriptEnable #13
    endif
    end
  endevent
  event 3 0x0005
    ssBoxDisable #3
    ssBoxDisable #4
    ssBoxDisable #5
    ssXARadio 0x00C9 #0
    end
  endevent
  event 5 0x00C9
    ssCmd08 #0 0x0003
    end
  endevent
  event 10 0x004E
    ssCmd4B #0
    ssGobjHide 0x00F0
    ssGobjShow 0x00F2
    ssBoxEnable #10
    ssBoxEnable #11
    ssBoxEnable #12
    ssBoxEnable #13
    ssBoxEnable #52
    ssBoxEnable #53
    end
  endevent
  event 5 0x00CA
    ssGeneratorEnable #11
    ssGeneratorEnable #7
    end
  endevent
  event 10 0x0018
    ssCmd4B #0
    ssGobjHide #23
    ssGeneratorEnable #10
    end
  endevent
  event 10 0x0058
    ssGobjHide 0x00B3
    ssGobjShow 0x00B1
    ssXARadio 0x008A #1
    ssCmd08 #0 0x0007
    end
  endevent
  event 5 0x008A
    ssVarSet #4 0x0001
    ssVarInc #9
    end
  endevent
  event 13 0x00B3
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssXAPlayLow 0x00C8
      ssCmd08 #2 0x0001
    endif
    end
  endevent
  event 10 0x00C0
    ssCmd4B #0
    ssGeneratorEnable #12
    end
  endevent
  event 3 0x0052
    ssGobjEnable 0x00D5
    end
  endevent
  event 33 0x00D5
    ssGabeTeleport 0x00CF #36
    ssGobjLookAt 0x00BB 0x00C3
    ssNpcSurrender 0x00C3 #0
    ssXAPlay 0x00CB
    ssTimerSet #2 0x0050
    end
  endevent
  event 8 0x0002
    ssNpcRun 0x00C3 #1
    ssNpcDestinationPoint 0x00C3 #3
    end
  endevent
  event 34 0x00D5
    ssXAStop #0
    ssGobjSetDisableNever 0x00C3 #0
    ssNpcDisable 0x00C3
    ssVarDec #5
    ssGobjMessage 0x00C9 #18
    end
  endevent
  event 3 0x0053
    ssGobjEnable 0x00D6
    end
  endevent
  event 33 0x00D6
    ssGabeTeleport 0x00D0 #6
    ssGobjLookAt 0x00BB 0x00C4
    ssNpcSurrender 0x00C4 #0
    ssXAPlay 0x00CB
    ssTimerSet #3 0x0050
    end
  endevent
  event 8 0x0003
    ssNpcRun 0x00C4 #1
    ssNpcDestinationPoint 0x00C4 #11
    end
  endevent
  event 34 0x00D6
    ssXAStop #0
    ssGobjSetDisableNever 0x00C4 #0
    ssNpcDisable 0x00C4
    ssBoxDisable #76
    ssBoxDisable #77
    ssVarDec #5
    ssVarInc #9
    ssGobjMessage 0x00CA #18
    end
  endevent
  event 3 0x0054
    ssGobjEnable 0x00D7
    end
  endevent
  event 33 0x00D7
    ssGabeTeleport 0x00D1 #44
    ssGobjLookAt 0x00BB 0x00C5
    ssNpcSurrender 0x00C5 #0
    ssXAPlay 0x00CB
    ssTimerSet #4 0x0050
    end
  endevent
  event 8 0x0004
    ssNpcRun 0x00C5 #1
    ssNpcDestinationPoint 0x00C5 #5
    end
  endevent
  event 34 0x00D7
    ssXAStop #0
    ssGobjSetDisableNever 0x00C5 #0
    ssNpcDisable 0x00C5
    ssBoxDisable #78
    ssVarDec #5
    ssGobjMessage 0x00CB #18
    end
  endevent
  event 3 0x0055
    ssGobjEnable 0x00D8
    end
  endevent
  event 33 0x00D8
    ssGabeTeleport 0x00D2 #44
    ssGobjLookAt 0x00BB 0x00C6
    ssNpcSurrender 0x00C6 #0
    ssXAPlay 0x00CB
    ssTimerSet #5 0x0050
    end
  endevent
  event 8 0x0005
    ssNpcRun 0x00C6 #1
    ssNpcDestinationPoint 0x00C6 #8
    end
  endevent
  event 34 0x00D8
    ssXAStop #0
    ssGobjSetDisableNever 0x00C6 #0
    ssNpcDisable 0x00C6
    ssBoxDisable #79
    ssVarDec #5
    ssGobjMessage 0x00CC #18
    end
  endevent
  event 3 0x0056
    ssGobjEnable 0x00D9
    end
  endevent
  event 33 0x00D9
    ssGabeTeleport 0x00D3 #3
    ssGobjLookAt 0x00BB 0x00C7
    ssNpcSurrender 0x00C7 #0
    ssXAPlay 0x00CB
    ssTimerSet #6 0x0050
    end
  endevent
  event 8 0x0006
    ssNpcRun 0x00C7 #1
    ssNpcDestinationPoint 0x00C7 #7
    end
  endevent
  event 34 0x00D9
    ssXAStop #0
    ssGeneratorEnable #4
    ssGobjSetDisableNever 0x00C7 #0
    ssNpcDisable 0x00C7
    ssBoxDisable #80
    ssVarDec #5
    ssGobjMessage 0x00CD #18
    end
  endevent
  event 3 0x0057
    ssGobjEnable 0x00DA
    end
  endevent
  event 33 0x00DA
    ssGabeTeleport 0x00D4 #19
    ssGobjLookAt 0x00BB 0x00C8
    ssNpcSurrender 0x00C8 #0
    ssXAPlay 0x00CB
    ssTimerSet #7 0x0050
    end
  endevent
  event 8 0x0007
    ssNpcRun 0x00C8 #1
    ssNpcDestinationPoint 0x00C8 #7
    end
  endevent
  event 34 0x00DA
    ssXAStop #0
    ssGeneratorEnable #3
    ssGobjSetDisableNever 0x00C8 #0
    ssNpcDisable 0x00C8
    ssBoxDisable #81
    ssVarDec #5
    ssGobjMessage 0x00CE #18
    end
  endevent
  event 13 0x00AC
    ssGobjMessage 0x00B4 #18
    end
  endevent
  event 13 0x00AD
    ssGobjMessage 0x00B5 #18
    end
  endevent
  event 13 0x00AE
    ssGobjMessage 0x00B6 #18
    end
  endevent
  event 13 0x00AF
    ssGobjMessage 0x00B7 #18
    end
  endevent
  event 13 0x00B0
    ssGobjMessage 0x00B8 #18
    end
  endevent
  event 13 0x00B1
    ssGobjMessage 0x00B9 #18
    end
  endevent
  event 13 0x00B2
    ssGobjMessage 0x00BA #18
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssGobjEnable 0x0089
    end
  endevent
  event 33 0x0089
    ssGabeTeleport 0x008B #15
    ssNpcCrouch 0x0088 #0
    ssGobjLookAt 0x0088 0x00BB
    ssXAPlay 0x00A4
    ssTimerSet #8 0x0064
    end
  endevent
  event 8 0x0008
    ssNpcRun 0x0088 #1
    ssNpcCrouch 0x0088 #1
    ssNpcForcePath 0x0088 #4
    end
  endevent
  event 9 0x0088
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x0088
      ssNpcCrouch 0x0088 #1
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
    endif
    end
  endevent
  event 34 0x0089
    ssXAStop #0
    ssNpcDisable 0x0088
    ssBoxDisable #22
    ssGeneratorEnable #9
    ssCmd08 #0 0x0006
    ssCmd08 #4 0x0005
    end
  endevent
  event 40 0x0063
    ssCmd08 #2 0x0004
    end
  endevent
  event 40 0x0088
    ssCmd08 #2 0x0005
    end
  endevent
  leftover 0xC80FFF00
endscript

script BEFORESLAUGHTER
  flags 0x01040601
  data 0x008F 0x0090 0x00A1 0x00A2 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x104
  event 3 0x0019
    ssBoxDisable #25
    ssCheckpoint #0
    ssNpcEnable 0x008F
    ssNpcEnable 0x0090
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal 0x008F
    end
  endevent
  event 25 0x0090
    ssNpcStop 0x0090
    ssNpcCrouch 0x0090 #1
    end
  endevent
  event 9 0x0090
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x0090
    endif
    end
  endevent
  event 25 0x8400
    ssNpcSetAwareness 0x8400 #2
    ssVarSet #4 0x0063
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x3049
  start event 2
  event 1 0x0000
    ssNpcEnable 0x008D
    ssNpcEnable 0x008E
    ssBoxDisable #49
    ssBoxDisable #50
    ssNpcCrouch 0x00A9 #1
    end
  endevent
  event 16 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x008F
      cond ssNpcIsInViewCone 0x008F /not,and
      cond ssNpcIsActive 0x008F /and
    then
      ssNpcDisable 0x008F
    endif
    if
      cond ssNpcIsDown 0x0090
      cond ssNpcIsInViewCone 0x0090 /not,and
      cond ssNpcIsActive 0x0090 /and
    then
      ssNpcDisable 0x0090
    endif
    if
      cond ssNpcIsDown 0x0091
      cond ssNpcIsInViewCone 0x0091 /not,and
      cond ssNpcIsActive 0x0091 /and
    then
      ssNpcDisable 0x0091
    endif
    if
      cond ssNpcIsDown 0x0092
      cond ssNpcIsInViewCone 0x0092 /not,and
      cond ssNpcIsActive 0x0092 /and
    then
      ssNpcDisable 0x0092
    endif
    if
      cond ssNpcIsDown 0x0093
      cond ssNpcIsInViewCone 0x0093 /not,and
      cond ssNpcIsActive 0x0093 /and
    then
      ssNpcDisable 0x0093
    endif
    if
      cond ssNpcIsDown 0x0094
      cond ssNpcIsInViewCone 0x0094 /not,and
      cond ssNpcIsActive 0x0094 /and
    then
      ssNpcDisable 0x0094
    endif
    if
      cond ssNpcIsDown 0x0095
      cond ssNpcIsInViewCone 0x0095 /not,and
      cond ssNpcIsActive 0x0095 /and
    then
      ssNpcDisable 0x0095
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x0096
      cond ssNpcIsInViewCone 0x0096 /not,and
      cond ssNpcIsActive 0x0096 /and
    then
      ssNpcDisable 0x0096
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x0097
      cond ssNpcIsInViewCone 0x0097 /not,and
      cond ssNpcIsActive 0x0097 /and
    then
      ssNpcDisable 0x0097
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x0098
      cond ssNpcIsInViewCone 0x0098 /not,and
      cond ssNpcIsActive 0x0098 /and
    then
      ssNpcDisable 0x0098
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x0099
      cond ssNpcIsInViewCone 0x0099 /not,and
      cond ssNpcIsActive 0x0099 /and
    then
      ssNpcDisable 0x0099
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x009A
      cond ssNpcIsInViewCone 0x009A /not,and
      cond ssNpcIsActive 0x009A /and
    then
      ssNpcDisable 0x009A
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssNpcTeleportToPoint 0x00C4 #5
      ssNpcSurrender 0x00C4 #1
      ssBoxEnable #77
      ssNpcEnable 0x00C4
    endif
    end
  endevent
  event 3 0x0071
    ssNpcEnable 0x008D
    ssNpcEnable 0x008E
    end
  endevent
  event 3 0x0070
    ssNpcDisable 0x008D
    ssNpcDisable 0x008E
    end
  endevent
  event 3 0x0027
    ssNpcEnable 0x00A1
    end
  endevent
  event 3 0x0026
    ssNpcDisable 0x00A1
    end
  endevent
  event 3 0x0029
    ssNpcEnable 0x00A2
    end
  endevent
  event 3 0x0028
    ssNpcDisable 0x00A2
    end
  endevent
  event 3 0x006E
    ssNpcEnable 0x00A1
    ssNpcEnable 0x00A2
    end
  endevent
  event 3 0x006C
    ssNpcDisable 0x00A1
    ssNpcDisable 0x00A2
    end
  endevent
  event 3 0x006F
    ssNpcEnable 0x00A1
    ssNpcEnable 0x00A2
    end
  endevent
  event 3 0x006D
    ssNpcDisable 0x00A1
    ssNpcDisable 0x00A2
    end
  endevent
  event 25 0x00A2
    ssNpcDestinationPoint 0x00A2 #5
    end
  endevent
  event 9 0x00A2
    ssNpcStop 0x00A2
    ssNpcCrouch 0x00A2 #1
    ssNpcSetFireMode 0x00A2 #3
    end
  endevent
  event 3 0x0022
    if
      cond ssNpcIsDown 0x009A /not
    then
      ssNpcEnable 0x009A
    endif
    end
  endevent
  event 3 0x0023
    if
      cond ssNpcIsDown 0x009A /not
    then
      ssNpcEnable 0x009A
    endif
    end
  endevent
  event 3 0x0024
    if
      cond ssNpcIsDown 0x009A /not
    then
      ssNpcEnable 0x009A
    endif
    end
  endevent
  event 3 0x0025
    if
      cond ssNpcIsDown 0x009A /not
    then
      ssNpcEnable 0x009A
    endif
    end
  endevent
  event 3 0x001F
    ssNpcDisable 0x009A
    end
  endevent
  event 3 0x0020
    ssNpcDisable 0x009A
    end
  endevent
  event 3 0x0021
    ssNpcDisable 0x009A
    end
  endevent
  event 3 0x004E
    ssNpcEnable 0x00C5
    end
  endevent
  event 4 0x004E
    ssNpcDisable 0x00C5
    end
  endevent
  event 3 0x004F
    ssNpcEnable 0x00C6
    end
  endevent
  event 4 0x004F
    ssNpcDisable 0x00C6
    end
  endevent
  event 3 0x0050
    ssNpcEnable 0x00C7
    end
  endevent
  event 4 0x0050
    ssNpcDisable 0x00C7
    end
  endevent
  event 3 0x0051
    ssNpcEnable 0x00C8
    end
  endevent
  event 4 0x0051
    ssNpcDisable 0x00C8
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    ssNpcEnable 0x0088
    ssNpcSetAwareness 0x0088 #0
    ssNpcForcePath 0x0088 #1
    end
  endevent
  event 3 0x0016
    ssNpcEnable 0x0088
    end
  endevent
  event 4 0x0016
    ssNpcDisable 0x0088
    end
  endevent
  event 3 0x0030
    if
      cond ssNpcIsDown 0x00A9 /not
    then
      ssNpcEnable 0x00A9
    endif
    end
  endevent
  event 4 0x0030
    ssNpcDisable 0x00A9
    end
  endevent
  event 3 0x0033
    ssBoxDisable #51
    ssBoxEnable #49
    ssBoxEnable #50
    end
  endevent
  event 3 0x0031
    ssBoxDisable #49
    ssBoxDisable #50
    if
      cond ssNpcIsDown 0x00A9 /not
    then
      ssNpcCrouch 0x00A9 #1
      ssNpcCASAction 0x00A9 0x0058
      ssNpcChangeWeapon 0x00A9 #0
      ssNpcSetTarget 0x00A9 0x00BB
      ssGobjEnable 0x00BC
    endif
    end
  endevent
  event 33 0x00BC
    ssXAPlayGobjLow #123 0x00A9
    subtitle_wait .words 0x4D22 0x6E61 0x6575 0x2C6C 0x6320 0x6527 0x7473 0x7420 0x696F 0x3F20 0x4A20 0x2065 0x7573 0x7369 0x7420 0x6D6F 0x8262 0x6520 0x2074 0x656A 0x7320 0x6975 0x2073 0x6173 0x656C 0x656D 0x746E 0x6120 0x6F6D 0x6863 0x2EE9 0x5320 0x726F 0x2D73 0x6F6D 0x2069 0x6564 0x6C20 0x2CE0 0x6A20 0x2065 0x2774 0x6E65 0x7020 0x6972 0x2065 0x2221 0x6D00
    end
  endevent
  event 34 0x00BC
    ssXAStop #0
    ssTimerSet #0 0x03E8
    end
  endevent
  event 8 0x0000
    ssBoxEnable #50
    end
  endevent
  event 3 0x0032
    ssBoxDisable #49
    ssBoxDisable #50
    if
      cond ssNpcIsDown 0x00A9 /not
    then
      ssNpcCrouch 0x00A9 #1
      ssNpcCASAction 0x00A9 0x0058
      ssNpcChangeWeapon 0x00A9 #0
      ssNpcSetTarget 0x00A9 0x00BB
      ssGobjEnable 0x00BD
    endif
    end
  endevent
  event 33 0x00BD
    ssXAPlayGobjLow 0x00D3 0x00A9
    subtitle_wait .words 0x4D22 0x6E61 0x6575 0x2C6C 0x7420 0x2075 0x7365 0x7220 0x7665 0x6E65 0x2075 0x203F 0x7554 0x6120 0x2073 0x6D61 0x6E65 0x2082 0x6564 0x2073 0x6573 0x6F63 0x7275 0x2073 0x203F 0x614D 0x6A20 0x6D61 0x6562 0x6520 0x7473 0x6320 0x7361 0xE973 0x2065 0x2221 0x7400
    end
  endevent
  event 34 0x00BD
    ssXAStop #0
    end
  endevent
  tail 0x203F
  leftover 0x61207554
endscript

script FACESWAPPING
  flags 0x01002201
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x3043
  start 0x4BC
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcSetTexture 0x008D #0
    ssNpcSetTexture 0x008E #1
    ssNpcSetTexture 0x008F #2
    ssNpcSetTexture 0x0090 #3
    ssNpcSetTexture 0x0091 #4
    ssNpcSetTexture 0x0092 #5
    ssNpcSetTexture 0x0093 #6
    ssNpcSetTexture 0x0094 #7
    ssNpcSetTexture 0x0095 #8
    ssNpcSetTexture 0x0096 #9
    ssNpcSetTexture 0x0097 #0
    ssNpcSetTexture 0x0098 #1
    ssNpcSetTexture 0x0099 #2
    ssNpcSetTexture 0x009A #3
    ssNpcSetTexture 0x009B #4
    ssNpcSetTexture 0x009C #5
    ssNpcSetTexture 0x009D #6
    ssNpcSetTexture 0x009E #7
    ssNpcSetTexture 0x009F #8
    ssNpcSetTexture 0x00A0 #9
    ssNpcSetTexture 0x00A1 #0
    ssNpcSetTexture 0x00A2 #1
    ssNpcSetTexture 0x00A3 #2
    ssNpcSetTexture 0x00A4 #3
    ssNpcSetTexture 0x00A5 #4
    ssNpcSetTexture 0x00A6 #5
    ssNpcSetTexture 0x00A7 #6
    ssNpcSetTexture 0x00A8 #7
    ssNpcSetTexture 0x00A9 #8
    ssNpcSetTexture 0x00C3 #10
    ssNpcSetTexture 0x00C4 #10
    ssNpcSetTexture 0x00C5 #10
    ssNpcSetTexture 0x00C6 #10
    ssNpcSetTexture 0x00C7 #10
    ssNpcSetTexture 0x00C8 #10
    ssNpcSetTexture 0x0088 #11
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #9
    ssVarSet #0 THIS
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #0
    ssVarSet #1 THIS
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #1
    ssVarSet #2 THIS
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #2
    ssVarSet #3 THIS
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #3
    ssVarSet #4 THIS
    end
  endevent
  event 6 0x0005
    ssNpcSetTexture THIS #4
    ssVarSet #5 THIS
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #5
    ssVarSet #6 THIS
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #6
    ssVarSet #7 THIS
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #7
    ssVarSet #8 THIS
    end
  endevent
  event 6 0x0009
    ssNpcSetTexture THIS #8
    ssVarSet #9 THIS
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #9
    ssVarSet #10 THIS
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #0
    ssVarSet #11 THIS
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #1
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #2
    ssVarSet #13 THIS
    end
  endevent
  event 6 0x000E
    ssNpcSetTexture THIS #3
    ssVarSet #14 THIS
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #4
    ssVarSet #15 THIS
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #5
    ssVarSet #16 THIS
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #6
    ssVarSet #17 THIS
    end
  endevent
  event 6 0x0012
    ssNpcSetTexture THIS #7
    ssVarSet #18 THIS
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #9
    end
  endevent
  event 6 0x0015
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0016
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0017
    ssNpcSetTexture THIS #2
    ssVarSet #23 THIS
    end
  endevent
  event 6 0x0018
    ssNpcSetTexture THIS #3
    ssVarSet #24 THIS
    end
  endevent
  event 6 0x0019
    ssNpcSetTexture THIS #4
    ssVarSet #25 THIS
    end
  endevent
  event 6 0x001A
    ssNpcSetTexture THIS #5
    ssVarSet #26 THIS
    end
  endevent
  event 6 0x001B
    ssNpcSetTexture THIS #6
    ssVarSet #27 THIS
    end
  endevent
  event 6 0x001C
    ssNpcSetTexture THIS #7
    ssVarSet #28 THIS
    end
  endevent
  event 6 0x001D
    ssNpcSetTexture THIS #8
    ssVarSet #29 THIS
    end
  endevent
  event 6 0x001E
    ssNpcSetTexture THIS #9
    ssVarSet #30 THIS
    end
  endevent
  event 6 0x001F
    ssNpcSetTexture THIS #0
    ssVarSet #31 THIS
    end
  endevent
  event 14 0x2000
    ssDo #1
    end
  endevent
  event 14 0x2001
    ssDo #1
    end
  endevent
  event 14 0x2002
    ssDo #1
    end
  endevent
  event 14 0x2003
    ssDo #1
    end
  endevent
  event 14 0x2004
    ssDo #1
    end
  endevent
  event 14 0x2005
    ssDo #1
    end
  endevent
  event 14 0x2006
    ssDo #1
    end
  endevent
  event 14 0x2007
    ssDo #1
    end
  endevent
  event 14 0x2008
    ssDo #1
    end
  endevent
  event 14 0x2009
    ssDo #1
    end
  endevent
  event 14 0x200A
    ssDo #1
    end
  endevent
  event 14 0x200B
    ssDo #1
    end
  endevent
  event 14 0x200C
    ssDo #1
    end
  endevent
  event 14 0x200D
    ssDo #1
    end
  endevent
  event 14 0x200E
    ssDo #1
    end
  endevent
  event 14 0x200F
    ssDo #1
    end
  endevent
  event 14 0x2010
    ssDo #1
    end
  endevent
  event 14 0x2011
    ssDo #1
    end
  endevent
  event 14 0x2012
    ssDo #1
    end
  endevent
  event 14 0x2013
    ssDo #1
    end
  endevent
  event 14 0x2014
    ssDo #1
    end
  endevent
  event 14 0x2015
    ssDo #1
    end
  endevent
  event 14 0x2016
    ssDo #1
    end
  endevent
  event 14 0x2017
    ssDo #1
    end
  endevent
  event 14 0x2018
    ssDo #1
    end
  endevent
  event 14 0x2019
    ssDo #1
    end
  endevent
  event 14 0x201A
    ssDo #1
    end
  endevent
  event 14 0x201B
    ssDo #1
    end
  endevent
  event 14 0x201C
    ssDo #1
    end
  endevent
  event 14 0x201D
    ssDo #1
    end
  endevent
  event 14 0x201E
    ssDo #1
    end
  endevent
  event 14 0x201F
    ssDo #1
    end
  endevent
  event 8 0x0000
    ssVarSet #32 0x0000
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0020 0x0000
      cond ssVarIsEqual 0x0021 0x0000 /and
    then
      ssVarSet #32 0x0001
      ssVarSet #33 0x0001
      ssTimerSet #0 0x0190
      ssXAPlayLow 0x0210
    endif
    if
      cond ssVarIsEqual 0x0020 0x0000
      cond ssVarIsEqual 0x0021 0x0001 /and
    then
      ssVarSet #32 0x0001
      ssVarSet #33 0x0002
      ssTimerSet #0 0x0190
      ssXAPlayLow 0x01F6
    endif
    if
      cond ssVarIsEqual 0x0020 0x0000
      cond ssVarIsEqual 0x0021 0x0002 /and
    then
      ssVarSet #32 0x0001
      ssVarSet #33 0x0003
      ssTimerSet #0 0x0190
      ssXAPlayLow 0x01C0
    endif
    if
      cond ssVarIsEqual 0x0020 0x0000
      cond ssVarIsEqual 0x0021 0x0003 /and
    then
      ssVarSet #32 0x0001
      ssVarSet #33 0x0000
      ssTimerSet #0 0x0190
      ssXAPlayLow 0x01E5
    endif
    end
  endevent
  leftover 0x00000000
endscript

script REGULATEDEATH
  flags 0x00FF0001
  start events +0
  event 40 0x00C3
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00C4
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00C5
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00C6
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00C7
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00C8
    ssCmd1E #2 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script SOUNDSTUFF
  flags 0x00000401
  data 0x0000 0x0000 0x0000 0x0000
  start event 14
  event 1 0x0000
    ssCmd4B #36
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssCmd4B #12
    endif
    ssCmd4B #36
    end
  endevent
  event 3 0x0061
    ssDo #0
    end
  endevent
  event 3 0x0062
    ssDo #0
    end
  endevent
  event 3 0x0063
    ssDo #0
    end
  endevent
  event 3 0x0064
    ssDo #0
    end
  endevent
  event 3 0x0065
    ssDo #0
    end
  endevent
  event 3 0x0066
    ssDo #0
    end
  endevent
  event 3 0x0067
    ssDo #0
    end
  endevent
  event 3 0x0068
    ssDo #0
    end
  endevent
  event 3 0x0069
    ssDo #0
    end
  endevent
  event 3 0x0058
    ssDo #1
    end
  endevent
  event 3 0x0059
    ssDo #1
    end
  endevent
  event 3 0x005A
    ssDo #1
    end
  endevent
  event 3 0x005B
    ssDo #1
    end
  endevent
  event 3 0x005C
    ssDo #1
    end
  endevent
  event 3 0x005D
    ssDo #1
    end
  endevent
  event 3 0x005E
    ssDo #1
    end
  endevent
  event 3 0x005F
    ssDo #1
    end
  endevent
  event 3 0x0060
    ssDo #1
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0001
      ssCmd4B #12
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssVarSet #3 0x0000
      ssCmd4D #12
    endif
    end
  endevent
  event 13 0x0000
    ssCmd4D #47
    end
  endevent
  event 13 0x0001
    ssCmd4D #47
    end
  endevent
  event 13 0x0002
    ssCmd4D #47
    end
  endevent
  event 13 0x0003
    ssCmd4D #47
    end
  endevent
  event 13 0x0004
    ssCmd4D #47
    end
  endevent
  event 13 0x0005
    ssCmd4D #47
    end
  endevent
  event 13 0x0006
    ssCmd4D #47
    end
  endevent
  event 13 0x0007
    ssCmd4D #47
    end
  endevent
  event 13 0x0008
    ssCmd4D #47
    end
  endevent
  event 13 0x0009
    ssCmd4D #47
    end
  endevent
  event 13 0x000A
    ssCmd4D #47
    end
  endevent
  event 13 0x000B
    ssCmd4D #47
    end
  endevent
  event 13 0x000C
    ssCmd4D #47
    end
  endevent
  event 13 0x000D
    ssCmd4D #47
    end
  endevent
  event 13 0x000E
    ssCmd4D #47
    end
  endevent
  event 13 0x000F
    ssCmd4D #47
    end
  endevent
  event 13 0x0010
    ssCmd4D #47
    end
  endevent
  event 13 0x0011
    ssCmd4D #47
    end
  endevent
  event 13 0x0012
    ssCmd4D #47
    end
  endevent
  event 13 0x0013
    ssCmd4D #47
    end
  endevent
  event 13 0x0014
    ssCmd4D #47
    end
  endevent
  event 13 0x0015
    ssCmd4D #47
    end
  endevent
  event 13 0x0016
    ssCmd4D #47
    end
  endevent
  tail 0x0007
  leftover 0xFF004DAF
endscript

script SOUNDPARTONE
  flags 0x00000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 0 +126
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0001 0x0014
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssNpcIsDead 0x0001 /not,and
    then
      ssVarSet #0 0x0001
      ssCmd4C #47 0x0001
    endif
    if
      cond ssGabeIsNear 0x0001 0x0014 /not
      cond ssVarIsEqual 0x0000 0x0001 /and
      cond ssNpcIsDead 0x0001 /not,and
    then
      ssVarSet #0 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0002 0x0014
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssNpcIsDead 0x0002 /not,and
    then
      ssVarSet #1 0x0001
      ssCmd4C #47 0x0002
    endif
    if
      cond ssGabeIsNear 0x0002 0x0014 /not
      cond ssVarIsEqual 0x0001 0x0001 /and
      cond ssNpcIsDead 0x0002 /not,and
    then
      ssVarSet #1 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0003 0x0014
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssNpcIsDead 0x0003 /not,and
    then
      ssVarSet #2 0x0001
      ssCmd4C #47 0x0003
    endif
    if
      cond ssGabeIsNear 0x0003 0x0014 /not
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssNpcIsDead 0x0003 /not,and
    then
      ssVarSet #2 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0004 0x0014
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssNpcIsDead 0x0004 /not,and
    then
      ssVarSet #3 0x0001
      ssCmd4C #47 0x0004
    endif
    if
      cond ssGabeIsNear 0x0004 0x0014 /not
      cond ssVarIsEqual 0x0003 0x0001 /and
      cond ssNpcIsDead 0x0004 /not,and
    then
      ssVarSet #3 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0005 0x0014
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsDead 0x0005 /not,and
    then
      ssVarSet #4 0x0001
      ssCmd4C #47 0x0005
    endif
    if
      cond ssGabeIsNear 0x0005 0x0014 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
      cond ssNpcIsDead 0x0005 /not,and
    then
      ssVarSet #4 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0006 0x0014
      cond ssVarIsEqual 0x0005 0x0000 /and
      cond ssNpcIsDead 0x0006 /not,and
    then
      ssVarSet #5 0x0001
      ssCmd4C #47 0x0006
    endif
    if
      cond ssGabeIsNear 0x0006 0x0014 /not
      cond ssVarIsEqual 0x0005 0x0001 /and
      cond ssNpcIsDead 0x0006 /not,and
    then
      ssVarSet #5 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0007 0x0014
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssNpcIsDead 0x0007 /not,and
    then
      ssVarSet #6 0x0001
      ssCmd4C #47 0x0007
    endif
    if
      cond ssGabeIsNear 0x0007 0x0014 /not
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssNpcIsDead 0x0007 /not,and
    then
      ssVarSet #6 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0008 0x0014
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssNpcIsDead 0x0008 /not,and
    then
      ssVarSet #7 0x0001
      ssCmd4C #47 0x0008
    endif
    if
      cond ssGabeIsNear 0x0008 0x0014 /not
      cond ssVarIsEqual 0x0007 0x0001 /and
      cond ssNpcIsDead 0x0008 /not,and
    then
      ssVarSet #7 0x0000
      ssCmd4D #47
    endif
    end
  endevent
  leftover 0x01830004
endscript

script SOUNDPARTTWO
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 0 +110
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0009 0x0009
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssNpcIsDead 0x0009 /not,and
    then
      ssVarSet #0 0x0001
      ssCmd4C #47 0x0009
    endif
    if
      cond ssGabeIsNear 0x0009 0x0009 /not
      cond ssVarIsEqual 0x0000 0x0001 /and
      cond ssNpcIsDead 0x0009 /not,and
    then
      ssVarSet #0 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x000A 0x0014
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssNpcIsDead 0x000A /not,and
    then
      ssVarSet #1 0x0001
      ssCmd4C #47 0x000A
    endif
    if
      cond ssGabeIsNear 0x000A 0x0014 /not
      cond ssVarIsEqual 0x0001 0x0001 /and
      cond ssNpcIsDead 0x000A /not,and
    then
      ssVarSet #1 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x000B 0x0014
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssNpcIsDead 0x000B /not,and
    then
      ssVarSet #2 0x0001
      ssCmd4C #47 0x000B
    endif
    if
      cond ssGabeIsNear 0x000B 0x0014 /not
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssNpcIsDead 0x000B /not,and
    then
      ssVarSet #2 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x000C 0x0014
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsDead 0x000C /not,and
    then
      ssVarSet #4 0x0001
      ssCmd4C #47 0x000C
    endif
    if
      cond ssGabeIsNear 0x000C 0x0014 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
      cond ssNpcIsDead 0x000C /not,and
    then
      ssVarSet #4 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x000D 0x0014
      cond ssVarIsEqual 0x0005 0x0000 /and
      cond ssNpcIsDead 0x000D /not,and
    then
      ssVarSet #5 0x0001
      ssCmd4C #47 0x000D
    endif
    if
      cond ssGabeIsNear 0x000D 0x0014 /not
      cond ssVarIsEqual 0x0005 0x0001 /and
      cond ssNpcIsDead 0x000D /not,and
    then
      ssVarSet #5 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x000E 0x0014
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssNpcIsDead 0x000E /not,and
    then
      ssVarSet #6 0x0001
      ssCmd4C #47 0x000E
    endif
    if
      cond ssGabeIsNear 0x000E 0x0014 /not
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssNpcIsDead 0x000E /not,and
    then
      ssVarSet #6 0x0000
      ssCmd4D #47
    endif
    end
  endevent
  leftover 0x4DAF0000
endscript

script SOUNDPARTTHREE
  flags 0x00000901
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 0 +142
  event 0 0x0000
    if
      cond ssGabeIsNear 0x000F 0x0014
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssNpcIsDead 0x000F /not,and
    then
      ssVarSet #0 0x0001
      ssCmd4C #47 0x000F
    endif
    if
      cond ssGabeIsNear 0x000F 0x0014 /not
      cond ssVarIsEqual 0x0000 0x0001 /and
      cond ssNpcIsDead 0x000F /not,and
    then
      ssVarSet #0 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0010 0x0014
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssNpcIsDead 0x0010 /not,and
    then
      ssVarSet #1 0x0001
      ssCmd4C #47 0x0010
    endif
    if
      cond ssGabeIsNear 0x0010 0x0014 /not
      cond ssVarIsEqual 0x0001 0x0001 /and
      cond ssNpcIsDead 0x0010 /not,and
    then
      ssVarSet #1 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0011 0x0014
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssNpcIsDead 0x0011 /not,and
    then
      ssVarSet #2 0x0001
      ssCmd4C #47 0x0011
    endif
    if
      cond ssGabeIsNear 0x0011 0x0014 /not
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssNpcIsDead 0x0011 /not,and
    then
      ssVarSet #2 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0012 0x0014
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssNpcIsDead 0x0012 /not,and
    then
      ssVarSet #3 0x0001
      ssCmd4C #47 0x0012
    endif
    if
      cond ssGabeIsNear 0x0012 0x0014 /not
      cond ssVarIsEqual 0x0003 0x0001 /and
      cond ssNpcIsDead 0x0012 /not,and
    then
      ssVarSet #3 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0013 0x0014
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsDead 0x0013 /not,and
    then
      ssVarSet #4 0x0001
      ssCmd4C #47 0x0013
    endif
    if
      cond ssGabeIsNear 0x0013 0x0014 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
      cond ssNpcIsDead 0x0013 /not,and
    then
      ssVarSet #4 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0014 0x0014
      cond ssVarIsEqual 0x0005 0x0000 /and
      cond ssNpcIsDead 0x0014 /not,and
    then
      ssVarSet #5 0x0001
      ssCmd4C #47 0x0014
    endif
    if
      cond ssGabeIsNear 0x0014 0x0014 /not
      cond ssVarIsEqual 0x0005 0x0001 /and
      cond ssNpcIsDead 0x0014 /not,and
    then
      ssVarSet #5 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0015 0x0014
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssNpcIsDead 0x0015 /not,and
    then
      ssVarSet #6 0x0001
      ssCmd4C #47 0x0015
    endif
    if
      cond ssGabeIsNear 0x0015 0x0014 /not
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssNpcIsDead 0x0015 /not,and
    then
      ssVarSet #6 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0016 0x0014
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssNpcIsDead 0x0016 /not,and
    then
      ssVarSet #7 0x0001
      ssCmd4C #47 0x0016
    endif
    if
      cond ssGabeIsNear 0x0016 0x0014 /not
      cond ssVarIsEqual 0x0007 0x0001 /and
      cond ssNpcIsDead 0x0016 /not,and
    then
      ssVarSet #7 0x0000
      ssCmd4D #47
    endif
    if
      cond ssGabeIsNear 0x0000 0x0014
      cond ssVarIsEqual 0x0008 0x0000 /and
      cond ssNpcIsDead 0x0000 /not,and
    then
      ssVarSet #8 0x0001
      ssCmd4C #47 0x0000
    endif
    if
      cond ssGabeIsNear 0x0000 0x0014 /not
      cond ssVarIsEqual 0x0008 0x0001 /and
      cond ssNpcIsDead 0x0000 /not,and
    then
      ssVarSet #8 0x0000
      ssCmd4D #47
    endif
    end
  endevent
  tail 0x0003
  leftover 0x95C00001
endscript

script XASTUFF
  flags 0x00FF0001
  start events +0
  event 3 0x0077
    ssBoxDisable #119
    ssXARadio #90 0x0000
    end
  endevent
  event 5 0x005A
    ssCheckpoint #0
    end
  endevent
  event 3 0x0078
    ssBoxDisable #120
    ssXAPlayLow 0x00DF
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +4
  event 1 0x0000
    ssGobjEnable 0x00E1
    end
  endevent
  event 33 0x00E1
    ssXARadio #5 0x0001
    end
  endevent
  event 34 0x00E1
    ssXAStop #0
    ssScriptEnable #23
    ssScriptEnable #2
    ssScriptEnable #1
    ssScriptEnable #16
    ssScriptEnable #14
    ssScriptEnable #15
    ssScriptEnable #12
    ssScriptEnable #10
    ssScriptEnable #3
    ssScriptDisable #24
    end
  endevent
  tail 0xFF00
  leftover 0x00E1E20E
endscript

script LEVEL
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 2 +1
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssBoxDisable #62
    ssGobjHide 0x00F1
    ssGobjHide 0x00F2
    ssScriptEnable #17
    ssScriptEnable #18
    ssScriptEnable #19
    ssScriptEnable #20
    ssScriptEnable #21
    ssScriptEnable #22
    ssNpcSetHeadAimingTarget 0x00A9 0x00BB
    ssNpcSetTarget 0x00A9 0x00BB
    ssNpcCrouch 0x00A9 #1
    ssNpcCASAction 0x00A9 0x0058
    ssNpcCASAction #99 0x005A
    end
  endevent
  event 16 0x0000
    ssNpcSetTarget 0x00A9 0x00BB
    ssNpcSetHeadAimingTarget 0x00A9 0x00BB
    ssNpcCrouch 0x00A9 #1
    ssNpcCASAction 0x00A9 0x0058
    ssNpcCASAction #99 0x005A
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssScriptEnable #24
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 10 0x00C0
    ssCmd4B #0
    ssGobjHide 0x00EF
    ssGobjShow 0x00F1
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssScriptEnable #9
    end
  endevent
  event 3 0x0040
    ssBoxDisable #64
    ssScriptEnable #7
    end
  endevent
  event 3 0x0014
    ssBoxDisable #20
    ssScriptEnable #4
    end
  endevent
  event 3 0x0036
    ssBoxDisable #54
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    end
  endevent
  leftover 0x00000000
endscript
