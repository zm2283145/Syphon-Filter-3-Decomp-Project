; SENATE.SS: 11 level scripts (format: docs/LEVEL_SCRIPTS.md)

script FAKEGABECHANGEWEAPON
  flags 0x00010201
  data 0x0021 0x0000
  start event 0 +30
  event 1 0x0000
    ssVarSetInfo #1 0x0000
    if
      cond ssWeaponIsEqual 0x0001 0x0000
    then
      ssNpcChangeWeapon 0x8100 #0
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0001
    then
      ssNpcChangeWeapon 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000D
    then
      ssNpcChangeWeapon 0x8100 #13
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000B
    then
      ssNpcChangeWeapon 0x8100 #11
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0005
    then
      ssNpcChangeWeapon 0x8100 #5
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001F
    then
      ssNpcChangeWeapon 0x8100 #31
    endif
    ssScriptDisable #0
    end
  endevent
  tail 0x8100
  leftover 0x0005FE07
endscript

script NPCFACETEXTURES
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcSetTexture #55 0x0000
    ssNpcSetTexture #17 0x0003
    ssNpcSetTexture #18 0x0003
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPS
  flags 0x02071501
  data 0x003A 0x003B 0x000B 0x000C 0x000D 0x000E 0x000F 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x2FC
  event 14 0x8700
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssVarSetRandom #7 0x0004
      ssVarInc #7
      ssDo #1
      ssVarSet #10 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssXAPlayLow 0x0168
    endif
    if
      cond ssVarIsEqual 0x0007 0x0002
    then
      ssXAPlayLow 0x0130
    endif
    if
      cond ssVarIsEqual 0x0007 0x0003
    then
      ssXAPlayLow 0x01D6
    endif
    if
      cond ssVarIsEqual 0x0007 0x0004
    then
      ssXAPlayLow 0x019A
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #10 0x0000
    end
  endevent
  event 6 0x0002
    ssVarSet #11 THIS
    end
  endevent
  event 6 0x0004
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0005
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0006
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0000
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0003
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0007
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0009
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x000A
    ssVarSet #12 THIS
    end
  endevent
  event 25 0x200B
    ssDo #0
    end
  endevent
  event 25 0x200C
    ssDo #0
    end
  endevent
  event 25 0x200D
    ssDo #0
    end
  endevent
  event 25 0x200E
    ssDo #0
    end
  endevent
  event 25 0x200F
    ssDo #0
    end
  endevent
  event 25 0x2010
    ssDo #0
    end
  endevent
  event 25 0x2011
    ssDo #0
    end
  endevent
  event 25 0x2012
    ssDo #0
    end
  endevent
  event 25 0x2013
    ssDo #0
    end
  endevent
  event 25 0x2014
    ssDo #0
    end
  endevent
  leftover 0x5453554A
endscript

script XAVALVE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    end
  endevent
  event 5 0x0009
    ssXAPlay 0x00E8
    end
  endevent
  event 5 0x00E8
    ssXAPlay #42
    end
  endevent
  event 5 0x002A
    ssXAPlay #39
    end
  endevent
  event 5 0x0027
    ssXAPlay #91
    end
  endevent
  event 5 0x005B
    ssXAPlay #36
    end
  endevent
  event 5 0x0024
    ssXAPlay #108
    end
  endevent
  event 5 0x006C
    ssXAPlay 0x0168
    end
  endevent
  event 5 0x0168
    ssXAPlay 0x0130
    end
  endevent
  event 5 0x0130
    ssXAPlay 0x01D6
    end
  endevent
  event 5 0x01D6
    ssXAPlay 0x019A
    end
  endevent
  event 5 0x019A
    ssXAPlay #116
    end
  endevent
  event 5 0x0074
    ssXAPlay #9
    end
  endevent
  tail 0x17DB
  leftover 0x6C50FC0D
endscript

script DUCTS
  flags 0x00FF0001
  start events +0
  event 3 0x0008
    ssBoxDisable #8
    ssBoxEnable #12
    ssGobjDamage #94 0x03E8
    ssGobjMessage #60 0x002C
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssBoxEnable #8
    ssGobjMessage #60 0x002D
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssBoxEnable #13
    ssGobjMessage #60 0x002C
    end
  endevent
  event 3 0x000D
    ssBoxDisable #13
    ssBoxEnable #9
    ssGobjMessage #60 0x002D
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssBoxEnable #14
    ssGobjDamage #91 0x03E8
    ssGobjMessage #60 0x002C
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssBoxEnable #10
    ssGobjMessage #60 0x002D
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssBoxEnable #15
    ssGobjMessage #60 0x002C
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssBoxEnable #11
    ssGobjMessage #60 0x002D
    end
  endevent
  leftover 0x00000000
endscript

script SUBWAY
  flags 0x02FF0801
  data 0x0047 0x0048 0x0049 0x004A 0x0047 0x0048 0x0049 0x004A
  timers 0 0
  start 0x140
  event 1 0x0000
    ssGobjSetActivationDist #55
    ssTimerSet #1 0x00C8
    ssGobjHide 0x8400
    end
  endevent
  event 8 0x0001
    ssXARadio #36 0x0000
    end
  endevent
  event 5 0x0024
    ssBoxEnable #19
    ssCmd08 #0 0x0003
    end
  endevent
  event 10 0x001D
    ssCmd4B #44
    ssGabeTeleport #67 0x0010
    ssGobjEnable #23
    end
  endevent
  event 33 0x0017
    ssGabeTeleport #67 0x0010
    ssCmd4B #43
    ssGobjSetDisableNever #55 0x0001
    ssNpcEnable #55
    ssNpcForcePath #55 0x0002
    ssXAPlay #108
    end
  endevent
  event 9 0x0037
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcSetAwareness #55 0x0002
      ssNpcSetHeadAimingTarget #55 0x0042
      ssNpcSetFireMode #55 0x0003
      ssNpcForcePath #55 0x0011
      ssTimerSet #0 0x001E
    endif
    end
  endevent
  event 8 0x0000
    ssGobjShow 0x8204
    ssGobjEnable #71
    ssCmd4C #47 0x0047
    end
  endevent
  event 34 0x0017
    ssXAStop #0
    ssGobjSetDisableNever #55 0x0000
    ssNpcDisable #55
    ssGeneratorSetMaxActive #9 0x0002
    ssGeneratorEnable #9
    ssCmd08 #4 0x0003
    end
  endevent
  event 3 0x0022
    ssBoxDisable #34
    ssGobjShow #73
    ssGobjEnable #73
    ssCmd4C #47 0x0049
    end
  endevent
  event 3 0x0014
    ssGobjEnable #30
    end
  endevent
  event 33 0x001E
    ssNpcActivateImmediate #33
    ssNpcSetAwareness #33 0x0002
    ssModelOp #4 0x0021
    ssScriptEnable #0
    ssNpcForcePath #33 0x0005
    end
  endevent
  event 34 0x001E
    ssGobjEnable #32
    ssModelOp #5 0x0021
    end
  endevent
  event 21 0x0047
    ssCmd4D #47
    ssGobjHide #71
    end
  endevent
  event 21 0x0048
    ssGobjHide #72
    end
  endevent
  event 21 0x0049
    ssCmd4D #47
    ssGobjHide #73
    ssGeneratorEnable #10
    ssGeneratorSetMaxActive #10 0x0002
    end
  endevent
  event 21 0x004A
    ssGobjHide #74
    end
  endevent
  leftover 0x00000000
endscript

script BOMBCODE
  flags 0x04000101
  data 0x0000 0x0000
  timers 0 0 0 0
  start event 1 +9
  event 1 0x0000
    ssVarSetRandom #0 0x0003
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #0
      ssVarSet #0 0x0064
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssBoxEnable #1
      ssVarSet #0 0x0064
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssBoxEnable #7
      ssVarSet #0 0x0064
    endif
    end
  endevent
  event 8 0x0000
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x0015
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssXARadio #39 0x0000
    endif
    end
  endevent
  event 10 0x0010
    ssDo #0
    end
  endevent
  event 10 0x0013
    ssDo #0
    end
  endevent
  event 10 0x0015
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssXARadio #91 0x0001
    end
  endevent
  event 5 0x005B
    ssCmd08 #4 0x0002
    ssTimerSet #3 0x0050
    end
  endevent
  event 8 0x0003
    ssNpcEnable #13
    ssNpcEnable #14
    ssNpcStop #14
    ssGobjMessage #22 0x0016
    ssCmd4B #4
    ssNpcForcePath #13 0x0006
    ssBoxEnable #31
    ssVarSet 0x8002 #1
    end
  endevent
  event 10 0x0016
    ssNpcMoveNormal #14
    ssNpcSetAwareness #14 0x0002
    ssNpcSetTarget #14 0x003C
    end
  endevent
  leftover 0x00617463
endscript

script HALLS
  flags 0x06050A01
  data 0x000B 0x0011 0x0012 0x0011 0x0012 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start events +160
  event 1 0x0000
    ssDo #0
    ssGeneratorEnable #2
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0010
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssGeneratorEnable #2
    else
      ssGeneratorDisable #2
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
      ssBoxDisable #16
      ssVarSet #8 0x0001
      ssBoxEnable #17
      ssBoxEnable #18
      ssGeneratorDisable #2
      ssVarSet #6 0x0000
    endif
    if
      cond ssGeneratorIsDead 0x0005
    then
      ssGeneratorEnable #6
    endif
    if
      cond ssGeneratorIsDead 0x0004
      cond ssGeneratorIsDead 0x0006 /and
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #7 0x0001
      ssTimerSet #4 0x0028
    endif
    end
  endevent
  event 8 0x0004
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssGobjEnable #3
    endif
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssGobjEnable #0
    endif
    end
  endevent
  event 33 0x0000
    ssGabeTeleport #61 0x0002
    ssGeneratorDeactivate #4
    ssGeneratorDeactivate #5
    ssGeneratorDeactivate #6
    ssNpcSetHeadAimingTarget #17 0x003C
    ssNpcSetHeadAimingTarget #18 0x003C
    ssNpcSurrender 0x8203 #0
    ssXAPlay 0x012F
    ssTimerSet #3 0x0032
    end
  endevent
  event 8 0x0003
    ssNpcSetTargetNormal 0x8203
    ssNpcMoveNormal 0x8203
    ssNpcRun 0x8203 #1
    ssNpcForcePath #17 0x0007
    ssNpcForcePath #18 0x0005
    end
  endevent
  event 34 0x0000
    ssXAStop #0
    ssNpcDisable 0x8203
    ssCmd08 #4 0x0001
    ssVarSet 0x8001 #1
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    ssBoxDisable #27
    ssScriptDisable #7
    end
  endevent
  event 33 0x0003
    ssGabeTeleport #61 0x0002
    ssGeneratorDeactivate #4
    ssGeneratorDeactivate #5
    ssGeneratorDeactivate #6
    ssNpcSetHeadAimingTarget #17 0x003C
    ssNpcSetHeadAimingTarget #18 0x003C
    ssNpcSurrender 0x8203 #0
    ssXAPlay #42
    ssTimerSet #1 0x006E
    end
  endevent
  event 8 0x0001
    ssTimerSet #2 0x006E
    end
  endevent
  event 5 0x002A
    ssNpcSetTargetNormal 0x8203
    ssNpcMoveNormal 0x8203
    ssNpcRun 0x8203 #1
    ssNpcForcePath #17 0x0007
    ssNpcForcePath #18 0x0005
    end
  endevent
  event 34 0x0003
    ssXAStop #0
    ssCmd08 #0 0x0002
    ssNpcDisable 0x8203
    ssCmd08 #4 0x0001
    ssVarSet 0x8001 #1
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    ssBoxDisable #27
    ssScriptDisable #7
    end
  endevent
  event 6 0x0002
    ssVarInc #6
    end
  endevent
  event 6 0x0004
    ssNpcSetTarget THIS #60
    end
  endevent
  event 6 0x0005
    ssNpcSetTarget THIS #60
    end
  endevent
  event 6 0x0006
    ssNpcSetTarget THIS #60
    end
  endevent
  event 11 0x0000
    ssGobjSetDisableNever 0x8300 #1
    ssGobjSetActivationDist 0x8300
    ssNpcActivateImmediate 0x8300
    ssNpcStop 0x8300
    ssNpcSetFireMode 0x8300 #1
    ssNpcSurrender #17 0x0001
    ssNpcSurrender #18 0x0001
    ssNpcSetHeadAimingTarget #17 0x000B
    ssNpcSetHeadAimingTarget #18 0x000B
    ssNpcSetHeadAimingTarget #11 0x0011
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssBoxEnable #23
    ssGeneratorDisable #2
    ssGobjSetDisableNever 0x8300 #0
    ssNpcDisable 0x8300
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssBoxEnable #22
    ssGeneratorEnable #2
    ssDo #0
    end
  endevent
  event 3 0x0011
    ssBoxEnable #16
    ssVarSet #8 0x0000
    ssBoxDisable #17
    ssBoxDisable #18
    end
  endevent
  event 3 0x0012
    ssBoxEnable #16
    ssVarSet #8 0x0000
    ssBoxDisable #17
    ssBoxDisable #18
    end
  endevent
  event 25 0x000B
    ssNpcSetTarget #11 0x0011
    ssNpcSetFireMode #11 0x0003
    ssNpcSetTargetHitProbability #11 0x0003
    ssNpcSetHeadShot #11 0x0001
    end
  endevent
  event 40 0x000B
    ssNpcEnable #12
    ssNpcSetAwareness #12 0x0002
    ssNpcSetTarget #12 0x0011
    ssNpcSetFireMode #12 0x0003
    ssNpcSetHeadShot #12 0x0001
    ssNpcSetTargetHitProbability #12 0x0003
    end
  endevent
  event 40 0x0011
    ssNpcSetTarget #11 0x0012
    ssNpcSetTarget #12 0x0012
    ssCmd08 #2 0x0001
    end
  endevent
  event 10 0x0014
    ssCmd4C #36 0x0032
    ssGobjMessage #50 0x0016
    ssTimerSet #5 0x0050
    ssGobjHide #51
    ssCheckpoint #0
    ssBoxDisable #23
    ssBoxDisable #18
    ssBoxDisable #16
    ssBoxEnable #26
    ssBoxEnable #27
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    end
  endevent
  event 8 0x0005
    ssCmd4D #36
    ssCmd4C #37 0x0032
    ssGobjHide #50
    ssVarSet 0x8000 #1
    end
  endevent
  event 6 0x0000
    ssNpcSetTarget THIS #60
    end
  endevent
  event 6 0x0001
    ssNpcSetTarget THIS #60
    end
  endevent
  event 3 0x001A
    ssDo #1
    end
  endevent
  event 3 0x001B
    ssGeneratorBegone #0
    ssGeneratorBegone #1
    end
  endevent
  event 11 0x0001
    ssGeneratorDisable #0
    ssGeneratorDisable #1
    ssBoxDisable #26
    ssNpcEnable 0x8203
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssBoxEnable #5
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssBoxEnable #6
    ssTimerSet #0 0x0064
    ssXARadio 0x00E8 #0
    end
  endevent
  event 3 0x0006
    ssBoxDisable #6
    ssBoxEnable #5
    ssTimerSet #0 0x0000
    end
  endevent
  event 8 0x0000
    ssCmd08 #2 0x0001
    end
  endevent
  leftover 0x00051992
endscript

script ACTIVATION
  flags 0x00020301
  data 0x003A 0x003B 0x0000 0x0000
  start event 0 +46
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0002
    then
      ssGeneratorDisable #7
      ssVarSet #2 0x0000
    endif
    if
      cond ssVarIsEqual 0x8002 0x0001
      cond ssVarIsEqual 0x8001 0x0001 /and
    then
      ssScriptDisable #6
      ssVarSet 0x8002 0x0064
      ssScriptEnable #5
    endif
    if
      cond ssNpcIsDown 0x003A
      cond ssNpcIsInViewCone 0x003A /not,and
      cond ssNpcIsActive 0x003A /and
    then
      ssNpcDisable #58
    endif
    if
      cond ssNpcIsDown 0x003B
      cond ssNpcIsInViewCone 0x003B /not,and
      cond ssNpcIsActive 0x003B /and
    then
      ssNpcDisable #59
    endif
    if
      cond ssNpcIsDown 0x000D
      cond ssNpcIsInViewCone 0x000D /not,and
      cond ssNpcIsActive 0x000D /and
    then
      ssNpcDisable #13
    endif
    if
      cond ssNpcIsDown 0x000E
      cond ssNpcIsInViewCone 0x000E /not,and
      cond ssNpcIsActive 0x000E /and
    then
      ssNpcDisable #14
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssGobjHide #50
      ssGobjHide #51
    endif
    if
      cond ssBoxIsInUse 0x0018
    then
      ssCmd4C #5 0x0041
    endif
    end
  endevent
  event 3 0x0018
    ssCmd4C #5 0x0041
    end
  endevent
  event 4 0x0018
    ssCmd4D #5
    end
  endevent
  event 3 0x001C
    ssNpcEnable 0x8200
    ssXAPlayGobjLow #116 0x003A
    ssNpcStop 0x8200
    end
  endevent
  event 25 0x003A
    ssXAStop #0
    ssNpcMoveNormal #58
    ssNpcSetTargetNormal #58
    ssCmd4B #48
    if
      cond ssNpcIsDown 0x003B
    then
      ssXAPlayGobjLow 0x01D6 #58
    else
      ssXAPlayGobjLow 0x0130 #58
    endif
    end
  endevent
  event 25 0x003B
    ssXAStop #0
    ssCmd4B #48
    ssNpcMoveNormal #59
    ssNpcSetTargetNormal #59
    if
      cond ssNpcIsDown 0x003A
    then
      ssXAPlayGobjLow 0x01D6 #59
    endif
    end
  endevent
  event 4 0x001C
    end
  endevent
  event 3 0x0019
    ssGeneratorEnable #3
    end
  endevent
  event 4 0x0019
    ssGeneratorDisable #3
    end
  endevent
  event 10 0x0009
    ssGabeAddAmmo #15 0x0004
    end
  endevent
  event 10 0x000A
    ssGabeAddAmmo #15 0x0004
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssBoxDisable #31
    ssBoxEnable #29
    ssGeneratorEnable #7
    ssGeneratorSetMaxActive #7 0x0002
    end
  endevent
  event 3 0x001F
    ssBoxDisable #30
    ssBoxDisable #31
    ssBoxEnable #29
    ssGeneratorEnable #7
    ssGeneratorSetMaxActive #7 0x0002
    end
  endevent
  event 6 0x0007
    ssVarInc #2
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssBoxEnable #30
    ssGeneratorDisable #7
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssBoxEnable #31
    endif
    end
  endevent
  event 3 0x0021
    ssNpcEnable #15
    ssBoxDisable #33
    ssBoxEnable #32
    end
  endevent
  event 3 0x0020
    ssBoxDisable #32
    ssBoxEnable #33
    end
  endevent
  event 10 0x0044
    ssGabeAddAmmo #31 0x0001
    ssCmd4B #48
    if
      cond ssHARD 0x0000
    then
    endif
    end
  endevent
  event 3 0x0002
    ssGobjShow #52
    end
  endevent
  event 4 0x0002
    ssGobjHide #52
    end
  endevent
  event 13 0x005C
    ssGobjHide #52
    ssBoxDisable #2
    end
  endevent
  event 3 0x0003
    ssGobjShow #53
    end
  endevent
  event 4 0x0003
    ssGobjHide #53
    end
  endevent
  event 13 0x005D
    ssGobjHide #53
    ssBoxDisable #3
    end
  endevent
  leftover 0x0021C306
endscript

script TRUELEVELSTART
  flags 0x00FF0201
  data 0x0034 0x0035
  start 0x78
  event 1 0x0000
    ssGobjEnable #56
    ssGobjHide 0x8200
    end
  endevent
  event 33 0x0038
    ssXARadio #9 0x0000
    end
  endevent
  event 34 0x0038
    ssXAStop #0
    ssScriptEnable #8
    ssScriptEnable #4
    ssScriptEnable #7
    ssScriptEnable #1
    ssScriptEnable #6
    ssScriptEnable #2
    ssCmd08 #0 0x0001
    ssScriptDisable #9
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000401
  data 0x0000 0x0000 0x0000 0x0000
  start 0xB4
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssScriptEnable #9
      ssVarSet #3 0x0001
    endif
    end
  endevent
  tail 0x4F42
  leftover 0x5547424D
endscript
