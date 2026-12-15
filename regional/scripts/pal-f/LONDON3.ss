; LONDON3.SS: 15 level scripts (format: docs/LEVEL_SCRIPTS.md)

script FAKEGABECHANGEWEAPON
  flags 0x00010201
  data 0x002E 0x0000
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
      cond ssWeaponIsEqual 0x0001 0x0002
    then
      ssNpcChangeWeapon 0x8100 #2
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0003
    then
      ssNpcChangeWeapon 0x8100 #3
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0004
    then
      ssNpcChangeWeapon 0x8100 #4
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0005
    then
      ssNpcChangeWeapon 0x8100 #5
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0006
    then
      ssNpcChangeWeapon 0x8100 #6
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0007
    then
      ssNpcChangeWeapon 0x8100 #7
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0008
    then
      ssNpcChangeWeapon 0x8100 #8
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0009
    then
      ssNpcChangeWeapon 0x8100 #9
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000A
    then
      ssNpcChangeWeapon 0x8100 #10
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000B
    then
      ssNpcChangeWeapon 0x8100 #11
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000C
    then
      ssNpcChangeWeapon 0x8100 #12
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000D
    then
      ssNpcChangeWeapon 0x8100 #13
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000E
    then
      ssNpcChangeWeapon 0x8100 #14
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x000F
    then
      ssNpcChangeWeapon 0x8100 #15
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0010
    then
      ssNpcChangeWeapon 0x8100 #16
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0011
    then
      ssNpcChangeWeapon 0x8100 #17
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0012
    then
      ssNpcChangeWeapon 0x8100 #18
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0013
    then
      ssNpcChangeWeapon 0x8100 #19
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0014
    then
      ssNpcChangeWeapon 0x8100 #20
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0015
    then
      ssNpcChangeWeapon 0x8100 #21
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0016
    then
      ssNpcChangeWeapon 0x8100 #22
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0017
    then
      ssNpcChangeWeapon 0x8100 #23
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0018
    then
      ssNpcChangeWeapon 0x8100 #24
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001A
    then
      ssNpcChangeWeapon 0x8100 #26
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001B
    then
      ssNpcChangeWeapon 0x8100 #27
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001C
    then
      ssNpcChangeWeapon 0x8100 #28
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001E
    then
      ssNpcChangeWeapon 0x8100 #30
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001F
    then
      ssNpcChangeWeapon 0x8100 #31
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0020
    then
      ssNpcChangeWeapon 0x8100 #32
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0021
    then
      ssNpcChangeWeapon 0x8100 #33
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0025
    then
      ssNpcChangeWeapon 0x8100 #37
    endif
    ssScriptDisable #0
    end
  endevent
  leftover 0xFE078100
endscript

script NIGELFAILSCRIPT
  flags 0x00000101
  data 0x0000 0x0000
  start events +16
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0049 0x0058 /not
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssGobjDamage #73 0x03E8
    endif
    end
  endevent
  leftover 0x0000C00F
endscript

script FINALCHANCE
  flags 0x02040801
  data 0x003B 0x003C 0x003D 0x003E 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 12
  event 1 0x0000
    ssCmd08 #1 0x0000
    ssCmd08 #1 0x0002
    ssCmd08 #0 0x0003
    ssNpcMakeRobber #74
    ssBoxEnable #22
    ssBoxEnable #19
    ssNpcCrouch 0x8400 #1
    ssNpcSetTarget 0x8400 0x004A
    ssNpcSetTarget #74 0x006D
    ssNpcSetAwareness #74 0x0002
    ssNpcSetFireMode #74 0x0003
    ssNpcSetMissFire 0x8400 #1
    ssTimerSet #0 0x03E8
    end
  endevent
  event 3 0x001B
    ssBoxDisable #27
    ssTimerSet #0 0x0002
    end
  endevent
  event 8 0x0000
    ssNpcSetTarget #74 0x004B
    ssNpcSetHeadShot #74 0x0001
    ssNpcSetTargetHitProbability #74 0x0003
    end
  endevent
  event 40 0x004A
    ssVarSet #4 0x0001
    ssTimerSet #1 0x0028
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8400 /all
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet #5 0x0063
      ssTimerSet #0 0x0001
    endif
    end
  endevent
  event 3 0x004B
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssVarSet #7 0x0063
      ssNpcDisable 0x8400
      ssGeneratorEnable #41
      ssGeneratorEnable #42
      ssGeneratorEnable #43
    endif
    ssVarSet #6 0x0001
    end
  endevent
  event 4 0x004B
    ssVarSet #6 0x0000
    ssNpcSetHitpoints #82 0x03E8
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssNpcEnable 0x8400
    ssNpcEnable #74
    ssNpcCrouch #74 0x0001
    ssNpcCrouch #60 0x0001
    ssNpcCrouch #62 0x0001
    ssBoxEnable #23
    ssBoxEnable #20
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    ssXARadio 0x00B8 #0
    end
  endevent
  event 3 0x0012
    ssBoxDisable #18
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssXARadio 0x00B8 #0
    end
  endevent
  event 3 0x0013
    ssBoxDisable #19
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssXARadio 0x00B8 #0
    end
  endevent
  event 3 0x0014
    ssBoxDisable #20
    ssCmd08 #2 0x0003
    end
  endevent
  event 13 0x0052
    ssCmd08 #4 0x0003
    ssTimerSet #1 0x0028
    end
  endevent
  event 8 0x0001
    ssGobjEnable #45
    end
  endevent
  leftover 0x00000000
endscript

script ISGABERUNNING
  flags 0x03FF0001
  timers 0 0 0
  start events +0
  event 1 0x0000
    ssNpcFakeSetFireMode #44 0x0003
    ssNpcFakeSetTarget #44 0x004B
    ssNpcFakeSetMissFire #44 0x0001
    ssTimerSet #1 0x0028
    ssTimerSet #0 0x0014
    ssTimerSet #2 0x0064
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssVarSet 0x8000 #0
      ssTimerSet #1 0x0028
      ssTimerSet #0 0x0014
      ssTimerSet #2 0x0064
    endif
    if
      cond ssVarIsEqual 0x8000 0x0002
    then
      ssTimerSet #1 0x0000
      ssTimerSet #0 0x0000
      ssTimerSet #2 0x0000
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0003
    then
      ssVarSet 0x8000 #0
      ssTimerSet #1 0x0028
      ssTimerSet #0 0x0014
      ssTimerSet #2 0x0064
    endif
    end
  endevent
  event 8 0x0000
    ssNpcFakeSetMissFire #44 0x0000
    end
  endevent
  event 8 0x0001
    end
  endevent
  event 8 0x0002
    end
  endevent
  event 3 0x0011
    ssNpcFakeSetFireMode #44 0x0000
    end
  endevent
  event 4 0x0011
    ssNpcFakeSetFireMode #44 0x0001
    end
  endevent
  tail 0x0005
  leftover 0x80008400
endscript

script NUKEGENS
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorBegone #0
    ssGeneratorBegone #1
    ssGeneratorBegone #2
    ssGeneratorBegone #3
    ssGeneratorBegone #4
    ssGeneratorBegone #5
    ssGeneratorBegone #6
    ssGeneratorBegone #7
    ssGeneratorBegone #8
    ssGeneratorBegone #9
    ssGeneratorBegone #10
    ssGeneratorBegone #11
    ssGeneratorBegone #12
    ssGeneratorBegone #13
    ssGeneratorBegone #14
    ssGeneratorBegone #15
    ssGeneratorBegone #16
    ssGeneratorBegone #17
    ssGeneratorBegone #18
    ssGeneratorBegone #19
    ssGeneratorBegone #20
    ssGeneratorBegone #21
    ssGeneratorBegone #22
    ssGeneratorBegone #23
    ssGeneratorBegone #24
    ssGeneratorBegone #25
    ssGeneratorBegone #26
    ssGeneratorBegone #27
    ssGeneratorBegone #28
    ssGeneratorBegone #29
    ssGeneratorBegone #30
    ssGeneratorBegone #31
    ssGeneratorBegone #32
    ssGeneratorBegone #33
    ssGeneratorBegone #34
    ssGeneratorBegone #35
    ssGeneratorBegone #36
    ssGeneratorBegone #37
    ssGeneratorBegone #38
    ssGeneratorBegone #39
    ssGeneratorBegone #40
    ssScriptDisable #4
    end
  endevent
  leftover 0x00000000
endscript

script TRAITORMOVIE
  flags 0x10FF0A01
  data 0x0051 0x0061 0x0062 0x0063 0x0064 0x0052 0x0065 0x0066 0x0067 0x0068
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start event 10 +3
  event 1 0x0000
    ssGobjEnable #24
    end
  endevent
  event 33 0x0018
    ssGobjSetDisableNever #73 0x0000
    ssLevelDisableGenerators #0
    ssScriptEnable #4
    ssLevelDisableNPCs #0
    ssTimerSet #0 0x03E8
    ssGabeTeleport #48 0x0011
    ssNpcActivateImmediate #46
    ssModelOp #4 0x002E
    ssScriptEnable #0
    ssNpcSetFireMode #46 0x0001
    ssNpcSetFireMode #47 0x0001
    ssNpcEnable #47
    ssNpcForcePath #47 0x0001
    ssNpcRun #46 0x0001
    ssNpcForcePath #46 0x0002
    ssGobjLookAt #47 0x002E
    end
  endevent
  event 34 0x0018
    ssXAStop #0
    ssModelOp #5 0x002E
    ssCmd4D #58
    ssNpcDisable #46
    ssNpcDisable #47
    ssGobjChangeData 0x8500 0x029A
    ssGobjSetDisableNever 0x8500 #0
    ssGobjHide 0x8500
    ssGobjDisable 0x8500
    ssGobjShow 0x8505
    ssGabeTeleport #48 0x0011
    ssTimerSet #14 0x0000
    ssGobjHide #78
    ssGobjHide #79
    ssCheckpoint #0
    ssScriptEnable #2
    ssScriptDisable #5
    end
  endevent
  event 9 0x002E
    if
      cond ssDATAIsEqual 0x0002
    then
      ssGobjLookAt #46 0x002F
      ssXAPlay #19
      ssTimerSet #12 0x00B4
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcWalk #47 0x0001
      ssNpcDestinationPoint #47 0x0002
      ssNpcForcePath #46 0x0005
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcCrouch #46 0x0001
      ssTimerSet #1 0x0028
      ssTimerSet #14 0x0014
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcCrouch #46 0x0001
      ssGobjLookAt #46 0x0051
      ssTimerSet #3 0x0028
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcRadio #46 0x0001
      ssXAPlay 0x0082
    endif
    end
  endevent
  event 8 0x000E
    ssCmd4C #43 0x004E
    ssGobjMessage #78 0x0012
    ssGobjMessage #79 0x0012
    end
  endevent
  event 8 0x000C
    ssTimerSet #13 0x00A0
    end
  endevent
  event 8 0x000D
    ssTimerSet #15 0x00C8
    ssNpcForcePath #46 0x0004
    end
  endevent
  event 8 0x0001
    ssGobjEnable #81
    ssTimerSet #2 0x0014
    end
  endevent
  event 8 0x0002
    ssNpcCrouch #46 0x0000
    ssNpcSetAwareness #46 0x0002
    ssNpcForcePath #46 0x0006
    end
  endevent
  event 8 0x0003
    ssNpcCrouch #46 0x0000
    ssNpcForcePath #46 0x0007
    end
  endevent
  event 9 0x002F
    if
      cond ssDATAIsEqual 0x0001
    then
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcCrouch #47 0x0001
      ssNpcForcePath #47 0x0002
    endif
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcCrouch #47 0x0001
      ssCmd4C #58 0x0051
      ssNpcDisable #47
    endif
    end
  endevent
  leftover 0x0000004B
endscript

script FIRSTPART
  flags 0x00FF0001
  start events +0
  leftover 0x00000000
endscript

script NIGELMOVEMENT
  flags 0x15001001
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  timerpad 0x004B
  start event 9 +33
  event 1 0x0000
    ssNpcEnable #73
    ssNpcStop #73
    ssNpcRun #73 0x0001
    end
  endevent
  event 16 0x0000
    end
  endevent
  event 40 0x0049
    ssVarSetRandom #0 0x0004
    ssVarInc #0
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlayLow 0x0180
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlayLow 0x01AC
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlayLow 0x00FA
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlayLow 0x021E
    endif
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x0019
    ssVarSet 0x8002 0x0063
    ssBoxDisable #25
    ssGobjEnable #63
    end
  endevent
  event 33 0x003F
    ssLevelDisableGenerators #0
    ssGeneratorDisable #0
    ssGeneratorBegone #0
    ssGeneratorDisable #1
    ssGeneratorBegone #1
    ssGeneratorDisable #2
    ssGeneratorBegone #2
    ssGeneratorDisable #3
    ssGeneratorBegone #3
    ssGeneratorDisable #4
    ssGeneratorBegone #4
    ssGeneratorDisable #5
    ssGeneratorBegone #5
    ssGeneratorDisable #6
    ssGeneratorBegone #6
    ssGeneratorDisable #7
    ssGeneratorBegone #7
    ssGeneratorDisable #8
    ssGeneratorBegone #8
    ssScriptEnable #4
    ssNpcFakeSetFireMode #44 0x0001
    ssNpcSetAwareness #73 0x0000
    ssGobjLookAt #73 0x004B
    ssGabeTeleport #67 0x0005
    ssTimerSet #0 0x000F
    end
  endevent
  event 8 0x0000
    ssNpcCrouch #73 0x0000
    ssNpcForcePath #73 0x002B
    ssXAPlay #63
    end
  endevent
  event 34 0x003F
    ssXAStop #0
    ssNpcFakeSetFireMode #44 0x0003
    ssScriptEnable #1
    ssTimerSet #0 0x0000
    ssNpcSetTargetNormal #73
    ssBoxEnable #32
    ssBoxEnable #33
    ssBoxEnable #34
    ssBoxEnable #35
    ssBoxEnable #36
    ssBoxEnable #37
    ssNpcSetAwareness #73 0x0002
    ssNpcRun #73 0x0001
    ssNpcForcePath #73 0x0001
    ssNpcSetCoverFire #73 0x0001
    ssCmd08 #0 0x0002
    ssCmd08 #4 0x0001
    end
  endevent
  event 9 0x0049
    if
      cond ssDATAIsEqual 0x002B
    then
      ssVarSet #2 0x0001
      ssGobjLookAt #73 0x004B
    endif
    if
      cond ssDATAIsEqual 0x0001
    then
      ssVarSet #3 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssVarSet #4 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssVarSet #5 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssTimerSet #2 0x003C
      ssVarSet #6 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000E
    then
      ssTimerSet #14 0x0096
      ssVarSet #7 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0012
    then
      ssVarSet #8 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssTimerSet #15 0x0096
      ssVarSet #9 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0018
    then
      ssVarSet #10 0x0001
    endif
    if
      cond ssDATAIsEqual 0x001D
    then
      ssVarSet #11 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0020
    then
      ssNpcSetHitpoints #73 0x01F4
      ssVarSet #12 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0024
    then
      ssNpcSetHitpoints #73 0x01F4
      ssVarSet #13 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0028
    then
      ssNpcSetHitpoints #73 0x01F4
      ssVarSet #14 0x0001
    endif
    end
  endevent
  event 8 0x0002
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssBoxIsInUse 0x0007 /and
    then
      ssVarSet #3 0x0063
      ssTimerSet #3 0x003C
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssVarIsEqual 0x0001 0x0001 /and
    then
      ssVarSet #4 0x0063
      ssTimerSet #4 0x0050
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #4 0x0063
      ssTimerSet #4 0x0050
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssVarSet #5 0x0063
      ssTimerSet #5 0x0050
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssVarSet #6 0x0063
      ssTimerSet #6 0x0028
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssBoxIsInUse 0x0008 /and
    then
      ssVarSet #7 0x0063
      ssTimerSet #14 0x0000
      ssTimerSet #19 0x0000
      ssTimerSet #7 0x0050
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssVarSet #8 0x0063
      ssTimerSet #8 0x0050
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssBoxIsInUse 0x0009 /and
    then
      ssVarSet #9 0x0063
      ssTimerSet #15 0x0000
      ssTimerSet #19 0x0000
      ssTimerSet #9 0x0050
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
      cond ssBoxIsInUse 0x000A /and
    then
      ssVarSet #10 0x0063
      ssTimerSet #16 0x0000
      ssTimerSet #19 0x0000
      ssTimerSet #10 0x0050
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssVarSet #11 0x0063
      ssTimerSet #11 0x0050
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
      cond ssBoxIsInUse 0x000B /and
    then
      ssVarSet #12 0x0063
      ssTimerSet #17 0x0000
      ssTimerSet #19 0x0000
      ssTimerSet #12 0x0050
    endif
    if
      cond ssVarIsEqual 0x000D 0x0001
      cond ssBoxIsInUse 0x000C /and
    then
      ssScriptDisable #1
      ssVarSet #13 0x0063
      ssTimerSet #18 0x0000
      ssTimerSet #19 0x0000
      ssTimerSet #13 0x0005
    endif
    if
      cond ssVarIsEqual 0x000E 0x0001
      cond ssBoxIsInUse 0x0006 /and
    then
      ssVarSet #14 0x0063
    endif
    end
  endevent
  event 8 0x0003
    ssNpcForcePath #73 0x0004
    ssXAPlayGobjLow 0x0168 0x0049
    end
  endevent
  event 8 0x0004
    ssNpcForcePath #73 0x0006
    ssXAPlayGobjLow 0x008F 0x0049
    end
  endevent
  event 8 0x0005
    ssNpcForcePath #73 0x0009
    end
  endevent
  event 8 0x0006
    ssNpcForcePath #73 0x000E
    end
  endevent
  event 8 0x0007
    ssNpcForcePath #73 0x0012
    ssXAPlayGobjLow 0x0155 0x0049
    end
  endevent
  event 8 0x0008
    ssNpcForcePath #73 0x0016
    end
  endevent
  event 8 0x0009
    ssNpcForcePath #73 0x0018
    end
  endevent
  event 8 0x000A
    ssNpcForcePath #73 0x001D
    end
  endevent
  event 8 0x000B
    ssNpcForcePath #73 0x0020
    end
  endevent
  event 8 0x000C
    ssNpcForcePath #73 0x0024
    end
  endevent
  event 8 0x000D
    ssBoxDisable #73
    ssTimerSet #20 0x0005
    ssNpcForcePath #73 0x0028
    end
  endevent
  event 8 0x000E
    ssXAPlayGobjLow 0x01C2 0x0049
    ssTimerSet #19 0x0096
    end
  endevent
  event 8 0x000F
    ssXAPlayGobjLow 0x01C2 0x0049
    ssTimerSet #19 0x0096
    end
  endevent
  event 8 0x0010
    ssXAPlayGobjLow 0x01C2 0x0049
    ssTimerSet #19 0x0096
    end
  endevent
  event 8 0x0011
    ssXAPlayGobjLow 0x01C2 0x0049
    ssTimerSet #19 0x0096
    end
  endevent
  event 8 0x0012
    ssXAPlayGobjLow 0x01C2 0x0049
    ssTimerSet #19 0x0096
    end
  endevent
  event 8 0x0013
    ssGobjDamage #73 0x03E8
    ssGobjDamage #73 0x03E8
    end
  endevent
  event 3 0x000D
    ssVarSet #1 0x0001
    end
  endevent
  event 3 0x000E
    ssVarSet #1 0x0000
    end
  endevent
  event 3 0x0010
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssBoxDisable #16
      ssNpcFakeSetTarget #44 0x004B
      ssNpcFakeSetFireMode #44 0x0003
      ssCmd08 #2 0x0001
    endif
    end
  endevent
  event 3 0x0057
    if
      cond ssObjectiveIsCompleted 0x0001
    then
      ssBoxDisable #87
      ssXAPlayGobjLow 0x019A 0x0049
    endif
    end
  endevent
  event 3 0x001C
    ssNpcFakeSetFireMode #44 0x0001
    end
  endevent
  event 4 0x001C
    ssNpcFakeSetFireMode #44 0x0003
    end
  endevent
  event 3 0x001D
    ssNpcFakeSetFireMode #44 0x0001
    end
  endevent
  event 4 0x001D
    ssNpcFakeSetFireMode #44 0x0003
    end
  endevent
  event 3 0x001E
    ssNpcFakeSetFireMode #44 0x0001
    end
  endevent
  event 4 0x001E
    ssNpcFakeSetFireMode #44 0x0003
    end
  endevent
  event 3 0x0049
    ssBoxDisable #73
    ssTimerSet #20 0x0001
    ssNpcForcePath #73 0x0028
    end
  endevent
  event 8 0x0014
    if
      cond ssNpcIsDown 0x0049 /not
    then
      ssScriptEnable #5
      ssScriptDisable #7
    endif
    end
  endevent
  tail 0x4749
  leftover 0x54524547
endscript

script ACTIVATION
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 7 +1
  event 1 0x0000
    ssBoxDisable #32
    ssBoxDisable #33
    ssBoxDisable #34
    ssBoxDisable #35
    ssBoxDisable #36
    ssBoxDisable #37
    end
  endevent
  event 6 0x002C
    ssVarSet #0 THIS
    ssNpcForcePath 0x2000 #3
    end
  endevent
  event 9 0x2000
    ssNpcMoveNormal 0x2000
    end
  endevent
  event 6 0x002D
    ssVarSet #1 THIS
    ssNpcForcePath 0x2001 #2
    end
  endevent
  event 9 0x2001
    ssNpcMoveNormal 0x2001
    end
  endevent
  event 6 0x002E
    ssVarSet #2 THIS
    ssNpcForcePath 0x2002 #1
    end
  endevent
  event 9 0x2002
    ssNpcMoveNormal 0x2002
    end
  endevent
  event 3 0x001F
    ssGeneratorEnable #0
    end
  endevent
  event 4 0x001F
    ssGeneratorDisable #0
    end
  endevent
  event 3 0x0020
    ssGeneratorEnable #1
    end
  endevent
  event 4 0x0020
    ssGeneratorDisable #1
    end
  endevent
  event 3 0x0021
    ssGeneratorEnable #2
    end
  endevent
  event 4 0x0021
    ssGeneratorDisable #2
    end
  endevent
  event 3 0x0022
    ssGeneratorEnable #3
    end
  endevent
  event 4 0x0022
    ssGeneratorDisable #3
    end
  endevent
  event 3 0x0023
    ssGeneratorEnable #4
    end
  endevent
  event 4 0x0023
    ssGeneratorDisable #4
    end
  endevent
  event 3 0x0024
    ssGeneratorEnable #5
    end
  endevent
  event 4 0x0024
    ssGeneratorDisable #5
    end
  endevent
  event 3 0x0025
    ssGeneratorEnable #6
    end
  endevent
  event 4 0x0025
    ssGeneratorDisable #6
    end
  endevent
  event 3 0x0026
    ssGeneratorEnable #7
    end
  endevent
  event 4 0x0026
    ssGeneratorDisable #7
    end
  endevent
  event 3 0x0027
    ssGeneratorEnable #8
    end
  endevent
  event 4 0x0027
    ssGeneratorDisable #8
    end
  endevent
  event 3 0x0028
    ssGeneratorEnable #9
    end
  endevent
  event 4 0x0028
    ssGeneratorDisable #9
    end
  endevent
  event 3 0x0029
    ssGeneratorEnable #10
    end
  endevent
  event 4 0x0029
    ssGeneratorDisable #10
    end
  endevent
  event 3 0x002A
    ssGeneratorEnable #11
    end
  endevent
  event 4 0x002A
    ssGeneratorDisable #11
    end
  endevent
  event 3 0x002B
    ssGeneratorEnable #12
    end
  endevent
  event 4 0x002B
    ssGeneratorDisable #12
    end
  endevent
  event 3 0x002C
    ssGeneratorEnable #13
    end
  endevent
  event 4 0x002C
    ssGeneratorDisable #13
    end
  endevent
  event 3 0x002D
    ssGeneratorEnable #14
    end
  endevent
  event 4 0x002D
    ssGeneratorDisable #14
    end
  endevent
  event 3 0x002E
    ssGeneratorEnable #15
    end
  endevent
  event 4 0x002E
    ssGeneratorDisable #15
    end
  endevent
  event 3 0x002F
    ssGeneratorEnable #16
    end
  endevent
  event 4 0x002F
    ssGeneratorDisable #16
    end
  endevent
  event 3 0x0030
    ssGeneratorEnable #17
    end
  endevent
  event 4 0x0030
    ssGeneratorDisable #17
    end
  endevent
  event 3 0x0031
    ssGeneratorEnable #18
    end
  endevent
  event 4 0x0031
    ssGeneratorDisable #18
    end
  endevent
  event 3 0x0032
    ssGeneratorEnable #19
    end
  endevent
  event 4 0x0032
    ssGeneratorDisable #19
    end
  endevent
  event 3 0x0033
    ssGeneratorEnable #20
    end
  endevent
  event 4 0x0033
    ssGeneratorDisable #20
    end
  endevent
  event 3 0x0034
    ssGeneratorEnable #20
    end
  endevent
  event 4 0x0034
    ssGeneratorDisable #20
    end
  endevent
  event 3 0x0035
    ssGeneratorEnable #21
    end
  endevent
  event 4 0x0035
    ssGeneratorDisable #21
    end
  endevent
  event 3 0x0036
    ssGeneratorEnable #22
    end
  endevent
  event 4 0x0036
    ssGeneratorDisable #22
    end
  endevent
  event 3 0x0037
    ssGeneratorEnable #23
    end
  endevent
  event 4 0x0037
    ssGeneratorDisable #23
    end
  endevent
  event 3 0x0038
    ssGeneratorEnable #24
    end
  endevent
  event 4 0x0038
    ssGeneratorDisable #24
    end
  endevent
  event 3 0x0039
    ssGeneratorEnable #25
    end
  endevent
  event 4 0x0039
    ssGeneratorDisable #25
    end
  endevent
  event 3 0x003A
    ssGeneratorEnable #26
    end
  endevent
  event 4 0x003A
    ssGeneratorDisable #26
    end
  endevent
  event 3 0x003B
    ssGeneratorEnable #27
    end
  endevent
  event 4 0x003B
    ssGeneratorDisable #27
    end
  endevent
  event 3 0x003C
    ssGeneratorEnable #28
    end
  endevent
  event 4 0x003C
    ssGeneratorDisable #28
    end
  endevent
  event 3 0x003D
    ssGeneratorEnable #29
    end
  endevent
  event 4 0x003D
    ssGeneratorDisable #29
    end
  endevent
  event 3 0x003E
    ssGeneratorEnable #30
    end
  endevent
  event 4 0x003E
    ssGeneratorDisable #30
    end
  endevent
  event 3 0x003F
    ssGeneratorEnable #31
    end
  endevent
  event 4 0x003F
    ssGeneratorDisable #31
    end
  endevent
  event 3 0x0040
    ssGeneratorEnable #32
    end
  endevent
  event 4 0x0040
    ssGeneratorDisable #32
    end
  endevent
  event 3 0x0041
    ssGeneratorEnable #33
    end
  endevent
  event 4 0x0041
    ssGeneratorDisable #33
    end
  endevent
  event 3 0x0042
    ssGeneratorEnable #34
    end
  endevent
  event 4 0x0042
    ssGeneratorDisable #34
    end
  endevent
  event 3 0x0043
    ssGeneratorEnable #35
    end
  endevent
  event 4 0x0043
    ssGeneratorDisable #35
    end
  endevent
  event 3 0x0044
    ssGeneratorEnable #36
    end
  endevent
  event 4 0x0044
    ssGeneratorDisable #36
    end
  endevent
  event 3 0x0045
    ssGeneratorEnable #37
    end
  endevent
  event 4 0x0045
    ssGeneratorDisable #37
    end
  endevent
  event 3 0x0046
    ssGeneratorEnable #38
    end
  endevent
  event 4 0x0046
    ssGeneratorDisable #38
    end
  endevent
  event 3 0x0047
    ssGeneratorEnable #39
    end
  endevent
  event 4 0x0047
    ssGeneratorDisable #39
    end
  endevent
  event 3 0x0048
    ssGeneratorEnable #40
    end
  endevent
  event 4 0x0048
    ssGeneratorDisable #40
    end
  endevent
  leftover 0x11A30043
endscript

script FACES
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcSetTexture #47 0x0005
    ssNpcSetTexture #73 0x0005
    ssNpcSetTexture #74 0x0005
    ssNpcSetTexture #59 0x0002
    ssNpcSetTexture #60 0x0002
    ssNpcSetTexture #61 0x0002
    ssNpcSetTexture #62 0x0002
    end
  endevent
  event 16 0x0000
    ssNpcSetTexture #47 0x0005
    ssNpcSetTexture #73 0x0005
    ssNpcSetTexture #74 0x0005
    ssNpcSetTexture #59 0x0002
    ssNpcSetTexture #60 0x0002
    ssNpcSetTexture #61 0x0002
    ssNpcSetTexture #62 0x0002
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0005
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0009
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0015
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0017
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0019
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x001B
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x001D
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x001F
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0021
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0023
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0025
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0027
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000E
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0012
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0016
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0018
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x001A
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x001C
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x001E
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0020
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0022
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0024
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0026
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0028
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0029
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x002A
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x002B
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x002C
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x002D
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x002E
    ssNpcSetTexture THIS #2
    end
  endevent
  leftover 0x00000000
endscript

script MOTIONSENSOR
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 0 +46
  event 0 0x0000
    if
      cond ssGabeIsRunning 0x0000 /not
      cond ssGabeIsWalking 0x0000 /not,and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0001
      ssVarSet 0x8000 #1
    endif
    if
      cond ssGabeIsRunning 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
      ssVarSet #2 0x0000
      ssVarSet 0x8000 #2
    endif
    if
      cond ssGabeIsWalking 0x0000
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet 0x8000 #3
    endif
    end
  endevent
  tail 0x0009
  leftover 0x00009980
endscript

script SUPPORTSTUFF
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssNpcSetHitpoints #44 0x03E8
    end
  endevent
  event 3 0x0053
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssBoxDisable #83
      ssNpcFakeSetFireMode #44 0x0001
      ssXARadio 0x00EA #0
    endif
    end
  endevent
  event 3 0x0055
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssBoxDisable #85
      ssXAPlayLow 0x0114
      ssCmd08 #2 0x0001
    endif
    end
  endevent
  event 3 0x0054
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssBoxDisable #84
      ssNpcFakeSetFireMode #44 0x0001
      ssXARadio 0x00EA #0
    endif
    end
  endevent
  event 3 0x0056
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssBoxDisable #86
      ssXAPlayLow 0x0114
      ssCmd08 #2 0x0001
    endif
    end
  endevent
  event 5 0x00EA
    ssNpcFakeSetFireMode #44 0x0003
    ssTimerSet #0 0x04B0
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssXAPlayLow 0x0114
      ssCmd08 #2 0x0001
    endif
    end
  endevent
  event 0 0x0000
    ssNpcSetHitpoints #44 0x03E8
    end
  endevent
  leftover 0x0005FE09
endscript

script SOUNDSTUFF
  flags 0x05000101
  data 0x0000 0x0000
  timers 0 0 0 0 0
  timerpad 0x444E
  start events +16
  event 1 0x0000
    ssCmd4B #12
    ssTimerSet #1 0x01F4
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x004C
    then
      ssCmd4C #58 0x0051
    endif
    ssCmd4B #12
    end
  endevent
  event 8 0x0001
    ssCmd4B #37
    ssTimerSet #3 0x0050
    end
  endevent
  event 8 0x0003
    ssCmd4D #37
    ssTimerSet #2 0x03E8
    end
  endevent
  event 8 0x0002
    ssCmd4B #38
    ssTimerSet #4 0x0050
    end
  endevent
  event 8 0x0004
    ssCmd4D #38
    ssTimerSet #1 0x03E8
    end
  endevent
  event 3 0x004C
    if
      cond ssNpcIsDead 0x0052 /not
    then
      ssCmd4C #58 0x0052
    endif
    end
  endevent
  event 4 0x004C
    ssCmd4D #58
    end
  endevent
  leftover 0x00424E52
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #25
    end
  endevent
  event 33 0x0019
    ssXARadio #38 0x0001
    end
  endevent
  event 34 0x0019
    if
      cond ssHARD 0x0000
    then
      ssGeneratorEnable #45
    endif
    ssXAStop #0
    ssGeneratorEnable #44
    ssGeneratorEnable #46
    ssScriptEnable #3
    ssScriptEnable #6
    ssScriptEnable #8
    ssScriptEnable #10
    ssScriptEnable #11
    ssScriptDisable #13
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0xD8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #9
    ssScriptEnable #12
    ssBoxDisable #15
    ssBoxDisable #22
    ssBoxDisable #19
    ssBoxDisable #23
    ssBoxDisable #20
    ssNpcInvulnerable #83
    ssNpcInvulnerable #82
    ssNpcInvulnerable #81
    ssNpcInvulnerable #44
    end
  endevent
  event 16 0x0000
    ssNpcInvulnerable #44
    ssNpcInvulnerable #83
    ssNpcInvulnerable #82
    ssNpcInvulnerable #81
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssScriptEnable #13
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 3 0x001A
    ssBoxDisable #26
    ssScriptEnable #7
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    end
  endevent
  leftover 0x00000000
endscript
