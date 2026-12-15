; SNOWCAMP.SS: 21 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000201
  data 0x0000 0x0000
  start event 1 +21
  event 1 0x0000
    ssModelOp #0 0x0001
    ssModelOp #1 0x003C
    ssVarSet #0 0x0001
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet 0x8007 #0
      ssModelOp #3 0x0079
      ssModelOp #1 0x003C
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet 0x8007 #0
      ssModelOp #3 0x003C
      ssModelOp #1 0x0079
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8007 0x0001
    then
      ssVarSet 0x8007 #0
      ssModelOp #3 0x0079
      ssModelOp #2 0x003C
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x8007 0x0002
    then
      ssVarSet 0x8007 #0
      ssModelOp #3 0x003C
      ssModelOp #2 0x0079
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
    endif
    end
  endevent
  leftover 0x0005FE0F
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
    ssNpcSetTexture #85 0x0000
    ssNpcSetTexture #23 0x0001
    ssNpcSetTexture #28 0x0000
    ssNpcSetTexture #29 0x0001
    ssNpcSetTexture #0 0x0003
    ssNpcSetTexture #2 0x0004
    ssNpcSetTexture #3 0x0005
    ssNpcSetTexture #4 0x0006
    ssNpcSetTexture #14 0x0007
    ssNpcSetTexture #15 0x0008
    ssNpcSetTexture #16 0x0009
    ssNpcSetTexture #17 0x000A
    ssNpcSetTexture #18 0x000B
    ssNpcSetTexture #22 0x0002
    ssNpcSetTexture #57 0x0005
    ssNpcSetTexture #58 0x0006
    ssNpcSetTexture #63 0x0007
    ssNpcSetTexture #64 0x0008
    ssNpcSetTexture #90 0x0009
    ssNpcSetTexture #91 0x000A
    ssNpcSetTexture #92 0x000B
    ssNpcSetTexture #93 0x0004
    ssNpcSetTexture #94 0x0003
    ssNpcSetTexture #95 0x0005
    ssNpcSetTexture #105 0x0003
    ssNpcSetTexture #106 0x0006
    ssNpcSetTexture #107 0x0007
    ssNpcSetTexture #108 0x0008
    ssNpcSetTexture #109 0x0009
    ssNpcSetTexture 0x0086 #10
    ssNpcSetTexture 0x0087 #11
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPSSPOOKS
  flags 0x02050C01
  data 0x007F 0x0080 0x0081 0x0082 0x0083 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x1D0
  event 14 0x8500
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSetRandom #5 0x0005
      ssVarInc #5
      ssDo #1
      ssVarSet #8 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssXAPlayLow 0x017D
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
    then
      ssXAPlayLow 0x017E
    endif
    if
      cond ssVarIsEqual 0x0005 0x0003
    then
      ssXAPlayLow 0x01A6
    endif
    if
      cond ssVarIsEqual 0x0005 0x0004
    then
      ssXAPlayLow 0x0126
    endif
    if
      cond ssVarIsEqual 0x0005 0x0005
    then
      ssXAPlayLow 0x01AB
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #8 0x0000
    end
  endevent
  event 6 0x0000
    ssVarSet #9 THIS
    end
  endevent
  event 6 0x0001
    ssVarSet #10 THIS
    end
  endevent
  event 25 0x2009
    ssDo #0
    end
  endevent
  event 25 0x200A
    ssDo #0
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPSREDNECKS
  flags 0x02101701
  data 0x0002 0x0003 0x0004 0x005C 0x005D 0x006C 0x006D 0x0086 0x0087 0x0039 0x000E 0x000F 0x0010 0x0011 0x0012 0x0069 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x348
  event 14 0x9000
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0013 0x0000
    then
      ssVarSetRandom #16 0x0005
      ssVarInc #16
      ssDo #1
      ssVarSet #19 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0010 0x0001
    then
      ssXAPlayLow 0x0217
    endif
    if
      cond ssVarIsEqual 0x0010 0x0002
    then
      ssXAPlayLow 0x0217
    endif
    if
      cond ssVarIsEqual 0x0010 0x0003
    then
      ssXAPlayLow 0x0218
    endif
    if
      cond ssVarIsEqual 0x0010 0x0004
    then
      ssXAPlayLow 0x01A5
    endif
    if
      cond ssVarIsEqual 0x0010 0x0005
    then
      ssXAPlayLow 0x01DE
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #19 0x0000
    end
  endevent
  leftover 0x0000264A
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00030401
  data 0x0019 0x001A 0x001B 0x0000
  start event 0 +62
  event 1 0x0000
    ssVarSetInfo #3 0x0000
    if
      cond ssWeaponIsEqual 0x0003 0x0000
    then
      ssNpcChangeWeapon 0x8300 #0
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0001
    then
      ssNpcChangeWeapon 0x8300 #1
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0002
    then
      ssNpcChangeWeapon 0x8300 #2
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0003
    then
      ssNpcChangeWeapon 0x8300 #3
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0004
    then
      ssNpcChangeWeapon 0x8300 #4
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0005
    then
      ssNpcChangeWeapon 0x8300 #5
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0006
    then
      ssNpcChangeWeapon 0x8300 #6
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0007
    then
      ssNpcChangeWeapon 0x8300 #7
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0008
    then
      ssNpcChangeWeapon 0x8300 #8
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0009
    then
      ssNpcChangeWeapon 0x8300 #9
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000A
    then
      ssNpcChangeWeapon 0x8300 #10
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000B
    then
      ssNpcChangeWeapon 0x8300 #11
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000C
    then
      ssNpcChangeWeapon 0x8300 #12
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000D
    then
      ssNpcChangeWeapon 0x8300 #13
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000E
    then
      ssNpcChangeWeapon 0x8300 #14
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x000F
    then
      ssNpcChangeWeapon 0x8300 #15
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0010
    then
      ssNpcChangeWeapon 0x8300 #16
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0011
    then
      ssNpcChangeWeapon 0x8300 #17
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0012
    then
      ssNpcChangeWeapon 0x8300 #18
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0013
    then
      ssNpcChangeWeapon 0x8300 #19
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0014
    then
      ssNpcChangeWeapon 0x8300 #20
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0015
    then
      ssNpcChangeWeapon 0x8300 #21
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0016
    then
      ssNpcChangeWeapon 0x8300 #22
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0017
    then
      ssNpcChangeWeapon 0x8300 #23
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0018
    then
      ssNpcChangeWeapon 0x8300 #24
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001A
    then
      ssNpcChangeWeapon 0x8300 #26
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001B
    then
      ssNpcChangeWeapon 0x8300 #27
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001C
    then
      ssNpcChangeWeapon 0x8300 #28
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001E
    then
      ssNpcChangeWeapon 0x8300 #30
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x001F
    then
      ssNpcChangeWeapon 0x8300 #31
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0020
    then
      ssNpcChangeWeapon 0x8300 #32
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0021
    then
      ssNpcChangeWeapon 0x8300 #33
    endif
    if
      cond ssWeaponIsEqual 0x0003 0x0025
    then
      ssNpcChangeWeapon 0x8300 #37
    endif
    ssScriptDisable #4
    end
  endevent
  leftover 0x0003A400
endscript

script STORM
  flags 0x030A0C01
  data 0x0069 0x006A 0x006B 0x0044 0x0045 0x0069 0x006A 0x006B 0x0044 0x0045 0x0000 0x0000
  timers 0 0 0
  start 0x1CC
  event 1 0x0000
    ssNpcEnable 0x8500
    ssNpcRun 0x8305 #1
    ssNpcMakeCopMean 0x8305
    ssNpcSetAwareness 0x8208 #2
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssTimerSet #0 0x0064
      ssVarSet #10 0x0064
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssVarSet #10 0x0064
      ssTimerSet #0 0x0064
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
    then
      ssNpcSetHeadShot #68 0x0001
      ssVarSet #10 0x0064
      ssTimerSet #0 0x0028
    endif
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssTimerSet #1 0x0064
      ssVarSet #11 0x0064
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssVarSet #11 0x0064
      ssTimerSet #1 0x0064
    endif
    if
      cond ssVarIsEqual 0x000B 0x0002
    then
      ssNpcSetHeadShot #69 0x0001
      ssVarSet #11 0x0064
      ssTimerSet #1 0x0028
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetHeadShot #68 0x0000
    ssVarSetRandom #10 0x0003
    end
  endevent
  event 8 0x0001
    ssNpcSetHeadShot #69 0x0000
    ssVarSetRandom #11 0x0003
    end
  endevent
  event 3 0x0024
    ssNpcSetFireMode 0x8208 #1
    ssBoxDisable #36
    ssBoxEnable #37
    end
  endevent
  event 3 0x0025
    ssNpcSetFireMode 0x8208 #0
    ssBoxDisable #37
    ssBoxEnable #36
    end
  endevent
  event 3 0x0009
    ssTimerSet #2 0x0014
    end
  endevent
  event 8 0x0002
    ssGobjEnable 0x008F
    ssNpcDisable 0x8500
    end
  endevent
  event 33 0x008F
    ssNpcActivateImmediate #27
    ssModelOp #4 0x001B
    ssGabeTeleport #82 0x0021
    ssScriptEnable #4
    ssNpcRun #27 0x0001
    end
  endevent
  event 34 0x008F
    ssNpcDisable #27
    ssModelOp #5 0x001B
    ssCmd4D #11
    ssGobjEnable #24
    end
  endevent
  leftover 0x00000000
endscript

script STEALTHYCAMP
  flags 0x00FF1501
  data 0x000E 0x000F 0x0010 0x0011 0x000E 0x000F 0x007F 0x0080 0x0084 0x0085 0x0081 0x0082 0x0083 0x000E 0x000F 0x0010 0x0011 0x0012 0x0081 0x0082 0x0083 0x0000
  start 0x300
  event 1 0x0000
    ssNpcEnable 0x8400
    ssNpcEnable #18
    ssNpcCrouch 0x8400 #1
    ssNpcCrouch #18 0x0001
    ssNpcStop 0x8400
    ssNpcStop #18
    ssNpcMakeCopMean 0x8400
    ssNpcMakeCopMean #18
    end
  endevent
  event 25 0x000E
    ssNpcCrouch #14 0x0000
    end
  endevent
  event 25 0x000F
    ssNpcCrouch #14 0x0000
    end
  endevent
  event 25 0x0010
    ssNpcCrouch #14 0x0000
    end
  endevent
  event 25 0x0011
    ssNpcCrouch #14 0x0000
    end
  endevent
  event 25 0x0012
    ssNpcCrouch #14 0x0000
    end
  endevent
  event 3 0x0017
    ssBoxEnable #5
    ssBoxDisable #23
    ssNpcEnable 0x8406
    ssNpcDisable 0x8400
    ssNpcDisable #18
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssBoxEnable #23
    ssNpcEnable 0x8400
    ssNpcEnable #18
    ssNpcDisable 0x8406
    end
  endevent
  event 3 0x0030
    ssBoxDisable #48
    ssBoxEnable #47
    ssNpcDisable #16
    end
  endevent
  event 3 0x002F
    ssBoxDisable #47
    ssBoxEnable #48
    ssNpcEnable #16
    end
  endevent
  event 3 0x0027
    ssVarSet 0x8004 #1
    ssBoxDisable #39
    ssBoxDisable #47
    ssBoxDisable #23
    ssBoxDisable #5
    ssNpcDisable 0x8400
    ssNpcEnable 0x830A
    ssNpcSetAwareness 0x830A #2
    ssNpcForcePath 0x0081 #4
    ssNpcForcePath 0x0082 #4
    ssNpcForcePath 0x0083 #4
    end
  endevent
  event 3 0x0028
    ssNpcDisable NPCS
    ssScriptEnable #5
    ssScriptDisable #6
    end
  endevent
  leftover 0x00000000
endscript

script DEADINDIAN
  flags 0x000D1101
  data 0x006C 0x006D 0x0086 0x0087 0x0039 0x0084 0x003A 0x007F 0x0080 0x007F 0x0080 0x0084 0x0085 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x274
  event 1 0x0000
    ssNpcEnable 0x8202
    ssNpcForcePath 0x0086 #6
    ssNpcForcePath 0x0087 #7
    ssNpcActivateImmediate 0x8204
    ssGobjSetActivationDist 0x0084
    ssGobjSetDisableNever 0x0084 #1
    ssNpcMakeCopMean #57
    ssNpcMakeCopMean #58
    ssNpcMakeCopMean 0x8202
    ssNpcStop #57
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsInViewCone 0x006C /not
      cond ssNpcIsInViewCone 0x006D /not,and
      cond ssVarIsEqual 0x000D 0x0000 /and
    then
      ssNpcDisable 0x8200
      ssVarSet 0x8003 #1
      ssVarSet #13 0x0001
    endif
    if
      cond ssGabeIsNear 0x0039 0x000F
    then
      ssNpcSetTarget #57 0x004D
      ssNpcMoveNormal #57
    endif
    if
      cond ssGabeIsNear 0x0039 0x001E /not
    then
      ssNpcSetTargetNormal #57
      ssNpcDestinationPoint #57 0x0011
    endif
    if
      cond ssVarIsEqual 0x000F 0x0002
    then
      ssNpcEnable 0x8306
      ssNpcSetAwareness 0x8306 #2
      ssNpcSetFireMode 0x8306 #1
      ssNpcForcePath #58 0x0008
      ssNpcForcePath #127 0x0009
      ssNpcForcePath 0x0080 #9
      ssNpcSetTarget #127 0x003A
      ssNpcSetTarget 0x0080 #58
      ssVarInc #15
    endif
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssScriptDisable #7
    endif
    if
      cond ssNpcIsDown 0x0084
      cond ssNpcIsInViewCone 0x0084 /not,and
      cond ssNpcIsActive 0x0084 /and
    then
      ssNpcDisable 0x0084
    endif
    end
  endevent
  event 16 0x0000
    ssGobjSetActivationDist 0x0084
    ssGobjSetDisableNever 0x0084 #1
    end
  endevent
  event 40 0x0084
    ssGobjSetActivationDist 0x0084
    ssGobjSetDisableNever 0x0084 #0
    end
  endevent
  event 40 0x003A
    ssNpcSetTargetNormal 0x8306
    ssNpcMoveNormal 0x8306
    ssNpcSetFireMode 0x8306 #0
    ssNpcSetTargetHitProbability 0x8306 #0
    end
  endevent
  event 9 0x0086
    ssNpcDisable 0x0086
    ssVarInc #15
    end
  endevent
  event 9 0x0087
    ssNpcDisable 0x0087
    ssVarInc #15
    end
  endevent
  event 9 0x0039
    ssNpcStop #57
    end
  endevent
  event 9 0x007F
    ssNpcStop #127
    ssNpcSetFireMode #127 0x0003
    end
  endevent
  event 9 0x0080
    ssNpcSetTargetHitProbability 0x8306 #3
    ssNpcStop 0x0080
    ssNpcSetFireMode 0x0080 #3
    end
  endevent
  event 3 0x0006
    ssCheckpoint #0
    ssBoxEnable #24
    ssNpcSetFireMode 0x8409 #1
    ssBoxDisable #6
    end
  endevent
  event 3 0x0018
    ssNpcSetFireMode 0x8204 #0
    ssBoxDisable #24
    ssBoxEnable #25
    end
  endevent
  event 3 0x0019
    ssNpcSetFireMode 0x8204 #1
    ssBoxEnable #24
    ssBoxDisable #25
    end
  endevent
  event 3 0x001A
    ssNpcDisable 0x8409
    ssBoxDisable #26
    ssBoxEnable #23
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssScriptEnable #6
      ssVarSet #16 0x0001
    endif
    end
  endevent
  leftover 0x00000000
endscript

script SEARCHPARTY
  flags 0x00FF0201
  data 0x006C 0x006D
  start event 4 +1
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssScriptDisable #8
    endif
    end
  endevent
  event 1 0x0000
    ssBoxEnable #35
    end
  endevent
  event 3 0x0023
    ssNpcEnable 0x8200
    ssNpcMakeCopMean 0x8200
    ssBoxDisable #35
    end
  endevent
  event 9 0x006C
    if
      cond ssDATAIsEqual 0x000E
    then
      ssNpcDisable #108
    endif
    end
  endevent
  event 9 0x006D
    if
      cond ssDATAIsEqual 0x0014
    then
      ssNpcDisable #109
    endif
    end
  endevent
  event 25 0x006C
    ssDo #0
    end
  endevent
  event 25 0x006D
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcForcePath #108 0x000E
    ssNpcForcePath #109 0x0014
    ssNpcSetTarget 0x8200 0x004D
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetFireMode 0x8200 #3
    end
  endevent
  event 3 0x0007
    ssBoxDisable #7
    ssCheckpoint #0
    ssScriptEnable #7
    ssVarSet 0x8005 #1
    ssScriptDisable #8
    end
  endevent
  tail 0xD904
  leftover 0x2880006C
endscript

script RETURNTOPOLE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable #30
    ssBoxEnable #38
    ssGeneratorSetMaxActive #0 0x0003
    ssGeneratorSetMaxActive #1 0x0002
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssVarSet 0x8000 #2
      ssBoxEnable #31
      ssBoxEnable #7
    endif
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssVarSet 0x8001 #2
      ssBoxEnable #32
      ssBoxEnable #7
    endif
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssVarSet 0x8002 #2
      ssBoxEnable #33
      ssBoxEnable #7
    endif
    if
      cond ssVarIsEqual 0x8005 0x0001
    then
      ssVarSet 0x8005 0x0064
      ssScriptDisable #9
    endif
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    end
  endevent
  event 3 0x0012
    ssCmd08 #2 0x0005
    end
  endevent
  event 10 0x0066
    ssCmd08 #4 0x0005
    ssGabeTeleport #13 0x000C
    ssGobjHide #54
    ssScriptEnable #8
    end
  endevent
  event 10 0x0067
    ssCmd08 #4 0x0005
    ssGabeTeleport #12 0x000C
    ssGobjHide #55
    ssScriptEnable #8
    end
  endevent
  event 10 0x0068
    ssCmd08 #4 0x0005
    ssGabeTeleport #11 0x000C
    ssGobjHide #56
    ssScriptEnable #8
    end
  endevent
  event 3 0x001E
    ssGeneratorEnable #0
    end
  endevent
  event 4 0x001E
    ssGeneratorDisable #0
    end
  endevent
  event 3 0x0026
    ssGeneratorEnable #1
    end
  endevent
  event 4 0x0026
    ssGeneratorDisable #1
    end
  endevent
  leftover 0x00000000
endscript

script OAKTONEPISODE
  flags 0x14FF0601
  data 0x001A 0x0016 0x0079 0x007A 0x003F 0x0040
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start event 8 +8
  event 1 0x0000
    ssXAPlay 0x0216
    end
  endevent
  event 5 0x0216
    ssNpcDisable 0x8204
    ssGobjEnable #71
    end
  endevent
  event 9 0x001A
    if
      cond ssDATAIsEqual 0x0003
    then
      ssTimerSet #2 0x0014
    endif
    end
  endevent
  event 9 0x0079
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcSetHeadAimingTarget #121 0x0030
    endif
    end
  endevent
  event 9 0x0030
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcSetHeadAimingTarget #48 0x001A
    endif
    end
  endevent
  event 33 0x0047
    ssGabeTeleport #80 0x0012
    ssScriptEnable #4
    ssNpcActivateImmediate 0x8400
    ssNpcInvulnerable #26
    ssModelOp #4 0x001A
    ssNpcSetAwareness 0x8400 #0
    ssNpcStop 0x8400
    ssNpcSurrender #22 0x0001
    ssNpcMakeCop #22
    ssNpcSetFireMode 0x8400 #1
    ssNpcCrouch #26 0x0001
    ssNpcSetHeadAimingTarget #121 0x0016
    ssNpcSetHeadAimingTarget #122 0x0016
    ssNpcSetHeadAimingTarget #22 0x0079
    ssXAPlay #22
    ssTimerSet #1 0x0064
    ssTimerSet #16 0x00E2
    ssTimerSet #18 0x0110
    end
  endevent
  event 8 0x0001
    ssNpcMoveNormal #26
    ssNpcSetHeadAimingTarget #26 0x0016
    ssNpcForcePath #26 0x0003
    end
  endevent
  event 8 0x0002
    ssNpcCrouch #26 0x0000
    end
  endevent
  event 8 0x0010
    ssNpcSetTarget #121 0x0016
    ssNpcSetAwareness #121 0x0002
    ssNpcSetHeadShot #121 0x0001
    ssNpcSetFireMode #121 0x0003
    ssNpcSetTargetHitProbability #121 0x0003
    end
  endevent
  event 40 0x0016
    ssNpcSetAwareness #121 0x0000
    ssNpcSetHeadShot #121 0x0000
    ssNpcSetFireMode #121 0x0000
    ssNpcSetTargetHitProbability #121 0x0000
    ssNpcSetTarget #121 0x001A
    ssNpcSetHeadAimingTarget #121 0x001A
    end
  endevent
  event 8 0x0012
    ssNpcEnable #48
    ssNpcMakeCop #48
    ssNpcMakeCop #26
    ssNpcStop #48
    ssNpcStop #121
    ssNpcSetAwareness #48 0x0000
    ssNpcChangeWeapon #26 0x0000
    ssTimerSet #4 0x0019
    end
  endevent
  event 8 0x0003
    ssNpcChangeWeapon #26 0x0000
    ssTimerSet #4 0x0019
    end
  endevent
  event 8 0x0004
    ssNpcMoveNormal 0x8400
    ssNpcSetTargetNormal 0x8400
    ssNpcMoveNormal #48
    ssDo #0
    ssNpcForcePath #121 0x0001
    ssNpcForcePath #26 0x0008
    ssNpcForcePath #48 0x0007
    ssNpcForcePath #121 0x0001
    ssTimerSet #5 0x015E
    end
  endevent
  event 8 0x0005
    ssNpcSetTarget #48 0x0079
    ssXAPlay #112
    end
  endevent
  event 5 0x0070
    ssNpcSurrender #26 0x0001
    ssTimerSet #8 0x001E
    end
  endevent
  event 8 0x0008
    ssNpcSetTarget #48 0x0079
    ssNpcSetAwareness #48 0x0002
    ssNpcSetTargetHitProbability #48 0x0003
    ssNpcSetHeadShot #48 0x0001
    ssNpcSetFireMode #48 0x0003
    ssTimerSet #19 0x000A
    ssNpcWalk #48 0x0001
    end
  endevent
  event 40 0x0079
    ssNpcSetTarget #48 0x007A
    end
  endevent
  event 8 0x0013
    ssNpcSetTarget #121 0x0030
    ssNpcSetFireMode #121 0x0003
    ssNpcSetTarget #122 0x0030
    ssNpcSetFireMode #122 0x0003
    ssNpcStop #122
    ssNpcSetAwareness #122 0x0002
    end
  endevent
  event 40 0x007A
    ssTimerSet #17 0x0028
    end
  endevent
  event 8 0x0011
    ssNpcSetFireMode #48 0x0001
    ssNpcForcePath #48 0x0008
    ssXAPlay #0
    ssTimerSet #10 0x0014
    end
  endevent
  event 8 0x0009
    ssNpcSetTarget #48 0x007A
    ssNpcSetAwareness #48 0x0002
    end
  endevent
  event 8 0x000A
    ssNpcSurrender #26 0x0000
    ssNpcSetTarget #48 0x001A
    ssNpcSetHeadAimingTarget #26 0x0030
    ssTimerSet #11 0x0064
    end
  endevent
  event 8 0x000B
    ssTimerSet #12 0x0078
    end
  endevent
  event 8 0x000C
    ssTimerSet #13 0x0050
    end
  endevent
  event 8 0x000D
    ssTimerSet #14 0x00A0
    end
  endevent
  event 8 0x000E
    ssTimerSet #15 0x0032
    end
  endevent
  event 8 0x000F
    end
  endevent
  event 11 0x0000
    ssNpcSetHeadAimingTarget #121 0x001A
    ssNpcSetHeadAimingTarget #122 0x001A
    ssNpcSetHeadAimingTarget #48 0x007A
    ssNpcSetHeadAimingTarget #26 0x007A
    end
  endevent
  event 5 0x0000
    ssNpcMoveNormal #48
    ssNpcRun #48 0x0001
    ssNpcSetTargetNormal #48
    ssNpcForcePath #48 0x0010
    end
  endevent
  event 18 0x0047
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssTimerSet #3 0x0000
    ssTimerSet #4 0x0000
    ssTimerSet #5 0x0000
    ssTimerSet #6 0x0000
    ssTimerSet #7 0x0000
    ssTimerSet #8 0x0000
    ssTimerSet #9 0x0000
    ssTimerSet #10 0x0000
    ssTimerSet #11 0x0000
    ssTimerSet #12 0x0000
    ssTimerSet #13 0x0000
    ssTimerSet #14 0x0000
    ssTimerSet #15 0x0000
    ssTimerSet #16 0x0000
    ssTimerSet #17 0x0000
    ssTimerSet #18 0x0000
    end
  endevent
  event 34 0x0047
    ssXAStop #0
    ssNpcMoveNormal #48
    ssNpcSetTargetNormal #48
    ssNpcForcePath #48 0x0010
    ssNpcDeath #121 0x0078
    ssNpcDeath #122 0x0078
    ssModelOp #5 0x001A
    ssNpcDisable #26
    ssNpcDisable #48
    ssNpcDisable #22
    ssGabeTeleport #81 0x0012
    ssCmd1E #1 0x0000
    ssCmd1E #0 0x0001
    ssBoxDisable #29
    ssBoxDisable #28
    ssBoxDisable #27
    ssScriptEnable #9
    ssScriptEnable #2
    ssCmd08 #0 0x0001
    ssCmd08 #0 0x0005
    ssCmd08 #4 0x0000
    ssScriptDisable #10
    end
  endevent
  leftover 0x00000000
endscript

script LINEATTACK2
  flags 0x00FF0201
  data 0x003F 0x0040
  start events +32
  event 0 0x0000
    if
      cond ssNpcIsDown 0x003F
      cond ssNpcIsDown 0x0040 /and
    then
      ssScriptDisable #11
    endif
    end
  endevent
  event 1 0x0000
    ssXARadio 0x00B9 #0
    end
  endevent
  event 3 0x001B
    ssNpcEnable 0x8200
    ssXAPlayGobjLow 0x01DE #63
    ssNpcSetAwareness 0x8200 #2
    end
  endevent
  event 3 0x001C
    ssNpcDisable 0x8200
    ssBoxDisable #28
    ssBoxEnable #29
    end
  endevent
  event 3 0x001D
    ssNpcEnable 0x8200
    ssBoxEnable #28
    ssBoxDisable #29
    end
  endevent
  tail 0x0040
  leftover 0xFF000C8B
endscript

script LINEATTACK
  flags 0x01FF0201
  data 0x003F 0x0040
  timers 0
  timerpad 0x424F
  start event 3 +4
  event 0 0x0000
    if
      cond ssNpcIsDown 0x003F
      cond ssNpcIsDown 0x0040 /and
    then
      ssScriptDisable #12
    endif
    end
  endevent
  event 1 0x0000
    ssXARadio 0x00B9 #0
    ssTimerSet #0 0x003C
    end
  endevent
  event 5 0x00B9
    ssNpcSetAwareness 0x8200 #2
    ssNpcMoveNormal 0x8200
    ssXAPlayGobjLow 0x01DE #63
    end
  endevent
  event 8 0x0000
    ssNpcSetAwareness 0x8200 #2
    ssNpcMoveNormal 0x8200
    end
  endevent
  event 3 0x001C
    ssNpcDisable 0x8200
    ssBoxDisable #28
    ssBoxEnable #29
    end
  endevent
  event 3 0x001D
    ssNpcEnable 0x8200
    ssBoxEnable #28
    ssBoxDisable #29
    end
  endevent
  leftover 0x0000C00A
endscript

script DEATHWALK
  flags 0x01050901
  data 0x001C 0x005A 0x005B 0x001C 0x001D 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 5 +8
  event 1 0x0000
    ssXAPlayGobj 0x01A4 #28
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x001C 0x0028
      cond ssNpcIsActive 0x001C /and
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssXAPlayGobj 0x00CE #28
      ssNpcMakeRobber #28
      ssVarSet #7 0x0064
    endif
    if
      cond ssGabeIsNear 0x001C 0x001E
      cond ssVarIsEqual 0x0005 0x0001 /and
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0001
      ssVarSet #5 0x0002
      ssNpcMoveNormal #28
      ssNpcSetAwareness #28 0x0002
      ssNpcSetTarget #28 0x004D
      ssNpcSetHeadShot #28 0x0001
      ssNpcSetFireMode #28 0x0000
      if
        cond ssNpcIsActive 0x001C
      then
        ssXAPlayGobjLow 0x01DA #28
      endif
    endif
    if
      cond ssGabeIsNear 0x001C 0x001E /not
      cond ssVarIsLessThan 0x0006 0x0003 /and
      cond ssVarIsEqual 0x0008 0x0001 /and
    then
      ssVarSet #8 0x0000
      ssVarSet #5 0x0001
      ssNpcDestinationPoint #28 0x000B
      ssNpcSetAwareness #28 0x0000
      ssNpcSetTargetNormal #28
      ssNpcSetFireMode #28 0x0001
      ssNpcSetHeadShot #28 0x0000
    endif
    if
      cond ssVarIsEqual 0x0006 0x0003
    then
      ssNpcSurrender #90 0x0001
      ssNpcSurrender #91 0x0001
      ssNpcChangeWeapon #28 0x0003
      ssNpcSetAwareness #28 0x0002
      ssNpcSetTarget #28 0x005A
      ssNpcSetTargetHitProbability #28 0x0003
      ssNpcSetHeadShot #28 0x0001
      ssNpcSetFireMode #28 0x0003
      ssVarSet 0x8006 0x0064
      ssVarSet #6 0x0004
    endif
    end
  endevent
  event 5 0x01A4
    if
      cond ssGabeIsNear 0x005A 0x0028
      cond ssNpcIsActive 0x005A /and
    then
      ssXAPlay 0x014D
    endif
    if
      cond ssGabeIsNear 0x005A 0x0028 /not
    then
      ssDo #0
      ssVarSet #7 0x0001
    endif
    end
  endevent
  event 5 0x014D
    ssVarSet #7 0x0001
    ssDo #0
    end
  endevent
  event 5 0x00CE
    ssTimerSet #0 0x0064
    end
  endevent
  event 40 0x001C
    ssNpcSurrender 0x8300 #0
    ssNpcCrouch 0x8300 #0
    ssNpcRun 0x8300 #1
    ssNpcDestinationPoint #90 0x0017
    ssNpcDestinationPoint #91 0x0017
    end
  endevent
  event 11 0x0000
    ssNpcMoveNormal 0x8300
    ssNpcSetTargetNormal 0x8300
    ssNpcCrouch 0x8300 #0
    ssNpcWalk #28 0x0001
    ssNpcSetAwareness 0x8300 #0
    ssNpcSetFireMode #28 0x0001
    ssNpcDestinationPoint #28 0x000B
    ssNpcForcePath #90 0x0008
    ssNpcForcePath #91 0x0007
    end
  endevent
  event 8 0x0000
    ssVarSet #5 0x0001
    end
  endevent
  event 40 0x005A
    if
      cond ssVarIsEqual 0x8006 0x0000
    then
      ssCmd1E #2 0x0000
      ssNpcSetTarget 0x8203 0x004D
      ssNpcSetFireMode 0x8203 #0
      ssNpcSetAwareness 0x8203 #2
      ssVarSet 0x8006 0x0064
    else
      ssNpcSetTarget #28 0x005B
    endif
    end
  endevent
  event 40 0x005B
    if
      cond ssVarIsEqual 0x8006 0x0000
    then
      ssCmd1E #2 0x0000
      ssNpcSetTarget 0x8203 0x004D
      ssNpcSetFireMode 0x8203 #0
      ssNpcSetAwareness 0x8203 #2
      ssVarSet 0x8006 0x0064
    else
      ssNpcSetAwareness #28 0x0000
      ssNpcMoveNormal #28
      ssNpcRun #28 0x0001
      ssNpcForcePath #28 0x0014
    endif
    end
  endevent
  event 9 0x005A
    if
      cond ssDATAIsEqual 0x0008
    then
      ssVarInc #6
    endif
    if
      cond ssDATAIsEqual 0x0017
    then
      ssNpcDisable #90
    endif
    end
  endevent
  event 9 0x005B
    if
      cond ssDATAIsEqual 0x0007
    then
      ssVarInc #6
    endif
    if
      cond ssDATAIsEqual 0x0017
    then
      ssNpcDisable #91
    endif
    end
  endevent
  event 9 0x001C
    if
      cond ssDATAIsEqual 0x000B
    then
      ssVarInc #6
      ssNpcStop #28
    endif
    if
      cond ssDATAIsEqual 0x0014
    then
      ssNpcDisable #28
      ssScriptDisable #13
    endif
    end
  endevent
  event 40 0x005A
    ssDo #1
    end
  endevent
  event 40 0x005B
    ssDo #1
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x8006 0x0000
    then
      ssCmd1E #2 0x0000
      ssNpcSetTarget 0x8203 0x004D
      ssNpcSetFireMode 0x8203 #0
      ssNpcSetAwareness 0x8203 #2
      ssVarSet 0x8006 0x0064
    endif
    end
  endevent
  leftover 0x28800028
endscript

script CRYFORHELP
  flags 0x06080E01
  data 0x001C 0x001D 0x005A 0x005B 0x001C 0x001D 0x005A 0x005B 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 13 +18
  event 1 0x0000
    ssNpcEnable 0x8400
    ssNpcMakeCop 0x8206
    ssNpcForcePath #28 0x0007
    ssNpcForcePath #29 0x0006
    ssNpcForcePath #90 0x0005
    ssNpcForcePath #91 0x0004
    ssNpcSetAwareness 0x8400 #0
    ssNpcSetFireMode 0x8400 #1
    ssNpcEnable #1
    ssGobjSetDisableNever #1 0x0001
    ssGobjSetActivationDist #1
    ssNpcStop #1
    ssNpcSetFireMode #1 0x0001
    ssNpcCrouch #1 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x005A 0x001E
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0001
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x001D
      cond ssNpcIsDown 0x0000 /and
    then
      ssNpcSetAwareness #28 0x0000
      ssScriptEnable #13
      ssScriptDisable #14
    endif
    end
  endevent
  event 9 0x001C
    if
      cond ssDATAIsEqual 0x001C
    then
      ssNpcDisable #28
      ssGobjSetDisableNever #1 0x0000
    endif
    end
  endevent
  event 9 0x001D
    if
      cond ssDATAIsEqual 0x000E
    then
      ssNpcDisable #29
    endif
    end
  endevent
  event 9 0x005A
    if
      cond ssDATAIsEqual 0x0005
    then
      if
        cond ssGabeIsNear 0x005A 0x001E /not
        cond ssVarIsEqual 0x000D 0x0000 /and
      then
        ssDo #1
      else
        ssNpcStop 0x8206
        ssNpcStop 0x8204
      endif
    endif
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcDisable #90
    endif
    end
  endevent
  event 9 0x005B
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcDisable #91
    endif
    end
  endevent
  event 11 0x0000
    ssXAPlayGobj #97 0x001C
    ssNpcSetHeadAimingTarget #28 0x004D
    ssNpcSetHeadAimingTarget #29 0x004D
    ssNpcSetHeadAimingTarget #90 0x004D
    ssNpcSetHeadAimingTarget #91 0x004D
    ssNpcForcePath #1 0x0003
    end
  endevent
  event 5 0x0061
    if
      cond ssGabeIsNear 0x005A 0x0028
    then
      ssXAPlay 0x0105
    endif
    if
      cond ssGabeIsNear 0x005A 0x0028 /not
      cond ssVarIsEqual 0x000D 0x0001 /and
    then
      ssDo #2
    endif
    if
      cond ssGabeIsNear 0x005A 0x0028 /not
      cond ssVarIsEqual 0x000D 0x0000 /and
    then
      ssDo #1
    endif
    end
  endevent
  event 5 0x0105
    ssXAPlayGobj 0x017B #28
    if
      cond ssGabeIsNear 0x005A 0x0028 /not
      cond ssVarIsEqual 0x000D 0x0000 /and
    then
      ssDo #1
    endif
    end
  endevent
  event 5 0x017B
    if
      cond ssVarIsEqual 0x000D 0x0001
    then
      ssDo #2
    endif
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssDo #1
    endif
    end
  endevent
  event 9 0x0001
    ssGobjSetDisableNever #1 0x0000
    ssNpcDisable #1
    ssVarSet #13 0x0001
    end
  endevent
  event 40 0x0001
    ssVarSet #12 0x0001
    end
  endevent
  event 11 0x0001
    ssVarSet #8 0x0064
    ssNpcMoveNormal 0x8400
    ssNpcDestinationPoint #28 0x001C
    ssNpcForcePath #29 0x000E
    ssNpcDestinationPoint #90 0x0012
    ssNpcDestinationPoint #91 0x0012
    end
  endevent
  event 11 0x0002
    ssNpcEnable #0
    ssNpcInvulnerable #0
    ssNpcStop #0
    ssNpcSetFireMode #0 0x0001
    ssNpcCrouch #0 0x0000
    ssNpcMoveNormal #0
    ssNpcForcePath #0 0x0008
    ssNpcSetFireMode #0 0x0003
    ssNpcSetTargetHitProbability #0 0x0003
    ssNpcSetHeadShot #0 0x0001
    ssTimerSet #3 0x0028
    ssNpcSetTarget #0 0x001D
    ssXAPlay 0x017C
    ssNpcSetHeadAimingTarget #90 0x0000
    ssNpcSetHeadAimingTarget #91 0x0000
    ssNpcCrouch 0x8206 #1
    end
  endevent
  event 8 0x0003
    ssNpcSetAwareness #28 0x0002
    ssNpcSetAwareness #29 0x0002
    ssNpcSetTargetNormal #28
    ssNpcSetTargetNormal #29
    ssNpcSetFireMode #28 0x0000
    ssNpcSetFireMode #29 0x0000
    end
  endevent
  event 40 0x001D
    ssNpcSetTarget #0 0x004D
    ssNpcSetTarget #28 0x0000
    ssNpcSetHeadShot #0 0x0000
    ssNpcSetHitpoints #0 0x0032
    end
  endevent
  event 40 0x005A
    ssDo #3
    end
  endevent
  event 40 0x005B
    ssDo #3
    end
  endevent
  event 11 0x0003
    if
      cond ssVarIsEqual 0x8006 0x0000
    then
      ssCmd1E #2 0x0000
      ssNpcSetTarget 0x8204 0x004D
      ssNpcSetFireMode 0x8204 #0
      ssNpcSetAwareness 0x8204 #2
      ssVarSet 0x8006 0x0064
    endif
    end
  endevent
  leftover 0x4B4C4154
endscript

script FINDKARL
  flags 0x02091501
  data 0x0002 0x0003 0x0004 0x005E 0x005F 0x0055 0x0017 0x005C 0x005D 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 13 +6
  event 1 0x0000
    ssCmd08 #0 0x0004
    ssNpcDisable 0x8603
    ssNpcEnable #60
    ssNpcSurrender #60 0x0001
    ssNpcStop #60
    ssNpcEnable 0x8300
    ssNpcCrouch 0x8300 #1
    ssNpcStop 0x8300
    ssNpcSetFireMode 0x8300 #1
    ssScriptEnable #3
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x003C
      cond ssVarIsEqual 0x0010 0x0000 /and
    then
      ssCmd08 #2 0x0004
      ssVarSet #16 0x0001
    endif
    if
      cond ssGabeIsNear 0x003C 0x003C
      cond ssVarIsEqual 0x0009 0x0000 /and
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssXAPlayLow 0x00DB
      ssVarSet #9 0x0001
    endif
    if
      cond ssGabeIsNear 0x003C 0x0014
      cond ssVarIsEqual 0x000A 0x0000 /and
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssNpcMoveNormal 0x8300
      ssNpcCrouch 0x8300 #0
      ssNpcStop #4
      ssNpcThrowGrenade #4 0x0007
      ssNpcSetFireMode 0x8300 #3
      ssNpcSetAwareness 0x8300 #2
      ssNpcForcePath #2 0x000C
      ssNpcForcePath #3 0x0008
      ssNpcSetTarget 0x8300 0x004D
      ssVarSet #10 0x0001
      ssVarSet #15 0x0001
    endif
    if
      cond ssNpcIsDown 0x0002
      cond ssNpcIsDown 0x0003 /and
    then
      ssVarSet #11 0x0001
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
      cond ssVarIsEqual 0x000D 0x0001 /and
      cond ssVarIsEqual 0x000F 0x0001 /and
    then
      ssNpcMoveNormal #2
      ssNpcMoveNormal #3
      ssNpcDestinationPoint #2 0x001A
      ssNpcDestinationPoint #3 0x000E
      ssVarSet #12 0x0002
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
      cond ssVarIsEqual 0x000D 0x0001 /and
      cond ssVarIsEqual 0x000F 0x0002 /and
    then
      ssNpcMoveNormal #2
      ssNpcMoveNormal #3
      ssNpcMoveNormal #4
      ssNpcDestinationPoint #2 0x0014
      ssNpcDestinationPoint #3 0x0016
      ssNpcForcePath #4 0x0014
      ssVarSet #12 0x0002
    endif
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x0013 0x0001 /and
      cond ssObjectiveIsCompleted 0x0004 /not,and
    then
      ssCmd08 #4 0x0004
    endif
    end
  endevent
  event 40 0x0002
    ssVarInc #20
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssVarSet #12 0x0001
    endif
    end
  endevent
  event 40 0x0003
    ssVarInc #20
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #13 0x0001
    endif
    end
  endevent
  event 9 0x0002
    if
      cond ssDATAIsEqual 0x000C
    then
      ssVarSet #12 0x0001
      ssNpcStop #2
      ssBoxDisable #45
    endif
    if
      cond ssDATAIsEqual 0x001A
    then
      ssNpcMoveNormal #2
    endif
    if
      cond ssDATAIsEqual 0x0014
    then
      ssNpcMoveNormal #2
    endif
    end
  endevent
  event 9 0x0003
    if
      cond ssDATAIsEqual 0x0008
    then
      ssVarSet #13 0x0001
      ssNpcStop #3
      ssBoxDisable #45
    endif
    if
      cond ssDATAIsEqual 0x000E
    then
      ssNpcMoveNormal #3
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssNpcMoveNormal #3
    endif
    end
  endevent
  event 9 0x0004
    if
      cond ssDATAIsEqual 0x0014
    then
      ssNpcMoveNormal #4
    endif
    end
  endevent
  event 9 0x003C
    if
      cond ssDATAIsEqual 0x0009
    then
      ssGobjSetDisableNever #60 0x0000
      ssNpcDisable #60
      if
        cond ssVarIsEqual 0x0014 0x0002 /not
      then
        ssCmd08 #4 0x0004
      endif
    endif
    end
  endevent
  event 24 0x0004
    ssNpcMoveNormal #4
    ssNpcChangeWeapon #4 0x0010
    ssNpcForcePath #4 0x0006
    end
  endevent
  event 25 0x0002
    if
      cond ssVarIsEqual 0x000F 0x0000
    then
      ssVarSet #15 0x0002
    endif
    ssNpcMoveNormal 0x8300
    ssNpcCrouch 0x8300 #0
    ssNpcSetFireMode 0x8300 #3
    ssNpcSetAwareness 0x8300 #2
    ssNpcForcePath #2 0x000C
    ssNpcForcePath #3 0x0008
    ssNpcForcePath #3 0x0006
    ssNpcSetTarget 0x8300 0x004D
    ssVarSet #11 0x0001
    end
  endevent
  event 25 0x0003
    if
      cond ssVarIsEqual 0x000F 0x0000
    then
      ssVarSet #15 0x0002
    endif
    ssNpcMoveNormal 0x8300
    ssNpcCrouch 0x8300 #0
    ssNpcSetFireMode 0x8300 #3
    ssNpcSetAwareness 0x8300 #2
    ssNpcForcePath #2 0x000C
    ssNpcForcePath #3 0x0008
    ssNpcForcePath #4 0x0006
    ssNpcSetTarget 0x8300 0x004D
    ssVarSet #11 0x0001
    end
  endevent
  event 25 0x0004
    end
  endevent
  event 10 0x0013
    ssVarSet #19 0x0001
    ssNpcSurrender #60 0x0000
    ssNpcMoveNormal #60
    ssNpcRun #60 0x0001
    ssGobjSetDisableNever #60 0x0001
    ssGobjSetActivationDist #60
    ssXAPlayLow 0x01D9
    ssNpcForcePath #60 0x0009
    ssTimerSet #0 0x0028
    if
      cond ssVarIsEqual 0x0014 0x0002
    then
      ssCmd08 #4 0x0004
      ssVarSet #18 0x0001
    endif
    end
  endevent
  event 3 0x002D
    if
      cond ssNpcIsDown 0x0002
      cond ssNpcIsDown 0x0003 /and
    then
      ssNpcMoveNormal #4
      ssNpcSetAwareness #4 0x0002
      ssNpcSetFireMode #4 0x0000
      ssNpcCrouch #4 0x0000
      ssNpcForcePath #4 0x0006
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsDown 0x0002 /not
      cond ssNpcIsDown 0x0003 /not,or
    then
      ssXAPlayLow 0x01D8
      ssGobjEnable #61
      ssNpcStop 0x8300
      ssNpcSetTargetHitProbability 0x8300 #3
      ssNpcSetHeadShot 0x8300 #1
      ssNpcSetTarget 0x8300 #60
    endif
    end
  endevent
  event 3 0x0022
    if
      cond ssVarIsEqual 0x0012 0x0000
    then
      ssXAPlayGobjLow 0x01A3 #60
    endif
    if
      cond ssVarIsEqual 0x0013 0x0001
    then
      ssVarSet 0x8007 #2
      ssNpcDisable 0x8300
      ssNpcDisable #60
      ssScriptEnable #14
      ssScriptDisable #15
    endif
    end
  endevent
  event 5 0x01A3
    ssTimerSet #1 0x0096
    ssBoxEnable #17
    end
  endevent
  event 3 0x0011
    ssTimerSet #1 0x0000
    ssBoxDisable #17
    end
  endevent
  event 8 0x0001
    ssCmd08 #2 0x0004
    end
  endevent
  leftover 0x00098440
endscript

script SNIPERCHECK
  flags 0x01FF0001
  timers 0
  start events +0
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0003
    then
      ssBoxDisable #46
      ssBoxDisable #22
      ssBoxEnable #11
      ssScriptDisable #16
    endif
    end
  endevent
  event 3 0x002E
    ssTimerSet #0 0x003C
    ssBoxDisable #46
    ssBoxEnable #22
    end
  endevent
  event 8 0x0000
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x0016
    ssTimerSet #0 0x0000
    ssBoxEnable #46
    ssBoxDisable #22
    end
  endevent
  event 40 0x005E
    ssGobjMessage #119 0x0012
    end
  endevent
  event 40 0x005F
    ssGobjMessage #120 0x0012
    end
  endevent
  tail 0x0280
  leftover 0x0DAE0000
endscript

script SNIPUHS
  flags 0x06060D01
  data 0x005E 0x005F 0x0055 0x0017 0x005C 0x005D 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 4 +1
  event 1 0x0000
    ssNpcStop 0x8200
    ssNpcSetTargetNormal 0x8202
    ssNpcSetTarget #94 0x004D
    ssNpcSetTarget #95 0x004D
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetFireMode 0x8200 #0
    ssXAPlayGobjLow 0x0238 #23
    ssTimerSet #4 0x0005
    end
  endevent
  event 8 0x0004
    ssNpcSetHeadAimingTarget #94 0x004D
    ssNpcSetHeadAimingTarget #95 0x004D
    ssXAPlayGobjLow 0x01A5 0x005E
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssTimerSet #2 0x0064
      ssVarSet #10 0x0064
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssVarSet #10 0x0064
      ssTimerSet #2 0x0064
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
    then
      ssVarSet #10 0x0064
      ssTimerSet #2 0x0064
    endif
    if
      cond ssVarIsEqual 0x000A 0x0003
    then
      ssNpcSetHeadShot #94 0x0001
      ssVarSet #10 0x0064
      ssTimerSet #2 0x0028
    endif
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssTimerSet #3 0x0064
      ssVarSet #11 0x0064
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssVarSet #11 0x0064
      ssTimerSet #3 0x0064
    endif
    if
      cond ssVarIsEqual 0x000B 0x0002
    then
      ssVarSet #11 0x0064
      ssTimerSet #3 0x0064
    endif
    if
      cond ssVarIsEqual 0x000B 0x0003
    then
      ssNpcSetHeadShot #95 0x0001
      ssVarSet #11 0x0064
      ssTimerSet #3 0x0028
    endif
    if
      cond ssNpcIsDown 0x005E
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #7 0x0001
      ssTimerSet #0 0x003C
    endif
    if
      cond ssNpcIsDown 0x005F
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0001
      ssTimerSet #1 0x003C
    endif
    if
      cond ssNpcIsDown 0x005E
      cond ssNpcIsDown 0x005F /and
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0001
      ssNpcCrouch 0x8202 #0
      ssNpcRun 0x8202 #1
      ssNpcForcePath #23 0x000B
      ssNpcForcePath #85 0x000A
      ssXAPlayGobjLow 0x0215 0x0055
    endif
    if
      cond ssNpcIsDown 0x005C
      cond ssNpcIsDown 0x005D /and
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssVarSet #9 0x0001
      ssNpcForcePath #23 0x0013
      ssNpcForcePath #85 0x0015
    endif
    if
      cond ssGabeIsNear 0x005E 0x00FF
      cond ssNpcIsActive 0x005E /not,and
    then
      ssNpcEnable #94
    endif
    if
      cond ssGabeIsNear 0x005E 0x00FF /not
      cond ssNpcIsActive 0x005E /and
    then
      ssNpcDisable #94
    endif
    if
      cond ssGabeIsNear 0x005F 0x00FF
      cond ssNpcIsActive 0x005F /not,and
    then
      ssNpcEnable #95
    endif
    if
      cond ssGabeIsNear 0x005F 0x00FF /not
      cond ssNpcIsActive 0x005F /and
    then
      ssNpcDisable #95
    endif
    end
  endevent
  event 40 0x005E
    ssGobjSetDisableNever #94 0x0000
    ssGobjSetActivationDist #94
    end
  endevent
  event 40 0x005F
    ssGobjSetDisableNever #95 0x0000
    ssGobjSetActivationDist #95
    end
  endevent
  event 8 0x0002
    ssNpcSetHeadShot #94 0x0000
    ssVarSetRandom #10 0x0004
    end
  endevent
  event 8 0x0003
    ssNpcSetHeadShot #95 0x0000
    ssVarSetRandom #11 0x0004
    end
  endevent
  event 8 0x0000
    ssNpcDisable #94
    ssNpcEnable #92
    ssNpcForcePath #92 0x0003
    end
  endevent
  event 8 0x0001
    ssNpcDisable #95
    ssNpcEnable #93
    ssNpcForcePath #93 0x0003
    end
  endevent
  event 9 0x0055
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcDisable #85
    endif
    end
  endevent
  event 9 0x0017
    if
      cond ssDATAIsEqual 0x0013
    then
      ssNpcDisable #23
    endif
    end
  endevent
  leftover 0x50494E53
endscript

script ACTIVATION
  flags 0x010A0B01
  data 0x001C 0x001D 0x005A 0x005B 0x0000 0x003F 0x0040 0x0036 0x0037 0x0038 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start events +176
  event 1 0x0000
    ssGobjHide 0x8307
    ssGobjHide #59
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0013
    then
      ssCmd4C #5 0x0074
    endif
    if
      cond ssBoxIsInUse 0x0014
    then
      ssCmd4C #5 0x0075
    endif
    if
      cond ssBoxIsInUse 0x0015
    then
      ssCmd4C #5 0x0076
    endif
    end
  endevent
  event 3 0x0013
    ssCmd4C #5 0x0074
    end
  endevent
  event 4 0x0013
    ssCmd4D #5
    end
  endevent
  event 3 0x0014
    ssCmd4C #5 0x0075
    end
  endevent
  event 4 0x0014
    ssCmd4D #5
    end
  endevent
  event 3 0x0015
    ssCmd4C #5 0x0076
    end
  endevent
  event 4 0x0015
    ssCmd4D #5
    end
  endevent
  event 3 0x002A
    ssGobjShow #59
    end
  endevent
  event 4 0x002A
    ssGobjHide #59
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssXARadio #27 0x0000
    end
  endevent
  event 5 0x001B
    ssScriptDisable #17
    ssCheckpoint #0
    ssScriptEnable #15
    end
  endevent
  event 10 0x0041
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssGobjShow #54
    ssGobjSetDisableNever #0 0x0000
    ssGabeTeleport #13 0x000C
    ssNpcDisable 0x8500
    ssNpcEnable 0x8205
    ssNpcStop 0x8205
    ssNpcSetAwareness 0x8205 #0
    ssCmd08 #4 0x0002
    ssScriptEnable #12
    ssVarSet 0x8000 #1
    ssBoxDisable #10
    end
  endevent
  event 10 0x0042
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssGobjShow #55
    ssGobjSetDisableNever #0 0x0000
    ssGabeTeleport #12 0x000C
    ssNpcDisable 0x8500
    ssNpcEnable 0x8205
    ssNpcStop 0x8205
    ssNpcSetAwareness 0x8205 #0
    ssCmd08 #4 0x0002
    ssScriptEnable #12
    ssVarSet 0x8001 #1
    ssBoxDisable #10
    end
  endevent
  event 10 0x0043
    ssBoxDisable #4
    ssBoxDisable #3
    ssBoxDisable #2
    ssGobjShow #56
    ssGobjSetDisableNever #0 0x0000
    ssGabeTeleport #11 0x000C
    ssNpcDisable 0x8500
    ssCmd08 #4 0x0002
    ssScriptEnable #11
    ssBoxEnable #27
    ssVarSet 0x8002 #1
    ssBoxDisable #10
    end
  endevent
  event 3 0x000A
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x0008
    ssBoxDisable #8
    ssScriptEnable #10
    end
  endevent
  event 3 0x0000
    ssGobjSetDisableNever #1 0x0000
    ssGobjSetActivationDist #1
    ssScriptDisable #14
    ssNpcDisable #1
    end
  endevent
  event 3 0x000C
    ssGobjDamage #77 0x03E8
    ssGobjDamage #77 0x03E8
    end
  endevent
  event 3 0x000D
    ssGobjDamage #77 0x03E8
    ssGobjDamage #77 0x03E8
    end
  endevent
  event 3 0x000E
    ssGobjDamage #77 0x03E8
    ssGobjDamage #77 0x03E8
    end
  endevent
  event 3 0x000F
    ssGobjDamage #77 0x03E8
    ssGobjDamage #77 0x03E8
    end
  endevent
  leftover 0x0000C106
endscript

script TRUELEVELSTART
  flags 0x09FF0401
  data 0x005E 0x005F 0x0055 0x0017
  timers 0 0 0 0 0 0 0 0 0
  start events +64
  event 1 0x0000
    ssScriptEnable #18
    ssScriptEnable #1
    ssGobjEnable #110
    ssNpcStop #25
    end
  endevent
  event 33 0x006E
    ssScriptEnable #4
    ssGabeTeleport #79 0x0002
    ssNpcStop 0x8202
    ssNpcCrouch 0x8202 #1
    ssNpcActivateImmediate 0x8202
    ssGobjSetActivationDist 0x8200
    ssGobjSetDisableNever 0x8200 #1
    ssNpcEnable 0x8200
    ssXAPlay #12
    ssGobjForceSorting #94 0x0005
    ssGobjForceSorting #95 0x0005
    ssNpcStop 0x8200
    ssNpcSetAwareness #94 0x0002
    ssNpcSetAwareness #95 0x0002
    ssNpcSetFireMode #94 0x0003
    ssNpcSetFireMode #95 0x0003
    ssNpcActivateImmediate #25
    ssNpcRun #25 0x0000
    ssModelOp #4 0x0019
    ssNpcRadio #85 0x0002
    ssTimerSet #8 0x005A
    ssNpcSetHeadAimingTarget #85 0x0017
    ssNpcSetHeadAimingTarget #23 0x0055
    ssNpcForcePath #25 0x0004
    ssTimerSet #0 0x0076
    end
  endevent
  event 8 0x0008
    ssNpcMoveNormal #25
    ssNpcRadio #85 0x0000
    end
  endevent
  event 8 0x0000
    ssNpcSetHeadAimingTarget #85 0x0019
    ssNpcSetHeadAimingTarget #23 0x0019
    end
  endevent
  event 8 0x0001
    ssTimerSet #6 0x0028
    end
  endevent
  event 8 0x0006
    ssTimerSet #7 0x0028
    end
  endevent
  event 8 0x0007
    ssTimerSet #2 0x0028
    end
  endevent
  event 8 0x0002
    ssTimerSet #3 0x0028
    end
  endevent
  event 8 0x0003
    ssTimerSet #4 0x0028
    end
  endevent
  event 8 0x0004
    end
  endevent
  event 18 0x006E
    ssTimerSet #0 0x0000
    ssTimerSet #1 0x0000
    ssTimerSet #2 0x0000
    ssTimerSet #3 0x0000
    ssTimerSet #4 0x0000
    ssTimerSet #5 0x0000
    ssTimerSet #6 0x0000
    ssTimerSet #7 0x0000
    end
  endevent
  event 34 0x006E
    ssXAStop #0
    ssNpcRadio #85 0x0000
    ssNpcDisable #25
    ssModelOp #5 0x0019
    ssGabeTeleport #78 0x0001
    ssScriptEnable #17
    ssScriptEnable #16
    ssGobjSetActivationDist 0x8200
    ssGobjSetDisableNever 0x8200 #0
    ssNpcDisable #94
    ssNpcDisable #95
    ssCmd08 #0 0x0003
    ssScriptDisable #19
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000901
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x160
  event 1 0x0000
    ssGobjMessage #83 0x0005
    ssScriptEnable #0
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssScriptEnable #19
      ssVarSet #8 0x0001
    endif
    end
  endevent
  leftover 0x00000000
endscript
