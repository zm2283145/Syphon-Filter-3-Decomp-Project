; JUNGLE3.SS: 11 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00FF0001
  start events +0
  leftover 0x00000000
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00010201
  data 0x0018 0x0000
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
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0018
    then
      ssNpcChangeWeapon 0x8100 #24
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001A
    then
      ssNpcChangeWeapon 0x8100 #26
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001B
    then
      ssNpcChangeWeapon 0x8100 #27
      ssNpcSetFireMode 0x8100 #1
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
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x001F
    then
      ssNpcChangeWeapon 0x8100 #31
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0020
    then
      ssNpcChangeWeapon 0x8100 #32
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0021
    then
      ssNpcChangeWeapon 0x8100 #33
      ssNpcSetFireMode 0x8100 #1
    endif
    if
      cond ssWeaponIsEqual 0x0001 0x0025
    then
      ssNpcChangeWeapon 0x8100 #37
    endif
    ssScriptDisable #1
    end
  endevent
  leftover 0x81002B5F
endscript

script RHOEMEREND
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssBoxDisable #0
    ssBoxDisable #1
    ssNpcEnable #29
    ssNpcStop #29
    ssNpcSetTarget #29 0x0039
    ssNpcSetTargetHitProbability #29 0x0003
    ssNpcSetFireMode #29 0x0003
    ssGobjSetDisableNever #29 0x0001
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssNpcRun #29 0x0001
    ssNpcForcePath #29 0x0007
    end
  endevent
  event 9 0x001D
    ssNpcMoveNormal #29
    end
  endevent
  event 31 0x001D
    ssTimerSet #0 0x000A
    ssNpcSetFireMode #29 0x0001
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode #29 0x0003
    end
  endevent
  event 13 0x001D
    ssXAPlay 0x00A7
    end
  endevent
  event 5 0x00A7
    ssTimerSet #1 0x0001
    end
  endevent
  event 8 0x0001
    if
      cond ssNpcIsDown 0x0012 /not
    then
      ssXAStop #0
      ssCmd00 #10
      ssXAPlay 0x0235
    endif
    if
      cond ssNpcIsDown 0x0012
    then
      ssXAStop #0
      ssCmd08 #4 0x0000
      ssGobjEnable #23
    endif
    end
  endevent
  event 5 0x0235
    ssXAStop #0
    ssCmd08 #4 0x0000
    ssGobjEnable #23
    end
  endevent
  leftover 0x00A7C505
endscript

script PILOTMOVIE
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x000A
      cond ssNpcIsDown 0x0012 /and
      cond ssNpcIsDown 0x0038 /not,and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssNpcCrouch #56 0x0000
      ssGobjEnable #5
    endif
    end
  endevent
  event 33 0x0005
    ssXAPlay 0x00A6
    ssNpcChangeWeapon #56 0x0003
    ssGabeTeleport #63 0x0005
    ssNpcCrouch #56 0x0000
    ssNpcTeleportToPoint #56 0x0001
    ssGobjLookAt #56 0x0039
    ssNpcSetFireMode #56 0x0001
    ssNpcSetTarget #56 0x0039
    ssNpcSetVisibilityDistances #1 0x0001
    end
  endevent
  event 34 0x0005
    ssXAStop #0
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 31 0x0038
    ssNpcSetFireMode #56 0x0003
    end
  endevent
  leftover 0x5E810039
endscript

script COCKPIT
  flags 0x02020501
  data 0x0038 0x0012 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 2 +21
  event 1 0x0000
    ssNpcStop #18
    ssGobjEnable #3
    end
  endevent
  event 33 0x0003
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssGabeTeleport #62 0x0001
    endif
    if
      cond ssVarIsEqual 0x8001 0x0002
    then
      ssGabeTeleport #64 0x0001
      ssNpcActivateImmediate #24
      ssModelOp #4 0x0018
      ssNpcSetTarget #24 0x003A
      ssNpcSetFireMode #24 0x0003
      ssScriptEnable #1
      ssVarSet #3 0x0001
    endif
    if
      cond ssVarIsEqual 0x8001 0x0003
    then
      ssGabeTeleport #65 0x0001
    endif
    ssNpcInvulnerable #58
    ssXAPlay 0x00B5
    ssNpcEnable #58
    ssNpcRun #58 0x0001
    ssNpcChangeWeapon #58 0x0000
    ssNpcForcePath #58 0x0009
    ssNpcSetTarget #58 0x0039
    ssNpcSetFireMode #58 0x0001
    ssNpcSetMissFire #58 0x0001
    ssNpcSetTarget #58 0x0039
    end
  endevent
  event 34 0x0003
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssModelOp #5 0x0018
      ssVarSet #3 0x0063
    endif
    ssNpcDisable #58
    ssGobjHide #0
    ssVarSet #2 0x0001
    ssGeneratorEnable #1
    ssBoxEnable #2
    ssTimerSet #1 0x001E
    if
      cond ssBoxIsInUse 0x0002
    then
      ssNpcEnable 0x8200
    endif
    end
  endevent
  event 8 0x0001
    ssBoxEnable #20
    ssBoxEnable #21
    ssBoxEnable #22
    end
  endevent
  event 3 0x0008
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssGeneratorEnable #1
    endif
    end
  endevent
  event 4 0x0008
    ssGeneratorDisable #1
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssGabeIsNear 0x003A 0x0008 /and
    then
      ssVarSet #4 0x0063
      ssNpcDestinationPoint #24 0x0001
    endif
    end
  endevent
  event 10 0x003D
    ssBoxDisable #14
    ssBoxEnable #13
    ssGobjShow #20
    ssGobjHide #19
    ssVarSet 0x8000 #1
    ssCmd4B #47
    ssTimerSet #0 0x0064
    end
  endevent
  event 8 0x0000
    ssCmd4D #47
    ssCmd4B #48
    end
  endevent
  event 3 0x0002
    ssNpcEnable 0x8200
    end
  endevent
  event 4 0x0002
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssNpcSetAwareness #18 0x0002
    ssNpcSetTarget #18 0x0039
    ssNpcForcePath #18 0x0008
    end
  endevent
  event 9 0x0012
    ssNpcCrouch #18 0x0001
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssCheckpoint #0
    ssScriptEnable #2
    end
  endevent
  leftover 0x6A800003
endscript

script GENERATORSIN
  flags 0x00FF0001
  start events +0
  event 3 0x0004
    ssNpcEnable #21
    ssNpcEnable #22
    end
  endevent
  event 4 0x0004
    ssNpcDisable #21
    ssNpcDisable #22
    end
  endevent
  event 3 0x0006
    ssNpcEnable #30
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x001E
      cond ssNpcIsInViewCone 0x001E /not,and
      cond ssNpcIsActive 0x001E /and
    then
      ssNpcDisable #30
      ssBoxDisable #6
    endif
    end
  endevent
  leftover 0x00000000
endscript

script FACESWAPPING
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcSetTexture #58 0x0009
    ssNpcSetTexture #29 0x000A
    ssNpcSetTexture #56 0x0008
    ssNpcSetTexture #18 0x0007
    ssNpcSetTexture #30 0x0003
    ssNpcSetTexture #21 0x0001
    ssNpcSetTexture #22 0x0002
    end
  endevent
  event 16 0x0000
    ssNpcSetTexture #58 0x0009
    ssNpcSetTexture #29 0x000A
    ssNpcSetTexture #56 0x0008
    ssNpcSetTexture #18 0x0007
    ssNpcSetTexture #30 0x0003
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #5
    end
  endevent
  leftover 0x00000000
endscript

script SOUNDS
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxDisable #14
    ssBoxDisable #13
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x000E
    then
      ssCmd4B #49
    endif
    if
      cond ssBoxIsInUse 0x000D
    then
      ssCmd4B #50
    endif
    end
  endevent
  event 3 0x000E
    ssCmd4B #49
    end
  endevent
  event 4 0x000E
    ssCmd4D #49
    end
  endevent
  event 3 0x000D
    ssCmd4B #50
    end
  endevent
  event 4 0x000D
    ssCmd4D #50
    end
  endevent
  event 40 0x0038
    ssCmd4D #37
    end
  endevent
  leftover 0x00000000
endscript

script XASTUFF
  flags 0x00000101
  data 0x0000 0x0000
  start event 2
  event 3 0x0000
    if
      cond ssNpcIsDown 0x0016
    then
      ssBoxDisable #0
      ssGobjEnable #7
    endif
    end
  endevent
  event 33 0x0007
    ssXARadio 0x00A5 #1
    end
  endevent
  event 34 0x0007
    ssXAStop #0
    end
  endevent
  event 40 0x0016
    if
      cond ssBoxIsInUse 0x0000
    then
      ssBoxDisable #0
      ssGobjEnable #7
    endif
    end
  endevent
  leftover 0xFF0000A5
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #2
    end
  endevent
  event 16 0x0000
    ssCmd4B #37
    ssCmd4B #49
    end
  endevent
  event 33 0x0002
    ssXARadio #48 0x0001
    ssBoxEnable #14
    ssCmd4B #49
    end
  endevent
  event 34 0x0002
    ssXAStop #0
    ssScriptEnable #5
    ssCmd4B #37
    ssNpcEnable #21
    ssNpcEnable #22
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start events +48
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssBoxDisable #2
    ssScriptEnable #8
    ssScriptEnable #7
    ssScriptEnable #6
    ssScriptEnable #3
    ssGobjHide #20
    ssGobjHide #1
    ssBoxDisable #18
    ssBoxDisable #20
    ssBoxDisable #21
    ssBoxDisable #22
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssScriptEnable #9
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 40 0x0038
    ssCmd1E #2 0x0000
    end
  endevent
  event 3 0x0013
    ssBoxDisable #19
    ssScriptEnable #4
    end
  endevent
  event 3 0x000F
    ssVarSet #1 0x0001
    end
  endevent
  event 3 0x0010
    ssVarSet #1 0x0002
    end
  endevent
  event 3 0x0011
    ssVarSet #1 0x0003
    end
  endevent
  event 3 0x0012
    ssGeneratorBegone #0
    ssGeneratorBegone #1
    ssScriptDisable #5
    ssGobjHide #0
    ssGobjHide #19
    ssGobjShow #20
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssBoxDisable #18
    ssBoxDisable #19
    ssScriptEnable #2
    end
  endevent
  event 3 0x0001
    ssGobjShow #1
    end
  endevent
  event 4 0x0001
    ssGobjHide #1
    end
  endevent
  leftover 0x00000000
endscript
