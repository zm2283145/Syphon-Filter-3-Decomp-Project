; AFRICA2.SS: 12 level scripts (format: docs/LEVEL_SCRIPTS.md)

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
    ssNpcSetTexture #33 0x0004
    ssNpcSetTexture #34 0x0004
    ssNpcSetTexture 0x0088 #3
    ssNpcSetTexture 0x0089 #3
    ssNpcSetTexture #2 0x0005
    ssNpcSetTexture #3 0x0006
    ssNpcSetTexture #5 0x0007
    ssNpcSetTexture #6 0x0008
    ssNpcSetTexture #39 0x0009
    ssNpcSetTexture #40 0x000A
    ssNpcSetTexture #41 0x000B
    ssNpcSetTexture #42 0x0005
    ssNpcSetTexture #43 0x0006
    ssNpcSetTexture #44 0x0007
    ssNpcSetTexture #45 0x0008
    ssNpcSetTexture #46 0x0009
    ssNpcSetTexture #47 0x000A
    ssNpcSetTexture #48 0x000B
    ssNpcSetTexture #109 0x0005
    ssNpcSetTexture #110 0x0006
    ssNpcSetTexture #111 0x0007
    ssNpcSetTexture #112 0x0008
    ssNpcSetTexture #94 0x0009
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #8
    end
  endevent
  leftover 0x00000000
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00030401
  data 0x003C 0x003D 0x003E 0x0000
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
    ssScriptDisable #1
    end
  endevent
  leftover 0x0003A400
endscript

script SOUNDSCRIPT
  flags 0x11FF0001
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start events +0
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0010
    then
      ssCmd4C #5 0x008D
    endif
    if
      cond ssBoxIsInUse 0x0011
    then
      ssCmd4C #5 0x008E
    endif
    if
      cond ssBoxIsInUse 0x0012
    then
      ssCmd4C #5 0x008F
    endif
    if
      cond ssBoxIsInUse 0x0013
    then
      ssCmd4C #5 0x0090
    endif
    if
      cond ssBoxIsInUse 0x0014
    then
      ssCmd4C #5 0x0091
    endif
    if
      cond ssBoxIsInUse 0x0015
    then
      ssCmd4C #5 0x0092
    endif
    if
      cond ssBoxIsInUse 0x0016
    then
      ssCmd4C #5 0x0093
    endif
    if
      cond ssBoxIsInUse 0x0017
    then
      ssCmd4C #5 0x0094
    endif
    if
      cond ssBoxIsInUse 0x0018
    then
      ssCmd4C #5 0x0095
    endif
    if
      cond ssBoxIsInUse 0x0019
    then
      ssCmd4C #5 0x0096
    endif
    if
      cond ssBoxIsInUse 0x001A
    then
      ssCmd4C #5 0x0097
    endif
    if
      cond ssBoxIsInUse 0x001B
    then
      ssCmd4C #5 0x0098
    endif
    if
      cond ssBoxIsInUse 0x001C
    then
      ssCmd4C #5 0x0099
    endif
    end
  endevent
  event 3 0x0010
    ssCmd4C #5 0x008D
    end
  endevent
  event 4 0x0010
    ssCmd4D #5
    end
  endevent
  event 3 0x0011
    ssCmd4C #5 0x008E
    end
  endevent
  event 4 0x0011
    ssCmd4D #5
    end
  endevent
  event 3 0x0012
    ssCmd4C #5 0x008F
    end
  endevent
  event 4 0x0012
    ssCmd4D #5
    end
  endevent
  event 3 0x0013
    ssCmd4C #5 0x0090
    end
  endevent
  event 4 0x0013
    ssCmd4D #5
    end
  endevent
  event 3 0x0014
    ssCmd4C #5 0x0091
    end
  endevent
  event 4 0x0014
    ssCmd4D #5
    end
  endevent
  event 3 0x0015
    ssCmd4C #5 0x0092
    end
  endevent
  event 4 0x0015
    ssCmd4D #5
    end
  endevent
  event 3 0x0016
    ssCmd4C #5 0x0093
    end
  endevent
  event 4 0x0016
    ssCmd4D #5
    end
  endevent
  event 3 0x0017
    ssCmd4C #5 0x0094
    end
  endevent
  event 4 0x0017
    ssCmd4D #5
    end
  endevent
  event 3 0x0018
    ssCmd4C #5 0x0095
    end
  endevent
  event 4 0x0018
    ssCmd4D #5
    end
  endevent
  event 3 0x0019
    ssCmd4C #5 0x0096
    end
  endevent
  event 4 0x0019
    ssCmd4D #5
    end
  endevent
  event 3 0x001A
    ssCmd4C #5 0x0097
    end
  endevent
  event 4 0x001A
    ssCmd4D #5
    end
  endevent
  event 3 0x001B
    ssCmd4C #5 0x0098
    end
  endevent
  event 4 0x001B
    ssCmd4D #5
    end
  endevent
  event 3 0x001C
    ssCmd4C #5 0x0099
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
  tail 0x0004
  leftover 0x00179300
endscript

script XAQUIPS
  flags 0x01080B01
  data 0x002D 0x002E 0x002F 0x0030 0x0005 0x0006 0x0002 0x0003 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x1A8
  event 25 0x8800
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssVarInc #8
      ssDo #1
      ssVarSet #9 0x0063
      ssTimerSet #0 0x012C
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssXAPlayLow 0x0170
    endif
    if
      cond ssVarIsEqual 0x0008 0x0002
    then
      ssXAPlayLow 0x01D6
    endif
    if
      cond ssVarIsEqual 0x0008 0x0003
    then
      ssXAPlayLow 0x020C
    endif
    if
      cond ssVarIsEqual 0x0008 0x0004
    then
      ssXAPlayLow 0x01F5
    endif
    if
      cond ssVarIsEqual 0x0008 0x0005
    then
      ssXAPlayLow 0x021C
      ssScriptDisable #3
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #9 0x0000
    end
  endevent
  event 6 0x0002
    ssVarSet #10 THIS
    end
  endevent
  event 25 0x200A
    ssDo #0
    end
  endevent
  leftover 0x00000000
endscript

script ELEVATORMOVEMENT
  flags 0x05030701
  data 0x0027 0x0028 0x0029 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 5 +29
  event 1 0x0000
    ssGobjSetDisableNever 0x8300 #1
    ssGobjSetActivationDist 0x8300
    ssNpcActivateImmediate 0x8300
    ssNpcStop 0x8300
    ssTimerSet #0 0x0008
    ssNpcTeleportToPoint #39 0x0000
    ssNpcTeleportToPoint #40 0x0000
    ssNpcTeleportToPoint #41 0x0000
    ssNpcSetFireMode #33 0x0003
    ssTimerSet #4 0x01F4
    end
  endevent
  event 8 0x0000
    ssGobjMessage #52 0x0021
    ssCmd4B #41
    end
  endevent
  event 8 0x0004
    ssNpcSetHeadShot #33 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcTrackElevator #39 0x0034
      ssNpcTrackElevator #40 0x0034
      ssNpcTrackElevator #41 0x0034
    endif
    if
      cond ssNpcIsDown 0x0027
      cond ssNpcIsDown 0x0028 /and
      cond ssNpcIsDown 0x0029 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssTimerSet #3 0x003C
      ssVarSet #4 0x0001
      ssVarSet #5 0x0001
    endif
    if
      cond ssGabeIsNear 0x0021 0x0050 /not
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssNpcSetTarget 0x8300 #33
      ssNpcSetHeadShot 0x8300 #1
    endif
    end
  endevent
  event 8 0x0003
    ssGobjEnable #50
    end
  endevent
  event 33 0x0032
    ssGabeTeleport #116 0x0016
    ssGobjSetDisableNever 0x8300 #0
    ssGobjSetActivationDist 0x8300
    ssGobjSetDisableNever #33 0x0000
    ssGobjSetActivationDist #33
    ssNpcDisable 0x8300
    ssNpcDisable #33
    ssNpcDisable 0x0089
    ssNpcActivateImmediate #62
    ssNpcInvulnerable #62
    ssGobjForceSorting #62 0x0004
    ssNpcStop #62
    ssNpcStop #34
    ssScriptEnable #1
    ssModelOp #4 0x003E
    ssNpcSetHeadAimingTarget #62 0x0022
    ssNpcSetHeadAimingTarget #34 0x003E
    ssNpcEnable #34
    ssNpcInvulnerable #34
    ssTimerSet #2 0x001E
    end
  endevent
  event 8 0x0002
    ssGobjMessage #49 0x0012
    ssXAPlay 0x0138
    end
  endevent
  event 21 0x0031
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssGobjMessage #52 0x0021
    endif
    end
  endevent
  event 34 0x0032
    if
      cond ssNpcIsDown 0x005E /not
      cond ssObjectiveIsCompleted 0x0003 /and
    then
      ssCmd00 #7
    endif
    ssNpcDisable #62
    ssModelOp #5 0x003E
    ssCmd4D #5
    ssGobjEnable #53
    end
  endevent
  event 21 0x0034
    ssCmd4D #41
    ssCmd4B #42
    ssVarSet #3 0x0001
    ssGobjMessage #49 0x0012
    ssNpcTeleportToPoint #39 0x0001
    ssNpcTeleportToPoint #40 0x0001
    ssNpcTeleportToPoint #41 0x0001
    ssTimerSet #1 0x001E
    end
  endevent
  event 8 0x0001
    ssNpcMoveNormal 0x8300
    end
  endevent
  leftover 0x00000000
endscript

script INCREDIBLEFLYINGSMITTY
  flags 0x05080D01
  data 0x003D 0x0089 0x006D 0x006F 0x006D 0x006F 0x006E 0x0070 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 14 +12
  event 1 0x0000
    end
  endevent
  event 16 0x0000
    if
      cond ssNpcIsDown 0x0089
    then
      ssGobjSetDisableNever 0x008A #1
      ssNpcEnable 0x008A
      ssTimerSet #4 0x0008
    endif
    end
  endevent
  event 3 0x0027
    if
      cond ssObjectiveIsCompleted 0x0004
    then
      ssGobjEnable #87
      ssBoxDisable #39
    endif
    end
  endevent
  event 8 0x0004
    ssNpcDeath 0x008A 0x0078
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0088 0x000A
      cond ssNpcIsActive 0x0088 /and
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssXAPlayGobjLow 0x00C4 0x0088
      ssVarSet #8 0x0001
    endif
    if
      cond ssNpcIsDead 0x001F
      cond ssObjectiveIsCompleted 0x0005 /not,and
    then
      ssCmd08 #2 0x0005
    endif
    if
      cond ssGeneratorIsDead 0x0003
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssNpcSetFireMode #33 0x0000
      ssNpcSetHeadShot #33 0x0000
      ssVarSet #9 0x0001
      ssNpcForcePath #33 0x0007
    endif
    if
      cond ssGabeIsNear 0x0021 0x000F
      cond ssVarIsEqual 0x000A 0x0000 /and
    then
      ssVarSet #10 0x0001
      ssGobjEnable #35
    endif
    if
      cond ssBoxIsInUse 0x0028
      cond ssObjectiveIsCompleted 0x0004 /and
      cond ssVarIsEqual 0x000C 0x0000 /and
    then
      ssVarSetInfo #11 0x0000
      if
        cond ssWeaponIsEqual 0x000B 0x001F
      then
        ssBoxDisable #40
        ssGobjEnable #87
        ssVarSet #12 0x0001
      endif
      if
        cond ssWeaponIsEqual 0x000B 0x0020
      then
        ssBoxDisable #40
        ssGobjEnable #87
        ssVarSet #12 0x0001
      endif
      if
        cond ssWeaponIsEqual 0x000B 0x0018
      then
        ssBoxDisable #40
        ssGobjEnable #87
        ssVarSet #12 0x0001
      endif
    endif
    end
  endevent
  event 13 0x001F
    ssBoxDisable #6
    end
  endevent
  event 40 0x0088
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0021
    ssCmd1E #2 0x0000
    end
  endevent
  event 33 0x0023
    ssGabeTeleport #121 0x0017
    ssNpcCrouch #33 0x0000
    ssNpcTeleportToPoint #33 0x0007
    ssGeneratorDeactivate #3
    ssTimerSet #3 0x001E
    end
  endevent
  event 8 0x0003
    ssNpcCrouch #33 0x0000
    ssXAPlay #107
    end
  endevent
  event 34 0x0023
    ssXAStop #0
    ssNpcForcePath #33 0x000F
    end
  endevent
  event 31 0x0021
    if
      cond ssNpcIsDown 0x0021 /not
    then
      ssNpcSetHitpoints #33 0x00C8
    endif
    end
  endevent
  event 3 0x0027
    if
      cond ssObjectiveIsCompleted 0x0004
    then
      ssGobjEnable #87
    endif
    end
  endevent
  event 9 0x0021
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcCrouch #33 0x0001
      ssNpcStop #33
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssNpcMoveNormal #33
      ssScriptEnable #4
      ssXAPlayGobjLow 0x01D5 #33
    endif
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssBoxEnable #38
    ssNpcEnable 0x0088
    ssNpcStop 0x0088
    ssNpcSetHeadAimingTarget 0x0088 0x0072
    ssNpcCrouch 0x0088 #1
    ssNpcSetFireMode 0x0088 #1
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssBoxEnable #29
    ssNpcDisable 0x0088
    end
  endevent
  event 33 0x0057
    ssXAStop #0
    ssVarSet 0x8006 #1
    ssBoxDisable #1
    ssGabeTeleport #118 0x0017
    ssNpcActivateImmediate 0x8400
    ssScriptEnable #1
    ssGobjSetDisableNever 0x0089 #1
    ssNpcSetMissFire 0x0089 #1
    ssNpcSetFireMode 0x0089 #3
    ssModelOp #4 0x003D
    ssNpcStop #61
    ssNpcSetAwareness #61 0x0000
    ssNpcSetTargetHitProbability 0x8204 #3
    ssNpcSetTarget 0x8204 0x0089
    end
  endevent
  event 40 0x0089
    ssGobjDamage #125 0x03E8
    ssNpcDisable 0x8204
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal #61
    ssNpcForcePath #61 0x0002
    end
  endevent
  event 9 0x003D
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcCrouch #61 0x0001
      ssTimerSet #1 0x003C
    endif
    end
  endevent
  event 8 0x0001
    ssXAPlay 0x009C
    end
  endevent
  event 34 0x0057
    ssXAStop #0
    ssNpcDisable #61
    ssModelOp #5 0x003D
    ssCmd08 #0 0x0005
    ssBoxEnable #6
    ssBoxEnable #33
    ssNpcEnable 0x8206
    ssXAPlayGobjLow 0x020C 0x006E
    ssNpcSetTarget 0x8206 0x0072
    ssNpcForcePath #110 0x0007
    ssNpcForcePath #112 0x0006
    end
  endevent
  event 10 0x001D
    ssCmd08 #4 0x0005
    ssBoxDisable #39
    ssGeneratorEnable #3
    ssTimerSet #2 0x0032
    ssGabeTeleport #80 0x001A
    end
  endevent
  event 6 0x0003
    ssNpcSetTarget THIS 0x0072
    end
  endevent
  event 3 0x0021
    ssNpcDisable 0x8206
    ssNpcDisable #2
    ssNpcDisable #3
    end
  endevent
  event 8 0x0002
    ssGobjSetDisableNever #33 0x0001
    ssGobjSetActivationDist #33
    ssNpcEnable #33
    ssNpcForcePath #33 0x0003
    ssNpcSetFireMode #33 0x0003
    ssNpcSetTargetHitProbability #33 0x0003
    ssNpcSetHeadShot #33 0x0001
    end
  endevent
  tail 0x001F
  leftover 0x000586C0
endscript

script DAEASTSIDAS
  flags 0x03070B01
  data 0x002D 0x002E 0x002F 0x0030 0x0005 0x0006 0x0002 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start event 17 +15
  event 1 0x0000
    ssNpcEnable 0x8400
    ssNpcStop #46
    ssBoxEnable #46
    ssBoxDisable #9
    ssGeneratorDisable #2
    end
  endevent
  event 25 0x002D
    ssDo #0
    end
  endevent
  event 25 0x002E
    ssDo #0
    end
  endevent
  event 25 0x002F
    ssDo #0
    end
  endevent
  event 25 0x0030
    ssDo #0
    end
  endevent
  event 3 0x0009
    ssNpcEnable 0x8400
    ssNpcStop #46
    ssBoxEnable #46
    ssBoxDisable #9
    ssGeneratorDisable #2
    end
  endevent
  event 3 0x002E
    ssNpcDisable 0x8400
    ssBoxDisable #46
    ssBoxEnable #9
    if
      cond ssNpcIsDown 0x005E
    then
      ssGeneratorEnable #2
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssVarSet #7 0x0001
      ssNpcMoveNormal #46
      ssNpcSetAwareness 0x8400 #2
      ssGeneratorEnable #1
      ssGeneratorEnable #0
    endif
    end
  endevent
  event 6 0x0000
    ssVarSet #9 THIS
    end
  endevent
  event 40 0x2009
    ssTimerSet #2 0x0019
    end
  endevent
  event 8 0x0002
    ssGobjDamage #4 0x03E8
    end
  endevent
  event 3 0x0020
    ssBoxDisable #32
    ssNpcDisable #45
    ssNpcDisable #47
    ssNpcDisable #48
    ssGeneratorDisable #1
    ssGeneratorDisable #0
    ssBoxEnable #31
    ssNpcEnable 0x8304
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssNpcDisable #2
      ssNpcEnable #3
    endif
    end
  endevent
  event 3 0x001F
    ssBoxDisable #31
    ssBoxEnable #32
    ssNpcEnable 0x8400
    ssNpcDisable 0x8304
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssGeneratorEnable #1
      ssGeneratorEnable #0
    endif
    end
  endevent
  event 3 0x0002
    ssNpcDisable 0x8304
    ssBoxDisable #2
    ssBoxEnable #3
    end
  endevent
  event 3 0x0003
    ssNpcEnable 0x8304
    ssBoxEnable #2
    ssBoxDisable #3
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    ssTimerSet #0 0x0064
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0000
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssBoxEnable #0
      ssXARadio #49 0x0000
      ssCmd08 #0 0x0004
      ssVarSet #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
      cond ssVarIsEqual 0x8006 0x0000 /and
    then
      ssXARadio 0x00C5 #0
    endif
    end
  endevent
  event 10 0x0001
    if
      cond ssObjectiveIsEnabled 0x0004 /not
    then
      ssVarSet #10 0x0001
    endif
    ssCmd08 #4 0x0004
    ssBoxEnable #25
    ssGobjShow 0x00AC
    ssGobjShow 0x00AD
    ssGobjShow 0x00AE
    ssGobjShow 0x00AF
    ssGobjShow #113
    ssGobjHide 0x00AB
    ssBoxDisable #29
    ssBoxDisable #38
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssXARadio 0x00F1 #0
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssXARadio #75 0x0000
    endif
    end
  endevent
  event 3 0x0000
    ssNpcDisable #2
    ssNpcEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script MADMAX
  flags 0x09020701
  data 0x005E 0x003C 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 1
  event 0 0x0000
    if
      cond ssGabeIsNear 0x005E 0x0078
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssNpcEnable #94
      ssNpcStop #94
      ssVarSet #6 0x0001
    endif
    if
      cond ssGabeIsNear 0x005E 0x0078 /not
      cond ssVarIsEqual 0x0006 0x0001 /and
    then
      ssNpcDisable #94
      ssVarSet #6 0x0000
    endif
    if
      cond ssBoxIsInUse 0x000E
      cond ssObjectiveIsCompleted 0x0003 /not,and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSetInfo #3 0x0000
      if
        cond ssWeaponIsEqual 0x0003 0x001F
      then
        ssGobjEnable #91
        ssBoxDisable #13
        ssVarSet #4 0x0001
      endif
      if
        cond ssWeaponIsEqual 0x0003 0x0020
      then
        ssGobjEnable #91
        ssBoxDisable #13
        ssVarSet #4 0x0001
      endif
      if
        cond ssWeaponIsEqual 0x0003 0x0018
      then
        ssGobjEnable #91
        ssBoxDisable #13
        ssVarSet #4 0x0001
      endif
    endif
    if
      cond ssBoxIsInUse 0x0024
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssBoxEnable #45
      ssGobjShow #86
      ssCmd4C #59 0x0067
      ssCmd4C #58 0x0067
      ssGobjShow #101
      ssGobjShow #102
      ssGobjShow #95
      ssGobjShow #96
      ssTimerSet #0 0x001E
      ssTimerSet #5 0x000A
      ssVarSet #5 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0025
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssBoxEnable #45
      ssGobjShow #86
      ssCmd4C #59 0x0067
      ssCmd4C #58 0x0067
      ssGobjShow #101
      ssGobjShow #102
      ssGobjShow #95
      ssGobjShow #96
      ssTimerSet #0 0x001E
      ssTimerSet #5 0x000A
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 40 0x005E
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssCmd08 #2 0x0003
      ssVarSet #2 0x0013
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssTimerSet #8 0x001E
      ssBoxEnable #36
      ssBoxEnable #37
    endif
    end
  endevent
  event 8 0x0008
    ssGeneratorEnable #2
    end
  endevent
  event 8 0x0005
    ssCmd4C #59 0x0067
    ssTimerSet #6 0x000A
    end
  endevent
  event 8 0x0006
    ssCmd4C #59 0x0067
    end
  endevent
  event 8 0x0000
    ssGobjEnable #103
    ssCmd4D #58
    ssCmd4C #60 0x0067
    ssTimerSet #1 0x0019
    end
  endevent
  event 3 0x000C
    ssNpcSetHeadAimingTarget #94 0x0072
    ssBoxDisable #12
    ssBoxEnable #13
    end
  endevent
  event 3 0x000D
    if
      cond ssNpcIsDown 0x005E /not
    then
      ssGobjEnable #91
      ssBoxDisable #13
    endif
    end
  endevent
  event 33 0x005B
    ssNpcInvulnerable #60
    ssNpcInvulnerable #94
    ssNpcMoveNormal 0x8200
    ssNpcSetHeadAimingTarget #94 0x003C
    ssNpcSetHeadAimingTarget #60 0x005E
    ssTimerSet #7 0x0003
    ssNpcSetAwareness #94 0x0002
    ssNpcSetFireMode #94 0x0000
    ssNpcStop 0x8200
    ssNpcSetAwareness #60 0x0000
    ssScriptEnable #1
    ssNpcActivateImmediate #60
    ssModelOp #4 0x003C
    ssXAPlay #35
    ssTimerSet #4 0x00D2
    end
  endevent
  event 8 0x0007
    ssNpcSetTarget #94 0x003C
    end
  endevent
  event 8 0x0002
    ssTimerSet #3 0x0064
    end
  endevent
  event 8 0x0003
    ssTimerSet #4 0x005A
    end
  endevent
  event 8 0x0004
    ssNpcSurrender #94 0x0001
    end
  endevent
  event 18 0x005B
    ssNpcSurrender #94 0x0001
    end
  endevent
  event 34 0x005B
    ssXAStop #0
    ssTimerSet #4 0x0000
    ssNpcSetHitpoints #94 0x0001
    ssNpcSetHeadAimingTarget #94 0x0072
    ssNpcDisable #60
    ssGabeTeleport #117 0x000E
    ssModelOp #5 0x003C
    ssCmd08 #4 0x0003
    ssCmd08 #1 0x0000
    ssCmd08 #0 0x0001
    ssVarSet #2 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcEnable #42
    ssNpcForcePath #42 0x0002
    ssNpcSetAwareness #42 0x0002
    ssNpcRun #42 0x0001
    end
  endevent
  event 4 0x000A
    ssNpcSurrender #94 0x0000
    end
  endevent
  event 21 0x0067
    if
      cond ssBoxIsInUse 0x000A
    then
      ssNpcDeath #114 0x0012
    endif
    ssBoxEnable #11
    ssNpcSetHitpoints #103 0x0001
    ssNpcSetHitpoints #37 0x0001
    ssCmd4D #60
    ssCmd4C #61 0x0067
    ssGobjDamage #54 0x03E8
    ssGobjDamage #56 0x03E8
    ssGobjDamage #57 0x03E8
    ssGobjDamage #59 0x03E8
    ssGobjDamage #103 0x03E8
    ssGobjDamage #103 0x03E8
    ssGobjDamage #37 0x03E8
    ssGobjShow #38
    ssGobjHide #37
    ssGobjShow #65
    ssGobjShow #66
    end
  endevent
  tail 0x0184
  leftover 0xFE090001
endscript

script GREATMINEESCAPE
  flags 0x05020601
  data 0x000F 0x0010 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start events +96
  event 1 0x0000
    ssBoxEnable #35
    ssCmd08 #0 0x0002
    ssTimerSet #0 0x0140
    ssBoxEnable #7
    ssBoxEnable #8
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8005 0x0001
    then
      ssGobjMessage #7 0x0010
      ssVarSet 0x8005 0x0064
    endif
    if
      cond ssGabeIsNear 0x006A 0x000A /not
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssVarIsEqual 0x8003 0x0002 /not,and
    then
      ssVarSet #2 0x0002
      ssGobjMessage #7 0x0011
      ssGobjMessage #15 0x0010
      ssTimerSet #3 0x003C
    endif
    if
      cond ssNpcIsDown 0x002C /not
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssGobjDistanceFcn #106 0x002C
      ssVarSetPoint@97 #3
    endif
    if
      cond ssVarIsLessThan 0x0003 0x0006
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssNpcDeath #44 0x0012
      ssVarSet #5 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0004
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssCmd4B #67
      ssVarSet #4 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0004 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssCmd4D #67
      ssVarSet #4 0x0000
    endif
    end
  endevent
  event 16 0x0000
    ssBoxEnable #5
    ssGobjShow #104
    end
  endevent
  event 8 0x0003
    ssCmd08 #2 0x0002
    ssGobjMessage #26 0x0010
    end
  endevent
  event 3 0x0022
    ssVarSet 0x8003 #1
    end
  endevent
  event 21 0x006A
    ssGobjHide #106
    ssGobjShow #0
    ssCmd4D #56
    ssCmd4B #54
    ssNpcSetFireMode #43 0x0003
    ssTimerSet #1 0x0019
    ssTimerSet #4 0x0028
    if
      cond ssBoxIsInUse 0x001E
    then
      ssGabeTeleport #115 0x0006
      ssBoxEnable #4
    else
      ssBoxDisable #30
    endif
    end
  endevent
  event 10 0x006B
    ssBoxDisable #5
    ssTimerSet #0 0x0000
    ssGobjEnable #106
    ssCmd4C #56 0x006A
    ssGabeTeleport #120 0x0004
    ssVarSet #2 0x0001
    end
  endevent
  event 8 0x0001
    ssGobjDamage #0 0x03E8
    ssTimerSet #2 0x003C
    end
  endevent
  event 8 0x0002
    ssBoxDisable #4
    ssGobjMessage #15 0x0011
    ssGobjMessage #26 0x0011
    ssGobjMessage 0x0080 #17
    ssGobjMessage #27 0x0011
    ssGobjMessage #7 0x0011
    ssCmd08 #4 0x0002
    ssCmd4D #11
    ssScriptDisable #8
    end
  endevent
  event 3 0x000F
    ssTimerSet #0 0x0005
    ssTimerSet #3 0x0000
    ssVarSet 0x8003 #2
    ssTimerSet #3 0x0000
    ssVarSet #2 0x0064
    ssNpcEnable #43
    ssNpcSetTarget #43 0x006C
    ssNpcSetAwareness #43 0x0002
    ssNpcSetFireMode #43 0x0001
    end
  endevent
  event 8 0x0004
    ssNpcChangeWeapon #43 0x0008
    ssNpcSetTargetNormal #43
    ssNpcSetFireMode #43 0x0000
    end
  endevent
  event 3 0x0007
    ssNpcEnable #44
    ssNpcRun #44 0x0001
    ssNpcForcePath #44 0x0002
    ssNpcSetTarget #44 0x0072
    ssNpcSetHeadAimingTarget #44 0x0072
    end
  endevent
  event 3 0x0008
    ssNpcForcePath #44 0x0003
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssGobjMessage #7 0x0011
      ssGobjEnable #126
    endif
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjMessage #7 0x0011
      ssGobjMessage #15 0x0010
      ssGobjShow 0x8200
      ssTimerSet #3 0x003C
    endif
    if
      cond ssVarIsEqual 0x8003 0x0002
    then
      ssGobjMessage #7 0x0011
      ssGobjMessage #26 0x0010
      ssGobjShow 0x8200
    endif
    end
  endevent
  event 33 0x007E
    ssGabeTeleport #119 0x0003
    ssGobjMessage 0x0080 #16
    end
  endevent
  tail 0xFE0A
  leftover 0x93800007
endscript

script ACTIVATION
  flags 0x010C0F01
  data 0x000F 0x0010 0x0065 0x0066 0x005F 0x0060 0x00AC 0x00AD 0x00AE 0x00AF 0x0026 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0x234
  event 1 0x0000
    ssGobjHide 0x8200
    ssGobjHide 0x8802
    ssGobjHide 0x820A
    ssGobjHide #65
    ssGobjHide #66
    ssGobjHide #113
    ssGobjHide #86
    ssNpcInvulnerable #103
    ssNpcInvulnerable #37
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x005E 0x0078
      cond ssVarIsEqual 0x000C 0x0000 /and
    then
      ssVarSet #12 0x0001
      ssScriptEnable #7
    endif
    if
      cond ssObjectiveIsCompleted 0x0004
      cond ssVarIsEqual 0x000E 0x0000 /and
    then
      ssScriptEnable #5
      ssVarSet #14 0x0001
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssObjectiveIsCompleted 0x0002
    then
      ssNpcChangeWeapon #43 0x0008
    endif
    ssNpcInvulnerable #103
    ssNpcInvulnerable #37
    end
  endevent
  event 3 0x000B
    ssGobjDamage #114 0x03E8
    ssGobjDamage #114 0x03E8
    end
  endevent
  event 3 0x0009
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #13 0x0001
      ssScriptEnable #6
    endif
    end
  endevent
  event 3 0x0027
    ssScriptEnable #5
    end
  endevent
  event 13 0x001F
    if
      cond ssObjectiveIsCompleted 0x0005 /not
    then
      ssCmd08 #2 0x0005
      ssBoxDisable #6
    endif
    end
  endevent
  event 3 0x0023
    ssGobjHide #104
    end
  endevent
  event 3 0x0005
    ssGobjShow #104
    end
  endevent
  event 4 0x0005
    ssGobjHide #104
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script TRUELEVELSTART
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssGobjEnable 0x0085
    ssScriptEnable #9
    ssScriptEnable #0
    ssCmd4B #11
    ssGobjHide #104
    end
  endevent
  event 33 0x0085
    ssGobjMessage #27 0x0010
    ssTimerSet #0 0x0028
    ssXARadio #118 0x0001
    end
  endevent
  event 8 0x0000
    ssGobjDamage #55 0x03E8
    ssGobjDamage #58 0x03E8
    ssGobjHide 0x008B
    ssGobjHide 0x008C
    ssGobjHide 0x0087
    ssGobjHide 0x008B
    ssGobjHide 0x008C
    ssGobjDamage 0x009C 0x03E8
    ssGobjDamage 0x009D 0x03E8
    end
  endevent
  event 18 0x0085
    ssVarSet 0x8005 #1
    ssXAStop #0
    ssGabeTeleport #122 0x0003
    ssScriptEnable #8
    ssScriptDisable #10
    ssGobjMessage #27 0x0011
    end
  endevent
  event 34 0x0085
    ssXAStop #0
    ssVarSet 0x8005 #1
    ssGabeTeleport #122 0x0003
    ssScriptEnable #8
    ssScriptDisable #10
    ssScriptEnable #2
    ssScriptEnable #3
    end
  endevent
  leftover 0x0011279B
endscript

script LEVEL
  flags 0x00000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x13C
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssScriptEnable #10
      ssVarSet #7 0x0001
    endif
    end
  endevent
  tail 0x0041
  leftover 0x00000000
endscript
