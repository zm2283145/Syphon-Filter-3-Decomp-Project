; AFRICA1.SS: 15 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000201
  data 0x0000 0x0000
  start event 1 +19
  event 1 0x0000
    ssModelOp #0 0x0001
    ssModelOp #1 0x0049
    ssVarSet #0 0x0001
    ssVarSet #1 0x0000
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssModelOp #3 0x000F
      ssModelOp #1 0x0049
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssModelOp #3 0x0049
      ssModelOp #1 0x000F
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      ssVarSet 0x8006 #0
      ssModelOp #3 0x000F
      ssModelOp #1 0x0049
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x8006 0x0002
    then
      ssVarSet 0x8006 #0
      ssModelOp #3 0x0049
      ssModelOp #1 0x000F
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
    ssNpcSetTexture #15 0x0004
    ssNpcSetTexture #16 0x0004
    ssNpcSetTexture #73 0x0002
    ssNpcSetTexture #74 0x0002
    ssNpcSetTexture #75 0x0002
    ssNpcSetTexture #76 0x0002
    ssNpcSetTexture #77 0x0003
    ssNpcSetTexture #78 0x0003
    ssNpcSetTexture #79 0x0003
    ssNpcSetTexture #80 0x0003
    ssNpcSetTexture #8 0x0005
    ssNpcSetTexture #9 0x0006
    ssNpcSetTexture #10 0x0007
    ssNpcSetTexture #22 0x0008
    ssNpcSetTexture #23 0x0009
    ssNpcSetTexture #24 0x0009
    ssNpcSetTexture #25 0x000A
    ssNpcSetTexture #54 0x000B
    ssNpcSetTexture #55 0x0005
    ssNpcSetTexture #56 0x0006
    ssNpcSetTexture #57 0x0007
    ssNpcSetTexture #58 0x0008
    ssNpcSetTexture #61 0x0009
    ssNpcSetTexture #62 0x000A
    ssNpcSetTexture #63 0x000B
    ssNpcSetTexture #103 0x0005
    ssNpcSetTexture #105 0x0006
    ssNpcSetTexture #106 0x0007
    ssNpcSetTexture #107 0x0008
    ssNpcSetTexture #108 0x0009
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0005
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #7
    end
  endevent
  leftover 0x00000000
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00020301
  data 0x0022 0x0023 0x0000 0x0000
  start event 0 +46
  event 1 0x0000
    ssVarSetInfo #2 0x0000
    if
      cond ssWeaponIsEqual 0x0002 0x0000
    then
      ssNpcChangeWeapon 0x8200 #0
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0001
    then
      ssNpcChangeWeapon 0x8200 #1
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0002
    then
      ssNpcChangeWeapon 0x8200 #2
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0003
    then
      ssNpcChangeWeapon 0x8200 #3
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0004
    then
      ssNpcChangeWeapon 0x8200 #4
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0005
    then
      ssNpcChangeWeapon 0x8200 #5
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0006
    then
      ssNpcChangeWeapon 0x8200 #6
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0007
    then
      ssNpcChangeWeapon 0x8200 #7
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0008
    then
      ssNpcChangeWeapon 0x8200 #8
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0009
    then
      ssNpcChangeWeapon 0x8200 #9
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000A
    then
      ssNpcChangeWeapon 0x8200 #10
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000B
    then
      ssNpcChangeWeapon 0x8200 #11
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000C
    then
      ssNpcChangeWeapon 0x8200 #12
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000D
    then
      ssNpcChangeWeapon 0x8200 #13
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000E
    then
      ssNpcChangeWeapon 0x8200 #14
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000F
    then
      ssNpcChangeWeapon 0x8200 #15
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0010
    then
      ssNpcChangeWeapon 0x8200 #16
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0011
    then
      ssNpcChangeWeapon 0x8200 #17
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0012
    then
      ssNpcChangeWeapon 0x8200 #18
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0013
    then
      ssNpcChangeWeapon 0x8200 #19
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0014
    then
      ssNpcChangeWeapon 0x8200 #20
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0015
    then
      ssNpcChangeWeapon 0x8200 #21
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0016
    then
      ssNpcChangeWeapon 0x8200 #22
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0017
    then
      ssNpcChangeWeapon 0x8200 #23
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0018
    then
      ssNpcChangeWeapon 0x8200 #24
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001A
    then
      ssNpcChangeWeapon 0x8200 #26
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001B
    then
      ssNpcChangeWeapon 0x8200 #27
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001C
    then
      ssNpcChangeWeapon 0x8200 #28
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001E
    then
      ssNpcChangeWeapon 0x8200 #30
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001F
    then
      ssNpcChangeWeapon 0x8200 #31
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0020
    then
      ssNpcChangeWeapon 0x8200 #32
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0021
    then
      ssNpcChangeWeapon 0x8200 #33
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0025
    then
      ssNpcChangeWeapon 0x8200 #37
    endif
    ssScriptDisable #2
    end
  endevent
  leftover 0x2B5B001B
endscript

script SOUNDSCRIPT
  flags 0x11FF0001
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start events +0
  event 1 0x0000
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0011
    then
      ssCmd4C #47 0x0048
    endif
    if
      cond ssBoxIsInUse 0x0027
    then
      ssCmd4C #57 0x0066
    endif
    if
      cond ssBoxIsInUse 0x0019
    then
      ssCmd4C #5 0x0062
    endif
    if
      cond ssBoxIsInUse 0x001A
    then
      ssCmd4C #5 0x0063
    endif
    if
      cond ssBoxIsInUse 0x001B
    then
      ssCmd4C #5 0x0064
    endif
    if
      cond ssBoxIsInUse 0x001C
    then
      ssCmd4C #5 0x0065
    endif
    end
  endevent
  event 3 0x0011
    ssCmd4C #47 0x0048
    end
  endevent
  event 4 0x0011
    ssCmd4D #47
    end
  endevent
  event 3 0x0027
    ssCmd4C #57 0x0066
    end
  endevent
  event 4 0x0027
    ssCmd4D #57
    end
  endevent
  event 3 0x0019
    ssCmd4C #5 0x0062
    end
  endevent
  event 4 0x0019
    ssCmd4D #5
    end
  endevent
  event 3 0x001A
    ssCmd4C #5 0x0063
    end
  endevent
  event 4 0x001A
    ssCmd4D #5
    end
  endevent
  event 3 0x001B
    ssCmd4C #5 0x0064
    end
  endevent
  event 4 0x001B
    ssCmd4D #5
    end
  endevent
  event 3 0x001C
    ssCmd4C #5 0x0065
    end
  endevent
  event 4 0x001C
    ssCmd4D #5
    end
  endevent
  event 8 0x0000
    ssCmd4B #5
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0001
    ssCmd4D #5
    ssCmd4B #37
    ssTimerSet #2 0x0064
    end
  endevent
  event 8 0x0002
    ssTimerSet #3 0x0064
    ssCmd4D #37
    ssCmd4B #38
    end
  endevent
  event 8 0x0003
    ssTimerSet #4 0x0064
    ssCmd4D #38
    ssCmd4B #47
    end
  endevent
  event 8 0x0004
    ssTimerSet #5 0x0064
    ssCmd4D #47
    ssCmd4B #51
    end
  endevent
  event 8 0x0005
    ssTimerSet #6 0x0064
    ssCmd4D #51
    ssCmd4B #52
    end
  endevent
  event 8 0x0006
    ssTimerSet #7 0x0064
    ssCmd4D #52
    ssCmd4B #53
    end
  endevent
  event 8 0x0007
    ssTimerSet #8 0x0064
    ssCmd4D #53
    ssCmd4B #54
    end
  endevent
  event 8 0x0008
    ssTimerSet #9 0x0064
    ssCmd4D #54
    ssCmd4B #56
    end
  endevent
  event 8 0x0009
    ssTimerSet #10 0x0064
    ssCmd4D #56
    ssCmd4B #57
    end
  endevent
  event 8 0x000A
    ssTimerSet #11 0x0064
    ssCmd4D #57
    ssCmd4B #58
    end
  endevent
  event 8 0x000B
    ssTimerSet #12 0x0064
    ssCmd4D #58
    ssCmd4B #59
    end
  endevent
  event 8 0x000C
    ssTimerSet #13 0x0064
    ssCmd4D #59
    ssCmd4B #60
    end
  endevent
  event 8 0x000D
    ssTimerSet #14 0x0064
    ssCmd4D #60
    ssCmd4B #61
    end
  endevent
  event 8 0x000E
    ssTimerSet #15 0x0064
    ssCmd4D #61
    ssCmd4B #62
    end
  endevent
  event 8 0x000F
    ssTimerSet #16 0x0064
    ssCmd4D #62
    ssCmd4B #64
    end
  endevent
  event 8 0x0010
    ssTimerSet #0 0x0064
    ssCmd4D #64
    ssCmd4B #67
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPS
  flags 0x010F1A01
  data 0x0008 0x0009 0x000A 0x0016 0x0017 0x0036 0x0037 0x0038 0x0039 0x003A 0x003D 0x003E 0x003F 0x0067 0x0069 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x3A4
  event 25 0x8F00
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssVarInc #15
      ssDo #1
      ssVarSet #16 0x0063
      ssTimerSet #0 0x012C
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssXAPlayLow 0x020C
    endif
    if
      cond ssVarIsEqual 0x000F 0x0002
    then
      ssXAPlayLow 0x01AA
    endif
    if
      cond ssVarIsEqual 0x000F 0x0003
    then
      ssXAPlayLow 0x020D
    endif
    if
      cond ssVarIsEqual 0x000F 0x0004
    then
      ssXAPlayLow 0x0195
    endif
    if
      cond ssVarIsEqual 0x000F 0x0005
    then
      ssXAPlayLow 0x011F
    endif
    if
      cond ssVarIsEqual 0x000F 0x0006
    then
      ssXAPlayLow 0x0168
      ssScriptDisable #4
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #16 0x0000
    end
  endevent
  event 6 0x0000
    ssVarSet #17 THIS
    end
  endevent
  event 6 0x0001
    ssVarSet #18 THIS
    end
  endevent
  event 6 0x0002
    ssVarSet #19 THIS
    end
  endevent
  event 6 0x0003
    ssVarSet #20 THIS
    end
  endevent
  event 6 0x0004
    ssVarSet #22 THIS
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
  event 25 0x2015
    ssDo #0
    end
  endevent
  event 25 0x2016
    ssDo #0
    end
  endevent
  leftover 0x00000000
endscript

script DEJESUSMOVIE
  flags 0x01FF0501
  data 0x0069 0x006A 0x006B 0x006C 0x000F 0x0000
  timers 0
  timerpad 0x424F
  start 0xE4
  event 1 0x0000
    ssGobjEnable #17
    ssBoxDisable #21
    end
  endevent
  event 33 0x0011
    ssNpcDisable 0x8500
    ssNpcSetFireMode #16 0x0001
    ssGabeTeleport #67 0x001F
    ssGeneratorDeactivate #6
    ssNpcEnable #16
    ssNpcStop #16
    ssNpcSetHeadAimingTarget #16 0x0040
    ssXAPlay 0x0082
    ssTimerSet #0 0x0064
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal #16
    ssNpcSetTargetNormal #16
    ssNpcForcePath #16 0x0006
    ssNpcRun #16 0x0001
    end
  endevent
  event 34 0x0011
    ssXAStop #0
    ssNpcDisable #16
    ssVarSet 0x8005 #1
    ssBoxEnable #30
    ssCmd08 #4 0x0003
    ssScriptDisable #5
    end
  endevent
  leftover 0x00000000
endscript

script KILLDEJESUS
  flags 0x04091101
  data 0x0069 0x006A 0x006B 0x006C 0x006A 0x006B 0x006C 0x0069 0x000F 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start events +272
  event 1 0x0000
    end
  endevent
  event 16 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0002
    then
      ssVarSet #10 0x0064
      if
        cond ssNpcIsDown 0x0069 /not
      then
        ssNpcSurrender #15 0x0001
        ssTimerSet #0 0x0028
      endif
    endif
    if
      cond ssNpcIsDead 0x8400 /any
      cond ssGeneratorIsInactive 0x0006 /and
      cond ssVarIsEqual 0x000D 0x0000 /and
    then
      ssVarSet #13 0x0001
      ssGeneratorEnable #6
    endif
    if
      cond ssNpcIsDead 0x8400 /all
      cond ssGeneratorIsDead 0x0006 /and
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssVarSet #11 0x0001
      ssTimerSet #1 0x0028
    endif
    if
      cond ssVarIsGreaterThan 0x000E 0x00C7
    then
      ssNpcGetHitpointsFcn #105
    endif
    if
      cond ssVarIsLessThan 0x000E 0x00C7
    then
      ssNpcSetAwareness 0x8207 #2
      ssNpcMoveNormal 0x8207
      ssNpcSetFireMode #105 0x0000
      ssNpcSetHeadShot #105 0x0001
    endif
    if
      cond ssNpcIsActive 0x0014
    then
      ssNpcDisable #20
    endif
    if
      cond ssNpcIsInViewCone 0x0026 /not
      cond ssVarIsEqual 0x000F 0x0001 /and
    then
      ssGobjHide #38
      ssVarSet #15 0x000A
    endif
    if
      cond ssGabeIsNear 0x0069 0x003C
      cond ssVarIsEqual 0x0010 0x0000 /and
    then
      ssNpcSetTarget #105 0x000F
      ssNpcSetHeadShot #105 0x000F
      ssNpcSetAwareness #105 0x0002
      ssNpcSetFireMode #105 0x0003
      ssVarSet #16 0x0001
    endif
    end
  endevent
  event 3 0x0006
    ssBoxDisable #6
    ssGobjSetActivationDist 0x8304
    ssGobjSetActivationDist 0x8207
    ssGobjSetDisableNever #105 0x0001
    ssGobjSetDisableNever #15 0x0001
    ssNpcSetAwareness 0x8207 #0
    ssVarSet #14 0x00C8
    ssNpcEnable 0x8207
    ssNpcEnable 0x8304
    ssNpcStop 0x8304
    ssNpcSetFireMode 0x8304 #1
    ssNpcSetFireMode #105 0x0001
    ssNpcSetTarget #105 0x000F
    ssNpcSetHeadAimingTarget #106 0x000F
    ssNpcSetHeadAimingTarget #107 0x000F
    ssNpcSetHeadAimingTarget #108 0x000F
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssNpcMoveNormal 0x8207
    ssNpcForcePath #15 0x0014
    ssNpcForcePath #105 0x0006
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsDown 0x0069 /not
    then
      ssGobjEnable #14
    endif
    end
  endevent
  event 33 0x000E
    ssVarSet #12 0x0001
    ssNpcSetTarget #105 0x000F
    ssNpcSetFireMode #105 0x0003
    ssNpcSetAwareness #105 0x0002
    ssNpcSetHeadShot #105 0x0001
    ssNpcSetTargetHitProbability #105 0x0003
    end
  endevent
  event 34 0x000E
    ssXAStop #0
    ssCmd08 #2 0x0003
    end
  endevent
  event 40 0x000F
    ssNpcSetTarget #105 0x0040
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssCmd08 #2 0x0003
    endif
    end
  endevent
  event 40 0x0069
    ssTimerSet #0 0x0000
    ssTimerSet #3 0x0014
    ssGobjSetDisableNever #105 0x0000
    ssGobjSetDisableNever #15 0x0000
    ssNpcSetAwareness 0x8304 #2
    ssDo #0
    ssGeneratorEnable #6
    if
      cond ssNpcIsDown 0x000F /not
    then
      ssNpcSetTargetNormal #15
      ssNpcMoveNormal #15
      ssNpcSetAwareness #15 0x0002
      ssNpcSetTargetHitProbability #15 0x0003
      ssNpcChangeWeapon #15 0x0008
      if
        cond ssNpcIsDead 0x001B /not
      then
        ssNpcSetHeadShot #15 0x0001
      endif
    endif
    end
  endevent
  event 8 0x0003
    ssNpcSurrender #15 0x0000
    end
  endevent
  event 9 0x000F
    if
      cond ssDATAIsEqual 0x0014
    then
      ssVarInc #10
      ssNpcStop #15
      ssNpcSetHeadAimingTarget #15 0x0014
    endif
    end
  endevent
  event 9 0x0069
    if
      cond ssDATAIsEqual 0x0006
    then
      ssVarInc #10
      ssNpcStop #105
    endif
    end
  endevent
  event 25 0x006A
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  event 25 0x006B
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  event 25 0x006C
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssVarSet #9 0x0001
    ssNpcMoveNormal 0x8304
    ssNpcSetAwareness 0x8304 #2
    ssNpcSetTargetNormal 0x8304
    ssNpcSetFireMode 0x8304 #0
    end
  endevent
  event 8 0x0001
    ssScriptEnable #5
    ssScriptDisable #6
    end
  endevent
  leftover 0x4D535553
endscript

script BUFFERSCRIPT
  flags 0x00FF0201
  data 0x004C 0x0050
  start event 2 +5
  event 1 0x0000
    ssGobjEnable #18
    end
  endevent
  event 33 0x0012
    ssGeneratorBegone #5
    ssNpcSetHeadAimingTarget #76 0x0023
    ssNpcSetHeadAimingTarget #80 0x0023
    ssScriptEnable #2
    ssNpcActivateImmediate #35
    ssNpcStop #35
    ssNpcSetFireMode #35 0x0001
    ssNpcSetAwareness #35 0x0000
    ssNpcRadio #35 0x0002
    ssModelOp #4 0x0023
    ssXAPlayGobj #45 0x0023
    end
  endevent
  event 5 0x002D
    ssNpcRadio #35 0x0000
    ssXAPlayGobjLow 0x00A3 0x004C
    end
  endevent
  event 34 0x0012
    ssXAStop #0
    ssCmd08 #0 0x0003
    ssModelOp #5 0x0023
    ssNpcDisable #35
    ssGabeTeleport #69 0x0020
    ssNpcDisable 0x8200
    ssVarSet 0x8006 #2
    ssBoxEnable #21
    ssScriptEnable #6
    ssCmd08 #4 0x0002
    ssScriptDisable #7
    end
  endevent
  leftover 0x002316AD
endscript

script COPYCAT
  flags 0x05020901
  data 0x004C 0x0050 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 2 +102
  event 1 0x0000
    ssCmd08 #0 0x0005
    if
      cond ssObjectiveIsEnabled 0x0002 /not
    then
      ssCmd08 #0 0x0002
    endif
    ssNpcEnable 0x8200
    ssBoxDisable #34
    ssBoxDisable #35
    ssBoxDisable #36
    ssNpcFollowGabe #76 0x0026
    ssNpcFollowGabe #80 0x0020
    end
  endevent
  event 16 0x0000
    ssCmd08 #0 0x0005
    if
      cond ssObjectiveIsEnabled 0x0002 /not
    then
      ssCmd08 #0 0x0002
    endif
    ssNpcEnable 0x8200
    ssBoxDisable #34
    ssBoxDisable #35
    ssBoxDisable #36
    ssNpcFollowGabe #76 0x0026
    ssNpcFollowGabe #80 0x0020
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsRunning 0x0000
    then
      ssNpcRun 0x8200 #1
    else
      ssNpcRun 0x8200 #0
    endif
    if
      cond ssGabeIsNear 0x003D 0x0078
    then
      ssNpcEnable #61
    else
      ssNpcDisable #61
    endif
    if
      cond ssGabeIsNear 0x003E 0x0064
    then
      ssNpcEnable #62
    else
      ssNpcDisable #62
    endif
    if
      cond ssGabeIsNear 0x003F 0x0078
    then
      ssNpcEnable #63
    else
      ssNpcDisable #63
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssGabeIsNear 0x004C 0x004B /not,and
      cond ssGabeIsNear 0x0050 0x004B /not,or
    then
      ssTimerSet #2 0x0064
      ssVarSet #2 0x0001
      if
        cond ssVarIsEqual 0x0008 0x0000
      then
        ssVarSet #8 0x0001
        ssXAPlayGobj 0x0194 0x004C
      endif
      if
        cond ssVarIsEqual 0x0008 0x0001
      then
        ssVarSet #8 0x0000
        ssXAPlayGobj 0x0167 0x004C
      endif
    endif
    if
      cond ssGabeIsNear 0x004C 0x004B
      cond ssGabeIsNear 0x0050 0x004B /or
    then
      ssTimerSet #2 0x0000
      ssVarSet #2 0x0000
    endif
    if
      cond ssGabeIsNear 0x004C 0x000A
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcStop #76
    else
      if
        cond ssVarIsEqual 0x0004 0x0000
      then
        ssNpcFollowGabe #76 0x0026
      endif
    endif
    if
      cond ssGabeIsNear 0x0050 0x000A
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcStop #80
    else
      if
        cond ssVarIsEqual 0x0004 0x0000
      then
        ssNpcFollowGabe #80 0x0020
      endif
    endif
    if
      cond ssGeneratorIsDead 0x0005
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssTimerSet #4 0x0000
      ssXAPlay 0x0230
      ssVarSet #3 0x0001
      ssNpcFollowGabe #76 0x0026
      ssNpcFollowGabe #80 0x0020
      ssBoxEnable #46
      ssBoxDisable #47
      ssBoxEnable #38
      ssVarSet #4 0x0000
      ssTimerSet #3 0x0064
      ssNpcSetTargetNormal NPCS
      ssNpcSetFireMode NPCS #0
      ssNpcSetHeadShot NPCS #0
      ssNpcSetTargetHitProbability NPCS #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
    then
      ssVarSet #5 0x0003
      ssDo #0
    endif
    end
  endevent
  event 3 0x0026
    ssVarSet #5 0x0003
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssScriptEnable #7
    ssScriptDisable #8
    end
  endevent
  event 8 0x0003
    ssVarSet #7 0x0000
    end
  endevent
  event 8 0x0002
    ssCmd08 #2 0x0002
    end
  endevent
  event 9 0x003D
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcStop #61
      ssTimerSet #0 0x0064
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcStop #61
      ssTimerSet #0 0x0064
    endif
    end
  endevent
  event 9 0x003F
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcStop #63
      ssTimerSet #1 0x0064
    endif
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal #61
    end
  endevent
  event 8 0x0001
    ssNpcMoveNormal #63
    end
  endevent
  event 3 0x0028
    ssNpcStop 0x8200
    ssBoxDisable #40
    ssXAPlay 0x011E
    ssGeneratorEnable #5
    ssVarSet #4 0x0001
    ssVarSet #2 0x0001
    ssVarSet #7 0x0001
    end
  endevent
  event 3 0x002E
    ssVarSet #4 0x0001
    ssNpcForcePath #76 0x0026
    ssNpcForcePath #80 0x0020
    ssBoxDisable #46
    end
  endevent
  event 3 0x002F
    ssVarSet #4 0x0001
    ssNpcForcePath #76 0x0026
    ssNpcForcePath #80 0x0020
    ssBoxDisable #47
    ssNpcSetTarget NPCS 0x004C
    ssNpcSetFireMode NPCS #3
    ssNpcSetHeadShot NPCS #1
    ssNpcSetTargetHitProbability NPCS #3
    ssXAPlayLow 0x0185
    ssTimerSet #4 0x0060
    end
  endevent
  event 8 0x0004
    if
      cond ssGeneratorIsDead 0x0005 /not
    then
      ssCmd1E #2 0x0000
    endif
    end
  endevent
  event 9 0x004C
    if
      cond ssDATAIsEqual 0x0026
    then
      ssVarInc #5
      ssNpcSetHeadAimingTarget #76 0x0040
    endif
    end
  endevent
  event 9 0x0050
    if
      cond ssDATAIsEqual 0x0020
    then
      ssVarInc #5
      ssNpcSetHeadAimingTarget #80 0x0040
    endif
    end
  endevent
  leftover 0x01671600
endscript

script GREATMINEESCAPE
  flags 0x0E151D01
  data 0x0049 0x004D 0x004A 0x004E 0x004B 0x004F 0x0036 0x0037 0x0049 0x004D 0x004A 0x004E 0x004B 0x004F 0x004C 0x0050 0x0038 0x0039 0x003A 0x0018 0x0019 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start event 30
  event 1 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssVarSet 0x8002 #1
      ssDo #0
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0049 0x0008
      cond ssGabeIsNear 0x004D 0x0008 /or
    then
      if
        cond ssVarIsEqual 0x0017 0x0000
        cond ssNpcIsActive 0x0049 /and
      then
        ssNpcSetHeadAimingTarget #73 0x0040
        ssNpcSetHeadAimingTarget #77 0x0040
        ssNpcCrouch 0x8200 #1
        ssVarSet #23 0x0001
        ssTimerSet #0 0x003C
        ssBoxDisable #34
        ssBoxDisable #35
        ssBoxDisable #36
        ssCmd08 #0 0x0002
        ssXAPlayGobjLow 0x0174 0x0049
      endif
    endif
    if
      cond ssVarIsEqual 0x0016 0x0002
      cond ssGeneratorIsDead 0x0007 /or
    then
      if
        cond ssVarIsEqual 0x001B 0x0000
      then
        ssBoxEnable #0
        ssVarSet #22 0x0003
        ssVarSet #27 0x0001
      endif
    endif
    if
      cond ssVarIsEqual 0x8000 0x0000
      cond ssVarIsEqual 0x0016 0x0003 /and
      cond ssGabeIsNear 0x0049 0x000F /and
      cond ssGabeIsNear 0x004D 0x000F /or
    then
      ssGobjEnable #81
      ssVarSet #22 0x0004
      ssVarSet 0x8000 #2
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
      cond ssVarIsEqual 0x0016 0x0003 /and
      cond ssGabeIsNear 0x004A 0x000F /and
      cond ssGabeIsNear 0x004E 0x000F /or
    then
      ssGobjEnable #81
      ssVarSet #22 0x0004
      ssVarSet 0x8000 #2
    endif
    if
      cond ssBoxIsInUse 0x0000
      cond ssVarIsEqual 0x0016 0x0003 /and
    then
      ssVarSetInfo #26 0x0000
      if
        cond ssWeaponIsEqual 0x001A 0x001F
      then
        ssGobjEnable #81
        ssBoxDisable #0
        ssVarSet #22 0x0004
        ssVarSet 0x8000 #2
      endif
      if
        cond ssWeaponIsEqual 0x001A 0x0020
      then
        ssGobjEnable #81
        ssBoxDisable #0
        ssVarSet #22 0x0004
        ssVarSet 0x8000 #2
      endif
      if
        cond ssWeaponIsEqual 0x001A 0x0018
      then
        ssGobjEnable #81
        ssBoxDisable #0
        ssVarSet #22 0x0004
        ssVarSet 0x8000 #2
      endif
    endif
    if
      cond ssVarIsEqual 0x001C 0x0001
    then
      ssControllerShake #0
    endif
    end
  endevent
  event 25 0x0036
    if
      cond ssVarIsEqual 0x0015 0x0000
    then
      ssNpcMoveNormal 0x8206
      ssNpcSetTargetNormal 0x8206
      ssTimerSet #0 0x0000
      ssNpcSetTargetNormal 0x8200
      ssNpcMoveNormal 0x8200
      ssNpcCrouch 0x8200 #0
      ssNpcSurrender 0x8200 #0
      ssNpcForcePath #73 0x0004
      ssNpcForcePath #77 0x0008
      ssVarSet #21 0x0001
    endif
    end
  endevent
  event 40 0x8808
    ssCmd1E #2 0x0000
    end
  endevent
  event 25 0x0037
    if
      cond ssVarIsEqual 0x0015 0x0000
    then
      ssNpcMoveNormal 0x8206
      ssNpcSetTargetNormal 0x8206
      ssTimerSet #0 0x0000
      ssNpcSetTargetNormal 0x8200
      ssNpcMoveNormal 0x8200
      ssNpcCrouch 0x8200 #0
      ssNpcSurrender 0x8200 #0
      ssNpcForcePath #73 0x0004
      ssNpcForcePath #77 0x0008
      ssVarSet #21 0x0001
    endif
    end
  endevent
  event 40 0x0036
    ssVarInc #22
    end
  endevent
  event 40 0x0037
    ssVarInc #22
    end
  endevent
  event 9 0x0049
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcCrouch #73 0x0001
      ssNpcStop #73
      ssNpcSetHeadAimingTarget #73 0x0040
    endif
    end
  endevent
  event 9 0x004D
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcCrouch #77 0x0001
      ssNpcStop #77
      ssNpcSetHeadAimingTarget #77 0x0040
    endif
    end
  endevent
  event 9 0x0036
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcBeating #54
      ssNpcSetHeadAimingTarget #77 0x0036
      ssNpcStop #54
      ssTimerSet #1 0x003C
      if
        cond ssVarIsEqual 0x0019 0x0000
      then
        ssVarSet #25 0x0001
        ssNpcSurrender #77 0x0001
      endif
    endif
    end
  endevent
  event 8 0x0001
    ssNpcBeating #54
    ssTimerSet #1 0x0028
    ssTimerSet #3 0x0014
    end
  endevent
  event 8 0x0003
    ssGobjDamage #77 0x0033
    end
  endevent
  event 9 0x0037
    if
      cond ssDATAIsEqual 0x0017
    then
      ssNpcBeating #55
      ssTimerSet #2 0x003C
      ssNpcSetHeadAimingTarget #73 0x0037
      ssNpcStop #55
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssVarSet #24 0x0001
        ssNpcSurrender #73 0x0001
      endif
    endif
    end
  endevent
  event 8 0x0002
    ssNpcBeating #55
    ssTimerSet #2 0x0028
    ssTimerSet #4 0x0014
    end
  endevent
  event 8 0x0004
    ssGobjDamage #73 0x0033
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0015 0x0000
    then
      ssNpcDestinationPoint #54 0x0015
      ssNpcDestinationPoint #55 0x0017
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcEnable 0x8200
      ssNpcEnable 0x8206
      ssNpcStop 0x8200
      ssNpcSetHeadAimingTarget #73 0x0057
      ssNpcSetHeadAimingTarget #77 0x0057
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssNpcEnable 0x8202
      ssNpcStop 0x8202
      ssNpcCrouch 0x8202 #1
      ssNpcSetHeadAimingTarget #74 0x0040
      ssNpcSetHeadAimingTarget #78 0x0040
    endif
    end
  endevent
  event 33 0x0051
    ssBoxDisable #17
    ssCmd4D #47
    ssNpcDisable 0x8202
    ssNpcDisable 0x8200
    ssNpcDisable 0x8206
    ssNpcEnable 0x8204
    ssNpcStop 0x8204
    ssGabeTeleport #66 0x0011
    ssNpcSetHeadAimingTarget #75 0x0040
    ssNpcSetHeadAimingTarget #79 0x0040
    ssXAPlay #11
    ssTimerSet #5 0x00A0
    end
  endevent
  event 8 0x0005
    ssTimerSet #6 0x0078
    end
  endevent
  event 8 0x0006
    end
  endevent
  event 18 0x0051
    ssTimerSet #5 0x0000
    ssTimerSet #6 0x0000
    end
  endevent
  event 34 0x0051
    ssXAStop #0
    ssBoxEnable #17
    ssCmd4C #47 0x0048
    ssNpcDisable 0x8204
    ssCheckpoint #0
    ssScriptEnable #8
    end
  endevent
  event 3 0x0022
    ssXARadio #96 0x0000
    ssBoxDisable #34
    ssBoxEnable #35
    ssBoxEnable #36
    ssTimerSet #12 0x003C
    end
  endevent
  event 3 0x0023
    ssXAPlayLow 0x00FA
    ssTimerSet #11 0x0064
    end
  endevent
  event 4 0x0023
    ssTimerSet #11 0x0000
    end
  endevent
  event 3 0x0024
    ssXAPlayLow 0x00FA
    ssTimerSet #11 0x0064
    end
  endevent
  event 4 0x0024
    ssTimerSet #11 0x0000
    end
  endevent
  event 8 0x000B
    ssCmd08 #2 0x0002
    end
  endevent
  event 8 0x000C
    ssCmd08 #0 0x0002
    end
  endevent
  event 10 0x001E
    ssNpcDisable 0x8310
    ssGobjShow #28
    ssCmd08 #4 0x0004
    ssTimerSet #13 0x0028
    end
  endevent
  event 8 0x000D
    ssGobjEnable #59
    end
  endevent
  event 3 0x001E
    ssNpcEnable 0x8310
    ssNpcForcePath #58 0x0004
    ssNpcCrouch #56 0x0001
    ssNpcCrouch #57 0x0001
    ssNpcStop #56
    ssNpcStop #56
    ssNpcSetTarget 0x8310 0x0040
    ssBoxDisable #30
    end
  endevent
  event 9 0x003A
    ssNpcCrouch #58 0x0001
    end
  endevent
  event 33 0x003B
    ssGabeTeleport #68 0x0014
    ssNpcActivateImmediate #34
    ssModelOp #4 0x0022
    ssNpcInvulnerable #34
    ssScriptEnable #2
    ssNpcEnable 0x8213
    ssNpcForcePath #24 0x0002
    ssNpcForcePath #25 0x0002
    ssNpcStop #34
    ssNpcSetFireMode 0x8213 #3
    ssNpcSetMissFire 0x8213 #1
    ssNpcMoveNormal #34
    ssNpcForcePath #34 0x0002
    ssNpcSetFireMode #34 0x0003
    ssNpcSetMissFire #34 0x0001
    ssNpcSetTarget 0x8213 #34
    ssNpcSetTarget #34 0x0018
    end
  endevent
  event 9 0x0018
    if
      cond ssDATAIsEqual 0x0002
    then
      ssTimerSet #7 0x0028
    endif
    end
  endevent
  event 9 0x0019
    if
      cond ssDATAIsEqual 0x0002
    then
      ssTimerSet #10 0x0014
    endif
    end
  endevent
  event 9 0x0022
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcStop #34
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcStop #34
      ssNpcCrouch #34 0x0001
    endif
    end
  endevent
  event 8 0x000A
    ssNpcSetTarget #25 0x001C
    end
  endevent
  event 8 0x0007
    ssXAPlay 0x009C
    ssTimerSet #8 0x0028
    end
  endevent
  event 8 0x0008
    ssNpcSetFireMode 0x8213 #1
    ssNpcRun 0x8213 #1
    ssNpcSetFireMode #34 0x0001
    ssNpcDestinationPoint #24 0x0000
    ssNpcDestinationPoint #25 0x0000
    ssNpcMoveNormal #34
    ssNpcForcePath #34 0x0004
    ssTimerSet #9 0x0005
    end
  endevent
  event 8 0x0009
    ssVarSet #28 0x0001
    ssXAStop #0
    ssCmd4B #11
    ssGobjDamage #28 0x03E8
    ssGobjDamage #31 0x03E8
    ssGobjDamage #32 0x03E8
    ssGobjDamage #33 0x03E8
    end
  endevent
  event 34 0x003B
    ssXAStop #0
    ssCmd4D #11
    ssGobjEnable #26
    end
  endevent
  leftover 0x00000000
endscript

script BONEYARD
  flags 0x00FF0301
  data 0x0008 0x0009 0x000A 0x0000
  start events +48
  event 1 0x0000
    ssNpcEnable 0x8300
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0008
      cond ssNpcIsInViewCone 0x0008 /not,and
      cond ssNpcIsActive 0x0008 /and
    then
      ssNpcDisable #8
    endif
    if
      cond ssNpcIsDown 0x0009
      cond ssNpcIsInViewCone 0x0009 /not,and
      cond ssNpcIsActive 0x0009 /and
    then
      ssNpcDisable #9
    endif
    if
      cond ssNpcIsDown 0x000A
      cond ssNpcIsInViewCone 0x000A /not,and
      cond ssNpcIsActive 0x000A /and
    then
      ssNpcDisable #10
    endif
    end
  endevent
  event 13 0x001B
    ssBoxEnable #23
    ssGobjShow #39
    if
      cond ssVarIsEqual 0x8001 0x0000
    then
      ssGeneratorEnable #7
      ssVarSet 0x8000 #1
    endif
    end
  endevent
  leftover 0x83000600
endscript

script CRANEEPISODE
  flags 0x00FF0201
  data 0x0016 0x0017
  start event 1 +14
  event 1 0x0000
    ssGobjSetDisableNever 0x8200 #1
    ssNpcActivateImmediate 0x8200
    ssGobjSetActivationDist 0x8200
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssGobjRadarBlink #29 0x0001
    endif
    ssDo #0
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0016
      cond ssNpcIsInViewCone 0x0016 /not,and
      cond ssNpcIsActive 0x0016 /and
    then
      ssGobjSetDisableNever #22 0x0000
      ssGobjSetActivationDist #22
      ssNpcDisable #22
    endif
    if
      cond ssNpcIsDown 0x0017
      cond ssNpcIsInViewCone 0x0017 /not,and
      cond ssNpcIsActive 0x0017 /and
    then
      ssGobjSetDisableNever #23 0x0000
      ssGobjSetActivationDist #23
      ssNpcDisable #23
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssGobjRadarBlink #29 0x0001
    endif
    end
  endevent
  event 10 0x001D
    ssBoxEnable #7
    ssGobjRadarBlink #29 0x0000
    ssCmd4B #0
    ssCmd08 #4 0x0001
    ssBoxDisable #20
    ssVarSet 0x8004 #1
    end
  endevent
  event 3 0x000D
    ssGobjSetDisableNever 0x8200 #0
    ssGobjSetActivationDist 0x8200
    ssNpcEnable #103
    ssBoxEnable #14
    ssBoxDisable #13
    end
  endevent
  event 3 0x0018
    ssGeneratorDisable #0
    end
  endevent
  event 4 0x0018
    ssGeneratorEnable #0
    end
  endevent
  event 3 0x000E
    ssGobjSetDisableNever 0x8200 #1
    ssGobjSetActivationDist 0x8200
    ssBoxEnable #13
    ssBoxDisable #13
    end
  endevent
  event 11 0x0000
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    ssGeneratorEnable #4
    ssGeneratorSetMaxActive #0 0x0004
    ssGeneratorSetMaxActive #1 0x0004
    ssGeneratorSetMaxActive #2 0x0004
    ssGeneratorSetMaxActive #3 0x0004
    ssGeneratorSetMaxActive #4 0x0004
    end
  endevent
  event 11 0x0001
    ssGeneratorDisable #0
    ssGeneratorDisable #1
    ssGeneratorDisable #2
    ssGeneratorDisable #3
    ssGeneratorDisable #4
    end
  endevent
  leftover 0x82003800
endscript

script ACTIVATION
  flags 0x01050601
  data 0x0008 0x0009 0x000A 0x009A 0x0004 0x0000
  timers 0
  timerpad 0x424F
  start event 11
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8004 0x0001
      cond ssVarIsEqual 0x8005 0x0001 /and
    then
      ssBoxEnable #19
      ssVarSet 0x8005 #3
    endif
    end
  endevent
  event 16 0x0000
    ssGobjHide #38
    end
  endevent
  event 3 0x000C
    if
      cond ssObjectiveIsCompleted 0x0001
    then
      ssCheckpoint #0
      ssBoxDisable #12
    endif
    if
      cond ssObjectiveIsCompleted 0x0001 /not
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssXARadio 0x0092 #0
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 3 0x0014
    ssCmd08 #2 0x0001
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x000E
    ssNpcDisable 0x8300
    ssScriptDisable #10
    end
  endevent
  event 3 0x000F
    ssScriptDisable #11
    ssScriptEnable #10
    ssBoxDisable #15
    ssBoxEnable #16
    end
  endevent
  event 3 0x0010
    ssBoxDisable #16
    ssBoxEnable #15
    ssScriptEnable #11
    end
  endevent
  event 10 0x000D
    ssCmd4B #0
    ssGabeAddAmmo #28 0x0002
    ssGobjHide 0x0099
    ssGobjShow 0x009B
    end
  endevent
  event 10 0x001D
    ssGobjHide 0x009A
    ssGobjShow 0x009C
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssBoxEnable #1
    ssScriptDisable #10
    ssScriptEnable #9
    ssNpcDisable #9
    ssNpcDisable #10
    end
  endevent
  event 3 0x001D
    ssBoxDisable #1
    ssBoxEnable #29
    ssScriptEnable #10
    ssVarSet 0x8001 #1
    end
  endevent
  event 23 0x0040
    ssNpcSetVisibilityDistances #0 0x0000
    ssFogTerrain 0x09C4 #2
    ssGobjSetDisableNever 0x8203 #0
    ssGobjSetActivationDist 0x8203
    ssBoxEnable #3
    ssBoxEnable #10
    ssScriptEnable #4
    ssScriptEnable #3
    if
      cond ssBoxIsInUse 0x000A
    then
      ssBoxEnable #2
    endif
    end
  endevent
  event 3 0x000A
    ssBoxEnable #2
    end
  endevent
  event 4 0x0002
    ssBoxDisable #2
    end
  endevent
  event 3 0x0016
    ssGobjDamage #64 0x03E8
    ssGobjDamage #64 0x03E8
    ssGobjDamage #64 0x03E8
    ssGobjDamage #64 0x03E8
    end
  endevent
  event 3 0x0017
    ssGobjDamage #64 0x03E8
    ssGobjDamage #64 0x03E8
    ssGobjDamage #64 0x03E8
    ssGobjDamage #64 0x03E8
    end
  endevent
  event 3 0x0030
    ssBoxDisable #48
    ssXARadio 0x01B8 #0
    end
  endevent
  event 3 0x0007
    ssGobjShow #51
    end
  endevent
  event 4 0x0007
    ssGobjHide #51
    end
  endevent
  event 3 0x0008
    ssGobjShow #52
    end
  endevent
  event 4 0x0008
    ssGobjHide #52
    end
  endevent
  event 3 0x0009
    ssGobjShow #53
    end
  endevent
  event 4 0x0009
    ssGobjHide #53
    end
  endevent
  tail 0x329C
  leftover 0x46000002
endscript

script TRUELEVELSTART
  flags 0x00FF0801
  data 0x009B 0x009C 0x001C 0x0033 0x0034 0x0035 0x009A 0x0004
  start 0x144
  event 1 0x0000
    ssScriptEnable #12
    ssScriptEnable #11
    ssScriptEnable #1
    ssGobjEnable #70
    ssGobjHide 0x8300
    ssGobjHide #122
    ssGobjHide #119
    ssGobjHide #38
    ssGobjHide #39
    ssGobjHide 0x8303
    ssGabeAddAmmo #21 0x0003
    ssNpcSetVisibilityDistances #16 0x0000
    ssFogTerrain 0x0C80 #1
    end
  endevent
  event 33 0x0046
    ssSectorOp #0 0x0005
    ssSectorOp #0 0x0008
    ssXAPlay #35
    end
  endevent
  event 34 0x0046
    ssXAStop #0
    ssGobjChangeData #11 0x0000
    ssSectorOp #1 0x0005
    ssSectorOp #1 0x0008
    ssGobjShow #122
    ssGobjShow #119
    ssGobjSetDisableNever 0x8206 #1
    ssGobjSetActivationDist 0x8206
    ssScriptDisable #13
    end
  endevent
  leftover 0x424F4726
endscript

script LEVEL
  flags 0x00000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x13C
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #0
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssScriptEnable #13
      ssVarSet #7 0x0001
    endif
    end
  endevent
  leftover 0x00000000
endscript
