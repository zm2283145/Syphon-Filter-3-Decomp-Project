; TOKYO.SS: 30 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPC_SWAP
  flags 0x00000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 1 +72
  event 1 0x0000
    ssModelOp #0 0x0002
    ssModelOp #1 0x0031
    ssModelOp #1 0x0009
    ssVarSet #0 0x0001
    ssVarSet #1 0x0000
    ssVarSet #2 0x0000
    ssVarSet #3 0x0000
    ssVarSet #4 0x0000
    ssVarSet #5 0x0000
    ssBoxDisable #67
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0002
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet 0x8003 #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0001 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet 0x8003 #2
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet 0x8003 #3
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0001 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet 0x8003 #4
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0001 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet 0x8003 #5
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0001 /and
    then
      ssVarSet 0x8003 0x0063
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssModelOp #3 0x0031
      ssModelOp #3 0x0009
      ssModelOp #3 0x0088
      ssModelOp #3 0x00EE
      ssModelOp #3 0x0032
      ssModelOp #1 0x0009
      ssModelOp #1 0x0031
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet #5 0x0000
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0002
    then
      ssModelOp #3 0x0031
      ssModelOp #3 0x0009
      ssModelOp #3 0x0088
      ssModelOp #3 0x00EE
      ssModelOp #3 0x0032
      ssModelOp #1 0x00EE
      ssModelOp #1 0x0088
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet #5 0x0000
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0003
    then
      ssModelOp #3 0x0031
      ssModelOp #3 0x0009
      ssModelOp #3 0x0088
      ssModelOp #3 0x00EE
      ssModelOp #3 0x0032
      ssModelOp #1 0x0009
      ssModelOp #1 0x0032
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0001
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet #5 0x0000
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0004
    then
      ssModelOp #3 0x0031
      ssModelOp #3 0x0009
      ssModelOp #3 0x0088
      ssModelOp #3 0x00EE
      ssModelOp #3 0x0032
      ssModelOp #1 0x0009
      ssModelOp #1 0x0032
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0001
      ssVarSet #4 0x0000
      ssVarSet #5 0x0000
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0005
    then
      ssModelOp #3 0x0031
      ssModelOp #3 0x0009
      ssModelOp #3 0x0088
      ssModelOp #3 0x00EE
      ssModelOp #3 0x0032
      ssModelOp #1 0x0009
      ssModelOp #1 0x0088
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0001
      ssVarSet #5 0x0000
      ssVarSet 0x8003 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0063
    then
      ssModelOp #3 0x0031
      ssModelOp #3 0x0009
      ssModelOp #3 0x0088
      ssModelOp #3 0x00EE
      ssModelOp #3 0x0032
      ssModelOp #1 0x0009
      ssModelOp #1 0x0032
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet #5 0x0001
      ssVarSet 0x8003 #0
    endif
    end
  endevent
  event 32 0x0009
    end
  endevent
  event 32 0x0031
    end
  endevent
  event 32 0x0032
    end
  endevent
  event 32 0x0088
    end
  endevent
  event 32 0x00EE
    end
  endevent
  leftover 0x00000181
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00030401
  data 0x0059 0x005A 0x005B 0x0000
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

script DAUGHTEROBJECTIVES
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxDisable #25
    ssBoxDisable #24
    ssBoxDisable #58
    ssBoxDisable #57
    end
  endevent
  event 3 0x001F
    ssBoxDisable #31
    ssXARadio 0x00BA #0
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssCmd08 #2 0x0002
    ssXAPlayLow 0x00E1
    end
  endevent
  event 3 0x0019
    ssBoxDisable #25
    ssGeneratorBegone #2
    ssXARadio 0x00F9 #0
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x003A
    ssBoxDisable #58
    ssXARadio 0x00EB #0
    end
  endevent
  event 3 0x0039
    ssBoxDisable #57
    ssXAPlayLow 0x011E
    ssCmd08 #2 0x0004
    end
  endevent
  event 40 0x0032
    if
      cond ssVarIsEqual 0x800F 0x0000
    then
      ssCmd08 #2 0x0002
    endif
    if
      cond ssVarIsEqual 0x800F 0x0001
    then
      ssCmd08 #2 0x0003
    endif
    if
      cond ssVarIsEqual 0x800F 0x0002
    then
      ssCmd1E #2 0x0000
    endif
    end
  endevent
  event 40 0x0033
    if
      cond ssVarIsEqual 0x800F 0x0000
    then
      ssCmd08 #2 0x0002
    endif
    if
      cond ssVarIsEqual 0x800F 0x0001
    then
      ssCmd08 #2 0x0003
    endif
    if
      cond ssVarIsEqual 0x800F 0x0002
    then
      ssCmd1E #2 0x0000
    endif
    end
  endevent
  leftover 0x00000000
endscript

script FINALLOBBYWAR
  flags 0x01030701
  data 0x00A3 0x00A4 0x00A5 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start events +112
  event 1 0x0000
    ssBoxEnable #51
    if
      cond ssNpcIsActive 0x000B /not
    then
      ssNpcEnable #11
    endif
    ssNpcSurrender #11 0x0001
    end
  endevent
  event 3 0x0008
    ssBoxDisable #8
    ssNpcEnable 0x8300
    ssNpcStop 0x00A3
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetTarget 0x8300 0x00C7
    end
  endevent
  event 3 0x0056
    ssBoxDisable #86
    ssNpcForcePath 0x00A3 #2
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssBoxIsInUse 0x0032 /and
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0063
      ssTimerSet #0 0x000A
    endif
    if
      cond ssNpcTargetIsLOS 0x00A3
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssNpcSetFireMode 0x00A3 #3
      ssVarSet #3 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x00A3 /not
      cond ssVarIsEqual 0x0003 0x0001 /and
    then
      ssNpcSetFireMode 0x00A3 #0
      ssVarSet #3 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x00A4
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcSetFireMode 0x00A4 #3
      ssVarSet #4 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x00A4 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssNpcSetFireMode 0x00A4 #0
      ssVarSet #4 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x00A5
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssNpcSetFireMode 0x00A5 #3
      ssVarSet #5 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x00A5 /not
      cond ssVarIsEqual 0x0005 0x0001 /and
    then
      ssNpcSetFireMode 0x00A5 #0
      ssVarSet #5 0x0000
    endif
    end
  endevent
  event 8 0x0000
    ssGobjEnable #86
    end
  endevent
  leftover 0x00000000
endscript

script STASHDAUGHTER
  flags 0x03000101
  data 0x0000 0x0000
  timers 0 0 0
  timerpad 0x5552
  start events +16
  event 1 0x0000
    ssTimerSet #0 0x0028
    ssBoxDisable #23
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsDown 0x0032 /not
    then
      ssGobjEnable 0x0085
    endif
    end
  endevent
  event 33 0x0085
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssTimerSet #2 0x0014
    ssGabeTeleport 0x0086 #2
    ssNpcDisable #50
    ssNpcEnable #51
    ssNpcForcePath #51 0x0001
    ssNpcStop #51
    end
  endevent
  event 8 0x0002
    ssXAPlay 0x00DA
    end
  endevent
  event 5 0x00DA
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssXARadio #118 0x0001
      ssNpcSetTargetNormal #51
      ssNpcRun #51 0x0001
      ssNpcForcePath #51 0x0003
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 9 0x0033
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop #51
      ssNpcSetHeadAimingTarget #51 0x00C7
      ssGobjLookAt #51 0x00C7
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcCrouch #51 0x0001
    endif
    end
  endevent
  event 34 0x0085
    ssVarSet 0x800F #2
    ssVarSet #0 0x0001
    ssXAStop #0
    ssNpcTeleportToPoint #51 0x0003
    ssNpcCrouch #51 0x0001
    ssVarSet 0x8006 #1
    ssNpcCrouch #11 0x0001
    ssNpcSurrender #11 0x0001
    ssCmd08 #4 0x0003
    ssCmd08 #0 0x0004
    ssBoxEnable #23
    ssScriptEnable #3
    ssBoxDisable #25
    ssBoxDisable #24
    ssBoxEnable #58
    ssBoxEnable #57
    end
  endevent
  event 3 0x0017
    ssNpcEnable #51
    ssNpcCrouch #51 0x0001
    end
  endevent
  event 4 0x0017
    ssNpcDisable #51
    end
  endevent
  leftover 0x000144B3
endscript

script OVERKILLGUYS
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 0 +110
  event 0 0x0000
    if
      cond ssNpcTargetIsLOS 0x00FD
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssNpcSetFireMode 0x00FD #3
      ssVarSet #0 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x00FD /not
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssNpcSetFireMode 0x00FD #0
      ssVarSet #0 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x00FE
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcSetFireMode 0x00FE #3
      ssVarSet #1 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x00FE /not
      cond ssVarIsEqual 0x0001 0x0001 /and
    then
      ssNpcSetFireMode 0x00FE #0
      ssVarSet #1 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x00FF
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssNpcSetFireMode 0x00FF #3
      ssVarSet #2 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x00FF /not
      cond ssVarIsEqual 0x0002 0x0001 /and
    then
      ssNpcSetFireMode 0x00FF #0
      ssVarSet #2 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x0100
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssNpcSetFireMode 0x0100 #3
      ssVarSet #3 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x0100 /not
      cond ssVarIsEqual 0x0003 0x0001 /and
    then
      ssNpcSetFireMode 0x0100 #0
      ssVarSet #3 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x0101
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcSetFireMode 0x0101 #3
      ssVarSet #4 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x0101 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssNpcSetFireMode 0x0101 #0
      ssVarSet #4 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x0102
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssNpcSetFireMode 0x0102 #3
      ssVarSet #5 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x0102 /not
      cond ssVarIsEqual 0x0005 0x0001 /and
    then
      ssNpcSetFireMode 0x0102 #0
      ssVarSet #5 0x0000
    endif
    if
      cond ssNpcTargetIsLOS 0x009B
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssNpcSetFireMode 0x009B #3
      ssVarSet #6 0x0001
    endif
    if
      cond ssNpcTargetIsLOS 0x009B /not
      cond ssVarIsEqual 0x0006 0x0001 /and
    then
      ssNpcSetFireMode 0x009B #0
      ssVarSet #6 0x0000
    endif
    end
  endevent
  leftover 0x0007FE0B
endscript

script DAUGHTERGENS
  flags 0x00000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 2 +109
  event 1 0x0000
    ssScriptEnable #5
    ssNpcEnable 0x00FC
    ssNpcForcePath 0x00FC #3
    ssNpcCrouch 0x00FD #0
    end
  endevent
  event 9 0x00FC
    ssNpcCrouch 0x00FC #1
    ssNpcSetTarget 0x00FC #50
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00FC /not
      cond ssNpcIsActive 0x00FC /and
      cond ssNpcTargetIsLOS 0x00FC /not,and
    then
      ssNpcSetTarget 0x00FC 0x00C7
    endif
    if
      cond ssNpcIsDown 0x00FC
      cond ssNpcIsActive 0x00FC /and
      cond ssNpcIsInViewCone 0x00FC /not,and
    then
      ssVarInc #1
      if
        cond ssVarIsEqual 0x0001 0x0028
      then
        ssNpcDisable 0x00FC
      endif
    endif
    if
      cond ssNpcIsDown 0x00FD
      cond ssNpcIsActive 0x00FD /and
      cond ssNpcIsInViewCone 0x00FD /not,and
    then
      ssVarInc #2
      if
        cond ssVarIsEqual 0x0002 0x0028
      then
        ssNpcDisable 0x00FD
      endif
    endif
    if
      cond ssNpcIsDown 0x00FE
      cond ssNpcIsActive 0x00FE /and
      cond ssNpcIsInViewCone 0x00FE /not,and
    then
      ssVarInc #3
      if
        cond ssVarIsEqual 0x0003 0x0028
      then
        ssNpcDisable 0x00FE
      endif
    endif
    if
      cond ssNpcIsDown 0x00FF
      cond ssNpcIsActive 0x00FF /and
      cond ssNpcIsInViewCone 0x00FF /not,and
    then
      ssVarInc #4
      if
        cond ssVarIsEqual 0x0004 0x0028
      then
        ssNpcDisable 0x00FF
      endif
    endif
    if
      cond ssNpcIsDown 0x0100
      cond ssNpcIsActive 0x0100 /and
      cond ssNpcIsInViewCone 0x0100 /not,and
    then
      ssVarInc #5
      if
        cond ssVarIsEqual 0x0005 0x0028
      then
        ssNpcDisable 0x0100
      endif
    endif
    if
      cond ssNpcIsDown 0x0101
      cond ssNpcIsActive 0x0101 /and
      cond ssNpcIsInViewCone 0x0101 /not,and
    then
      ssVarInc #6
      if
        cond ssVarIsEqual 0x0006 0x0028
      then
        ssNpcDisable 0x0101
      endif
    endif
    if
      cond ssNpcIsDown 0x0102
      cond ssNpcIsActive 0x0102 /and
      cond ssNpcIsInViewCone 0x0102 /not,and
    then
      ssVarInc #7
      if
        cond ssVarIsEqual 0x0007 0x0028
      then
        ssNpcDisable 0x0102
      endif
    endif
    end
  endevent
  event 3 0x007E
    if
      cond ssNpcIsActive 0x00FD /not
      cond ssNpcIsDown 0x00FD /not,and
    then
      ssNpcEnable 0x00FD
      ssNpcSetTarget 0x00FD 0x00C7
    endif
    end
  endevent
  event 3 0x007D
    ssNpcDisable 0x00FD
    end
  endevent
  event 3 0x0080
    if
      cond ssNpcIsActive 0x00FE /not
      cond ssNpcIsDown 0x00FE /not,and
    then
      ssNpcEnable 0x00FE
      ssNpcSetTarget 0x00FE 0x00C7
    endif
    end
  endevent
  event 3 0x007F
    ssNpcDisable 0x00FE
    end
  endevent
  event 3 0x0082
    if
      cond ssNpcIsActive 0x00FF /not
      cond ssNpcIsDown 0x00FF /not,and
    then
      ssNpcEnable 0x00FF
      ssNpcSetTarget 0x00FF 0x00C7
    endif
    end
  endevent
  event 3 0x0081
    ssNpcDisable 0x00FF
    end
  endevent
  event 3 0x0084
    if
      cond ssNpcIsActive 0x0100 /not
      cond ssNpcIsDown 0x0100 /not,and
    then
      ssNpcEnable 0x0100
      ssNpcSetTarget 0x0100 0x00C7
    endif
    end
  endevent
  event 3 0x0083
    ssNpcDisable 0x0100
    end
  endevent
  event 3 0x0085
    if
      cond ssNpcIsActive 0x0101 /not
      cond ssNpcIsDown 0x0101 /not,and
    then
      ssNpcEnable 0x0101
      ssNpcSetTarget 0x0101 0x00C7
    endif
    end
  endevent
  event 3 0x0087
    if
      cond ssNpcIsActive 0x0102 /not
      cond ssNpcIsDown 0x0102 /not,and
    then
      ssNpcEnable 0x0102
      ssNpcSetTarget 0x0102 0x00C7
    endif
    end
  endevent
  event 3 0x0086
    ssNpcDisable 0x0102
    end
  endevent
  event 3 0x0040
    ssNpcEnable 0x009B
    ssBoxDisable #64
    ssNpcSetTarget 0x009B 0x00C7
    ssNpcCrouch #50 0x0001
    end
  endevent
  leftover 0x84000005
endscript

script HERRUNCYCLE
  flags 0x00000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start events +80
  event 0 0x0000
    if
      cond ssNpcIsDown 0x009B
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #2 0x0063
      ssNpcCrouch #50 0x0000
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssBoxIsInUse 0x003C /and
      cond ssNpcIsDown 0x009B /and
    then
      ssBoxDisable #60
      ssVarSet #3 0x0063
      ssNpcCrouch #50 0x0000
      ssNpcForcePath #50 0x0035
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssBoxIsInUse 0x003B /and
    then
      ssBoxDisable #59
      ssVarSet #4 0x0063
    endif
    end
  endevent
  event 13 0x009B
    if
      cond ssNpcIsDown 0x0032 /not
    then
      ssBoxDisable #59
      ssScriptEnable #4
    endif
    end
  endevent
  event 3 0x001A
    ssBoxDisable #26
    ssNpcCrouch #50 0x0000
    ssNpcForcePath #50 0x0025
    ssNpcRun #50 0x0001
    end
  endevent
  event 3 0x001B
    ssBoxDisable #27
    ssNpcCrouch #50 0x0000
    ssNpcForcePath #50 0x000E
    ssNpcRun #50 0x0001
    end
  endevent
  event 3 0x001C
    ssBoxDisable #28
    ssNpcCrouch #50 0x0000
    ssNpcForcePath #50 0x0010
    ssNpcRun #50 0x0001
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssNpcCrouch #50 0x0000
    ssNpcForcePath #50 0x0016
    ssNpcRun #50 0x0001
    end
  endevent
  event 9 0x0032
    if
      cond ssDATAIsEqual 0x0025
    then
      ssNpcCrouch #50 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000E
    then
      ssNpcCrouch #50 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcCrouch #50 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssNpcCrouch #50 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0017
    then
      ssVarSet #3 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0035
    then
      ssVarSet #1 0x0063
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 3 0x006C
    ssBoxDisable #108
    ssVarSet #0 0x0063
    ssNpcRun #50 0x0001
    ssNpcCrouch #50 0x0000
    ssNpcForcePath #50 0x0017
    end
  endevent
  leftover 0x000E19B2
endscript

script GABESAVESDAUGHTER
  flags 0x00040701
  data 0x0034 0x0035 0x0036 0x0037 0x0000 0x0000 0x0000 0x0000
  start event 4 +13
  event 1 0x0000
    ssNpcSetTarget #50 0x00C7
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x006B
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsDown 0x0032 /not,and
    then
      ssBoxDisable #107
      ssVarSet #4 0x0063
      ssGobjEnable 0x00C8
    endif
    if
      cond ssGabeIsNear 0x0032 0x0082 /not
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      if
        cond ssNpcTargetIsLOS 0x0032 /not
      then
        ssVarSet #5 0x0063
        ssCmd08 #2 0x0002
      endif
    endif
    end
  endevent
  event 33 0x00C8
    ssGobjSetDisableNever 0x8400 #0
    ssNpcDisable 0x8400
    ssGabeTeleport 0x00CA #29
    ssXAPlay 0x010E
    subtitle_wait .words 0x6147 0x6562 0x223A 0x6F43 0x656D 0x7720 0x7469 0x2068 0x656D 0x6920 0x2066 0x6F79 0x2075 0x6177 0x746E 0x7420 0x206F 0x696C 0x6576 0x222E 0x332F 0x2F30 0x6144 0x6775 0x7468 0x7265 0x223A 0x6857 0x206F 0x7261 0x2065 0x6F79 0x3F75 0x0022 0x4543
    end
  endevent
  event 5 0x010E
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssVarSet #6 0x0001
      ssXARadio #90 0x0001
    endif
    end
  endevent
  event 34 0x00C8
    ssVarSet 0x800F #1
    ssVarSet #6 0x0001
    ssXAStop #0
    ssCmd08 #4 0x0002
    ssCmd08 #0 0x0003
    ssNpcCrouch #50 0x0000
    ssNpcSurrender #50 0x0000
    ssBoxDisable #31
    ssBoxDisable #30
    ssBoxEnable #25
    ssBoxEnable #24
    ssScriptEnable #7
    ssScriptEnable #6
    ssScriptDisable #8
    end
  endevent
  tail 0x9300
  leftover 0x8440006B
endscript

script GETTHEGIRL
  flags 0x04020801
  data 0x0034 0x0035 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 3 +3
  event 1 0x0000
    ssNpcWalk 0x8200 #1
    ssNpcWalk #50 0x0001
    ssNpcTeleportToPoint #52 0x0003
    ssNpcTeleportToPoint #53 0x0002
    ssNpcTeleportToPoint #50 0x001C
    ssNpcForcePath #52 0x0008
    ssNpcForcePath #53 0x0009
    ssNpcForcePath #50 0x0022
    ssNpcSetVisibilityDistances #0 0x0000
    end
  endevent
  event 40 0x0034
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssXAPlayLow 0x01FB
      subtitle_wait "Guard:\"Go!  Run!\"" 10
      ssVarSet #2 0x0001
      ssNpcSetTarget 0x8200 0x00C7
      ssTimerSet #0 0x0190
      ssNpcRun 0x8200 #1
      ssNpcRun #50 0x0001
      ssNpcSetAwareness #50 0x0003
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssTimerSet #0 0x00C8
      ssVarSet #3 0x0001
      ssNpcSetAwareness #50 0x0003
    endif
    end
  endevent
  event 40 0x0035
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssXAPlayLow 0x01FB
      subtitle_wait .words 0x7547 0x7261 0x3A64 0x4722 0x216F 0x2020 0x7552 0x216E 0x0022 0x5245
      ssVarSet #2 0x0001
      ssNpcSetTarget 0x8200 0x00C7
      ssTimerSet #0 0x0190
      ssNpcRun 0x8200 #1
      ssNpcRun #50 0x0001
      ssNpcSetAwareness #50 0x0003
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssTimerSet #0 0x00C8
      ssVarSet #3 0x0001
      ssNpcSetAwareness #50 0x0003
    endif
    end
  endevent
  event 25 0x8200
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssXAPlayLow 0x01FB
      subtitle_wait .words 0x7547 0x7261 0x3A64 0x4722 0x216F 0x2020 0x7552 0x216E 0x0022 0x4C49
      ssVarSet #2 0x0001
      ssNpcSetTarget 0x8200 0x00C7
      ssTimerSet #0 0x0190
      ssNpcRun 0x8200 #1
      ssNpcRun #50 0x0001
      ssNpcSetAwareness #50 0x0003
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssTimerSet #0 0x00C8
      ssVarSet #3 0x0001
      ssNpcSetAwareness #50 0x0003
    endif
    end
  endevent
  event 9 0x0034
    if
      cond ssDATAIsEqual 0x0008
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #4 0x0001
      ssTimerSet #0 0x00C8
    endif
    if
      cond ssDATAIsEqual 0x0008
      cond ssVarIsEqual 0x0002 0x0001 /and
    then
      ssTimerSet #0 0x00FA
      ssVarSet #4 0x0001
      ssNpcSetFireMode #52 0x0003
    endif
    end
  endevent
  event 9 0x0035
    if
      cond ssDATAIsEqual 0x0009
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #4 0x0001
      ssTimerSet #0 0x00C8
    endif
    if
      cond ssDATAIsEqual 0x0009
      cond ssVarIsEqual 0x0002 0x0001 /and
    then
      ssTimerSet #0 0x00FA
      ssVarSet #4 0x0001
      ssNpcCrouch #53 0x0001
      ssNpcSetFireMode #53 0x0003
    endif
    end
  endevent
  event 9 0x0032
    if
      cond ssDATAIsEqual 0x0022
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
    endif
    if
      cond ssDATAIsEqual 0x0022
      cond ssVarIsEqual 0x0002 0x0001 /and
    then
      ssNpcCrouch #52 0x0001
      ssNpcSurrender #50 0x0001
      ssNpcCrouch #50 0x0001
    endif
    end
  endevent
  event 3 0x0034
    ssBoxDisable #52
    ssTimerSet #0 0x0028
    end
  endevent
  event 8 0x0000
    ssVarSet #7 0x0001
    ssBoxDisable #52
    ssNpcEnable #54
    ssNpcEnable #55
    ssNpcForcePath #54 0x0001
    ssNpcForcePath #55 0x0001
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssNpcWalk #54 0x0001
      ssNpcWalk #55 0x0001
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssNpcRun #54 0x0001
      ssNpcRun #55 0x0001
      ssNpcSetAwareness #54 0x0002
      ssNpcSetAwareness #55 0x0002
      ssNpcSetTarget #54 0x00C7
      ssNpcSetTarget #55 0x00C7
    endif
    end
  endevent
  event 9 0x0036
    ssTimerSet #3 0x00BC
    end
  endevent
  event 9 0x0037
    ssTimerSet #3 0x00BC
    end
  endevent
  event 8 0x0003
    if
      cond ssNpcIsDown 0x0034
      cond ssNpcIsDown 0x0035 /and
    then
      ssNpcSetTarget #54 0x0032
      ssNpcSetTarget #55 0x0032
    else
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssNpcForcePath #52 0x000D
      ssNpcForcePath #53 0x000D
      ssNpcForcePath #50 0x0017
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssXAPlayLow 0x00F0
      subtitle_wait .words 0x4722 0x7465 0x7420 0x6568 0x6720 0x7269 0x206C 0x756F 0x2074 0x666F 0x6820 0x7265 0x2165 0x2020 0x2749 0x6C6C 0x6820 0x6C6F 0x2064 0x6968 0x206D 0x666F 0x2166 0x0022 0x0034
      ssNpcSetFireMode #54 0x0003
      ssNpcSetFireMode #55 0x0003
      ssNpcSetTarget #54 0x00C7
      ssNpcSetTarget #55 0x00C7
      ssNpcSetFireMode #52 0x0000
      ssNpcSetFireMode #53 0x0000
      ssNpcCrouch #52 0x0000
      ssNpcForcePath #52 0x000D
      ssNpcRun #52 0x0001
      ssNpcCrouch #53 0x0000
      ssNpcForcePath #53 0x000D
      ssNpcRun #53 0x0001
      ssNpcSurrender #50 0x0000
      ssNpcCrouch #50 0x0000
      ssNpcRun #50 0x0001
      ssNpcForcePath #50 0x0017
    endif
    ssTimerSet #2 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #7 0x0063
      ssTimerSet #0 0x0001
    endif
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #7 0x0063
      ssTimerSet #0 0x0001
      ssTimerSet #1 0x0096
    endif
    if
      cond ssNpcIsDown 0x0034
      cond ssNpcIsDown 0x0035 /and
      cond ssNpcIsDown 0x0036 /and
      cond ssNpcIsDown 0x0037 /and
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0063
      ssTimerSet #2 0x0000
      ssScriptEnable #8
      ssScriptDisable #9
    endif
    end
  endevent
  event 8 0x0002
    ssCmd08 #2 0x0002
    end
  endevent
  event 8 0x0001
    ssNpcSetTarget #54 0x0032
    ssNpcSetTarget #55 0x0032
    end
  endevent
  leftover 0x0005FE09
endscript

script DAUGHTERINTRO
  flags 0x01FF0201
  data 0x0034 0x0035
  timers 0
  timerpad 0x424F
  start event 1 +22
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssNpcSetVisibilityDistances #1 0x0001
    ssGobjEnable #22
    end
  endevent
  event 33 0x0016
    ssNpcEnable #50
    ssNpcEnable #52
    ssNpcEnable #53
    ssNpcStop #50
    ssNpcStop 0x8200
    ssNpcSetAwareness #50 0x0000
    ssXAPlay 0x00A2
    subtitle_wait .words 0x694B 0x6E64 0x7061 0x6570 0x3A72 0x4722 0x7465 0x4D20 0x766F 0x6E69 0x2E67 0x2F22 0x3132 0x442F 0x7561 0x6867 0x6574 0x3A72 0x4D22 0x2079 0x6166 0x6874 0x7265 0x7720 0x6C69 0x206C 0x6168 0x6576 0x7920 0x756F 0x6220 0x746F 0x2068 0x696B 0x6C6C 0x6465 0x222E 0x352F 0x2F30 0x694B 0x6E64 0x7061 0x6570 0x3A72 0x5322 0x7568 0x2074 0x7075 0x6120 0x646E 0x6D20 0x766F 0x2E65 0x0022 0x7465
    end
  endevent
  event 34 0x0016
    ssXAStop #0
    ssTimerSet #0 0x0005
    ssCheckpoint #0
    ssScriptEnable #9
    ssScriptEnable #2
    end
  endevent
  event 8 0x0000
    ssXAPlayLow 0x020B
    ssScriptDisable #10
    end
  endevent
  tail 0x6C69
  leftover 0x6168206C
endscript

script BOTTOM_FLOOR_FIGHT
  flags 0x00000A01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 13 +10
  event 3 0x003D
    ssGeneratorEnable #0
    end
  endevent
  event 4 0x003D
    ssGeneratorDisable #0
    end
  endevent
  event 3 0x003E
    ssGeneratorEnable #1
    end
  endevent
  event 4 0x003E
    ssGeneratorDisable #1
    end
  endevent
  event 3 0x003F
    ssGeneratorEnable #2
    end
  endevent
  event 4 0x003F
    ssGeneratorDisable #2
    end
  endevent
  event 6 0x0000
    ssVarInc #0
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssGobjLookAt THIS 0x00C7
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0001
    ssVarInc #0
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssGobjLookAt THIS 0x00C7
    ssNpcRun THIS #1
    end
  endevent
  event 6 0x0002
    ssVarInc #0
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssGobjLookAt THIS 0x00C7
    ssNpcRun THIS #1
    end
  endevent
  event 3 0x000A
    if
      cond ssNpcIsDown 0x00A8 /not
    then
      ssNpcEnable 0x00A8
      ssNpcSetAwareness 0x00A8 #2
      ssNpcSetTarget 0x00A8 0x00C7
      ssGobjLookAt 0x00A8 0x00C7
    endif
    end
  endevent
  event 3 0x000B
    if
      cond ssNpcIsDown 0x00A9 /not
    then
      ssNpcEnable 0x00A9
      ssNpcSetAwareness 0x00A9 #2
      ssNpcSetTarget 0x00A9 0x00C7
      ssGobjLookAt 0x00A9 0x00C7
    endif
    end
  endevent
  event 3 0x000C
    if
      cond ssNpcIsDown 0x00AA /not
    then
      ssNpcEnable 0x00AA
      ssNpcSetAwareness 0x00AA #2
      ssNpcSetTarget 0x00AA 0x00C7
      ssGobjLookAt 0x00AA 0x00C7
    endif
    end
  endevent
  event 3 0x000D
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      if
        cond ssNpcIsDown 0x00AB /not
      then
        ssNpcEnable 0x00AB
        ssNpcSetAwareness 0x00AB #2
        ssNpcSetTarget 0x00AB 0x00C7
        ssGobjLookAt 0x00AB 0x00C7
      endif
    endif
    end
  endevent
  event 3 0x000E
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      if
        cond ssNpcIsDown 0x00AC /not
      then
        ssNpcEnable 0x00AC
        ssNpcSetAwareness 0x00AC #2
        ssNpcSetTarget 0x00AC 0x00C7
        ssGobjLookAt 0x00AC 0x00C7
      endif
    endif
    end
  endevent
  event 3 0x000F
    if
      cond ssNpcIsDown 0x00AD /not
    then
      ssNpcEnable 0x00AD
      ssNpcSetAwareness 0x00AD #2
      ssNpcSetTarget 0x00AD 0x00C7
      ssGobjLookAt 0x00AD 0x00C7
    endif
    end
  endevent
  event 3 0x0010
    if
      cond ssNpcIsDown 0x00AE /not
    then
      ssNpcEnable 0x00AE
      ssNpcSetAwareness 0x00AE #2
      ssNpcSetTarget 0x00AE 0x00C7
      ssGobjLookAt 0x00AE 0x00C7
    endif
    end
  endevent
  event 3 0x0011
    if
      cond ssNpcIsDown 0x00AF /not
    then
      ssNpcEnable 0x00AF
      ssNpcSetAwareness 0x00AF #2
      ssNpcSetTarget 0x00AF 0x00C7
      ssGobjLookAt 0x00AF 0x00C7
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00A8
      cond ssNpcIsInViewCone 0x00A8 /not,and
      cond ssNpcIsActive 0x00A8 /and
    then
      ssVarInc #2
      if
        cond ssVarIsEqual 0x0002 0x0028
      then
        ssNpcDisable 0x00A8
      endif
    endif
    if
      cond ssNpcIsDown 0x00A9
      cond ssNpcIsInViewCone 0x00A9 /not,and
      cond ssNpcIsActive 0x00A9 /and
    then
      ssVarInc #3
      if
        cond ssVarIsEqual 0x0003 0x0028
      then
        ssNpcDisable 0x00A9
      endif
    endif
    if
      cond ssNpcIsDown 0x00AA
      cond ssNpcIsInViewCone 0x00AA /not,and
      cond ssNpcIsActive 0x00AA /and
    then
      ssVarInc #4
      if
        cond ssVarIsEqual 0x0004 0x0028
      then
        ssNpcDisable 0x00AA
      endif
    endif
    if
      cond ssNpcIsDown 0x00AB
      cond ssNpcIsInViewCone 0x00AB /not,and
      cond ssNpcIsActive 0x00AB /and
    then
      ssVarInc #5
      if
        cond ssVarIsEqual 0x0005 0x0028
      then
        ssNpcDisable 0x00AB
      endif
    endif
    if
      cond ssNpcIsDown 0x00AC
      cond ssNpcIsInViewCone 0x00AC /not,and
      cond ssNpcIsActive 0x00AC /and
    then
      ssVarInc #6
      if
        cond ssVarIsEqual 0x0006 0x0028
      then
        ssNpcDisable 0x00AC
      endif
    endif
    if
      cond ssNpcIsDown 0x00AD
      cond ssNpcIsInViewCone 0x00AD /not,and
      cond ssNpcIsActive 0x00AD /and
    then
      ssVarInc #7
      if
        cond ssVarIsEqual 0x0007 0x0028
      then
        ssNpcDisable 0x00AD
      endif
    endif
    if
      cond ssNpcIsDown 0x00AE
      cond ssNpcIsInViewCone 0x00AE /not,and
      cond ssNpcIsActive 0x00AE /and
    then
      ssVarInc #8
      if
        cond ssVarIsEqual 0x0008 0x0028
      then
        ssNpcDisable 0x00AE
      endif
    endif
    if
      cond ssNpcIsDown 0x00AF
      cond ssNpcIsInViewCone 0x00AF /not,and
      cond ssNpcIsActive 0x00AF /and
    then
      ssVarInc #9
      if
        cond ssVarIsEqual 0x0009 0x0028
      then
        ssNpcDisable 0x00AF
      endif
    endif
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssVarSet #1 0x0001
    end
  endevent
  tail 0x00C7
  leftover 0x00AE6900
endscript

script SAVETHEPUNK
  flags 0x00000201
  data 0x0000 0x0000
  start event 2 +4
  event 1 0x0000
    ssBoxEnable #120
    ssGeneratorSetMaxActive #0 0x0004
    ssGeneratorSetMaxActive #1 0x0004
    ssGeneratorSetMaxActive #2 0x0004
    ssBoxEnable #2
    ssGobjHide #8
    ssGobjShow #7
    end
  endevent
  event 10 0x0007
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssCmd4C #4 0x0007
      ssVarSet #1 0x0063
    endif
    ssGobjEnable #0
    end
  endevent
  event 33 0x0000
    ssVarSet 0x8003 #5
    ssNpcEnable 0x00BD
    ssNpcCrouch 0x00BD #1
    ssNpcSetAwareness 0x00BD #0
    ssGabeTeleport #3 0x0016
    ssXAPlay 0x01C7
    subtitle_wait .words 0x6147 0x676E 0x7473 0x7265 0x223A 0x6157 0x7469 0x2021 0x4420 0x6E6F 0x7427 0x7320 0x6F68 0x746F 0x2221 0x2400
    ssNpcMakeCop 0x00BD
    ssNpcCrouch 0x00BD #0
    ssNpcDestinationPoint 0x00BD #3
    end
  endevent
  event 18 0x0000
    ssVarSet #0 0x0063
    end
  endevent
  event 5 0x01C7
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssXAPlay #121
      subtitle_wait .words 0x6147 0x676E 0x7473 0x7265 0x223A 0x2049 0x776F 0x2065 0x6F79 0x2075 0x796D 0x6C20 0x6669 0x2E65 0x2F22 0x3432 0x472F 0x6261 0x3A65 0x5922 0x756F 0x7227 0x2065 0x2061 0x6574 0x7272 0x726F 0x7369 0x2E74 0x2020 0x2049 0x6873 0x756F 0x646C 0x6B20 0x6C69 0x206C 0x6F79 0x2075 0x6972 0x6867 0x2074 0x6568 0x6572 0x222E 0x342F 0x2F38 0x6147 0x676E 0x7473 0x7265 0x223A 0x6F4E 0x202C 0x6174 0x656B 0x7420 0x6968 0x2E73 0x2F22 0x3432 0x472F 0x6261 0x3A65 0x4722 0x7465 0x6120 0x6177 0x2079 0x7266 0x6D6F 0x6D20 0x2E65 0x0022 0x6568
    endif
    end
  endevent
  event 5 0x0079
    ssNpcSetTargetNormal 0x00BD
    ssNpcForcePath 0x00BD #6
    ssNpcRun 0x00BD #1
    ssNpcSetAwareness 0x00BD #2
    end
  endevent
  event 9 0x00BD
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop 0x00BD
      ssNpcSetHeadAimingTarget 0x00BD 0x00C7
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcDisable 0x00BD
    endif
    end
  endevent
  event 34 0x0000
    ssVarSet #0 0x0063
    ssXAStop #0
    ssCheckpoint #0
    ssNpcDisable 0x00BD
    ssVarSet 0x8003 #4
    ssGabeAddAmmo #18 0x0003
    ssGeneratorSetMaxActive #0 0x0005
    ssGeneratorSetMaxActive #1 0x0005
    ssGeneratorSetMaxActive #2 0x0005
    ssScriptDisable #12
    end
  endevent
  leftover 0x530000BD
endscript

script FIGHT_OUT
  flags 0x00000401
  data 0x0000 0x0000 0x0000 0x0000
  start event 1 +31
  event 1 0x0000
    ssVarSet 0x8003 #3
    ssScriptEnable #11
    ssNpcCrouch #10 0x0001
    ssNpcCrouch #11 0x0001
    ssNpcCrouch #12 0x0001
    ssNpcSurrender #10 0x0001
    ssNpcSurrender #11 0x0001
    ssNpcSurrender #12 0x0001
    ssBoxDisable #122
    ssBoxDisable #123
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssGobjMessage #59 0x0012
    if
      cond ssVarIsEqual 0x8009 0x0001
    then
      ssScriptEnable #12
    endif
    ssGeneratorEnable #6
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x000A 0x0008
      cond ssNpcIsAlive 0x000A /and
      cond ssNpcIsActive 0x000A /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #1 0x0063
      ssXAPlayGobjLow 0x0191 #10
      subtitle_wait "\"please don't kill me!\"" 13
    endif
    if
      cond ssGabeIsNear 0x000C 0x0008
      cond ssNpcIsAlive 0x000C /and
      cond ssNpcIsActive 0x000C /and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #3 0x0063
      ssXAPlayGobjLow 0x01B6 #12
      subtitle_wait .words 0x4E22 0x746F 0x6D20 0x2165 0x2020 0x6C50 0x6165 0x6573 0x2221 0x8400
    endif
    if
      cond ssGabeIsNear 0x000B 0x0008
      cond ssNpcIsAlive 0x000B /and
      cond ssNpcIsActive 0x000B /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x8008 0x0000 /and
    then
      ssVarSet #2 0x0063
      ssXAPlayGobjLow 0x01B7 #11
      subtitle_wait .words 0x4C22 0x7465 0x6D20 0x2065 0x696C 0x6576 0x2221 0x2000
    endif
    if
      cond ssGabeIsNear 0x000B 0x0008
      cond ssNpcIsAlive 0x000B /and
      cond ssNpcIsActive 0x000B /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x8008 0x0001 /and
    then
      ssVarSet #2 0x0063
      ssXAPlayGobjLow 0x012C #11
      subtitle_wait .words 0x5922 0x756F 0x6320 0x6E61 0x6320 0x6D6F 0x2065 0x6562 0x6968 0x646E 0x7420 0x6568 0x6320 0x756F 0x746E 0x7265 0x6120 0x6C6C 0x7920 0x756F 0x7720 0x6E61 0x2174 0x0022 0x000B
    endif
    end
  endevent
  event 3 0x008C
    ssBoxDisable 0x008C
    ssXARadio 0x009B #0
    end
  endevent
  event 3 0x008D
    ssGobjEnable #27
    ssBoxDisable 0x008D
    end
  endevent
  event 33 0x001B
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssGabeTeleport #47 0x0013
    ssXARadio #28 0x0000
    end
  endevent
  event 34 0x001B
    ssCmd08 #0 0x0002
    ssVarSet 0x800F #0
    ssCheckpoint #0
    end
  endevent
  event 3 0x0044
    ssGeneratorEnable #6
    end
  endevent
  event 4 0x0044
    ssGeneratorDisable #6
    end
  endevent
  event 3 0x0045
    ssGeneratorEnable #7
    end
  endevent
  event 4 0x0045
    ssGeneratorDisable #7
    end
  endevent
  event 3 0x0046
    ssGeneratorEnable #8
    end
  endevent
  event 4 0x0046
    ssGeneratorDisable #8
    end
  endevent
  event 3 0x0047
    ssGeneratorEnable #9
    end
  endevent
  event 4 0x0047
    ssGeneratorDisable #9
    end
  endevent
  event 3 0x0048
    ssGeneratorEnable #10
    end
  endevent
  event 4 0x0048
    ssGeneratorDisable #10
    end
  endevent
  event 3 0x0049
    ssGeneratorEnable #11
    end
  endevent
  event 4 0x0049
    ssGeneratorDisable #11
    end
  endevent
  event 3 0x004A
    ssGeneratorEnable #12
    end
  endevent
  event 4 0x004A
    ssGeneratorDisable #12
    end
  endevent
  event 3 0x004B
    ssGeneratorEnable #13
    end
  endevent
  event 4 0x004B
    ssGeneratorDisable #13
    end
  endevent
  event 3 0x004C
    ssGeneratorEnable #14
    end
  endevent
  event 4 0x004C
    ssGeneratorDisable #14
    end
  endevent
  event 3 0x004D
    ssGeneratorEnable #15
    end
  endevent
  event 4 0x004D
    ssGeneratorDisable #15
    end
  endevent
  event 3 0x004E
    ssGeneratorEnable #16
    end
  endevent
  event 4 0x004E
    ssGeneratorDisable #16
    end
  endevent
  event 3 0x004F
    ssGeneratorEnable #17
    end
  endevent
  event 4 0x004F
    ssGeneratorDisable #17
    end
  endevent
  event 3 0x0050
    ssGeneratorEnable #18
    end
  endevent
  event 4 0x0050
    ssGeneratorDisable #18
    end
  endevent
  event 3 0x0051
    ssGeneratorEnable #19
    end
  endevent
  event 4 0x0051
    ssGeneratorDisable #19
    end
  endevent
  event 3 0x0052
    ssGeneratorEnable #20
    end
  endevent
  event 4 0x0052
    ssGeneratorDisable #20
    end
  endevent
  event 3 0x0053
    ssGeneratorEnable #21
    end
  endevent
  event 4 0x0053
    ssGeneratorDisable #21
    end
  endevent
  event 3 0x0054
    ssGeneratorEnable #22
    end
  endevent
  event 4 0x0054
    ssGeneratorDisable #22
    end
  endevent
  event 3 0x0055
    ssGeneratorEnable #23
    end
  endevent
  event 4 0x0055
    ssGeneratorDisable #23
    end
  endevent
  event 6 0x0006
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0007
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0008
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0009
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x000A
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x000B
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x000C
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x000D
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x000E
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x000F
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0010
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0011
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0012
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0013
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0014
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0015
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0016
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 6 0x0017
    ssNpcSetTargetModifier THIS #2
    ssNpcSetAwareness THIS #2
    ssNpcSetAggression THIS 0x0063
    ssNpcSetTarget THIS 0x00C7
    ssNpcRun THIS #1
    ssVarInc #0
    end
  endevent
  event 3 0x0005
    if
      cond ssNpcIsActive 0x000A /not
    then
      ssNpcEnable #10
    endif
    end
  endevent
  event 4 0x0005
    ssNpcDisable #10
    end
  endevent
  event 3 0x0006
    if
      cond ssNpcIsActive 0x000B /not
    then
      ssNpcEnable #11
    endif
    end
  endevent
  event 4 0x0006
    ssNpcDisable #11
    end
  endevent
  event 3 0x0007
    if
      cond ssNpcIsActive 0x000C /not
    then
      ssNpcEnable #12
    endif
    end
  endevent
  event 4 0x0007
    ssNpcDisable #12
    end
  endevent
  event 3 0x0041
    ssBoxDisable #65
    ssScriptEnable #10
    end
  endevent
  leftover 0x00C71FFF
endscript

script SNIPER
  flags 0x130B1A01
  data 0x00B0 0x00BE 0x00BB 0x00C0 0x00C1 0x00C2 0x00C3 0x00B0 0x00BB 0x00BC 0x00BE 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start event 17 +8
  event 1 0x0000
    ssVarSet #14 0x029A
    ssVarSet #15 0x029A
    ssVarSet #16 0x029A
    ssVarSet #17 0x029A
    ssVarSet #18 0x029A
    ssVarSet #20 0x0001
    ssGobjSetDisableNever 0x00BF #1
    ssGobjSetActivationDist 0x00BF
    ssGobjSetDisableNever 0x00BC #1
    ssGobjSetActivationDist 0x00BC
    ssGobjSetDisableNever 0x00B0 #1
    ssGobjSetActivationDist 0x00B0
    ssGobjSetDisableNever 0x00BE #1
    ssGobjSetActivationDist 0x00BE
    ssGobjSetDisableNever 0x00BB #1
    ssGobjSetActivationDist 0x00BB
    ssNpcEnable 0x00BF
    ssNpcEnable 0x8300
    ssNpcEnable 0x00BC
    ssNpcMakeCop 0x00BC
    ssNpcCrouch 0x8300 #0
    ssNpcSurrender 0x00BC #1
    ssNpcSetTarget 0x00BB 0x00BC
    ssGobjLookAt 0x8300 0x00BC
    ssNpcSetFireMode 0x8300 #1
    ssNpcStop 0x00BE
    ssGobjForceSorting 0x00BF #4
    ssBoxDisable #54
    ssBoxDisable #53
    ssBoxDisable #55
    ssBoxDisable #9
    end
  endevent
  event 16 0x0000
    ssNpcSetTarget 0x00BB 0x00BC
    ssGobjLookAt 0x8300 0x00BC
    end
  endevent
  event 3 0x008E
    ssBoxDisable 0x008E
    ssXARadio 0x00B8 #1
    end
  endevent
  event 10 0x00C6
    ssCmd4B #0
    ssGabeAddAmmo #21 0x0003
    ssGabeAddAmmo #2 0x0002
    ssGabeAddAmmo #23 0x0001
    ssGabeAddAmmo #31 0x0001
    ssVarSet #12 0x0001
    ssGobjEnable #19
    end
  endevent
  event 33 0x0013
    ssGabeTeleport #42 0x000B
    ssXAPlay #3
    subtitle_wait "/175/Shi Hao:\"We had an arrangement.\"/45/JRA Member:\"It can't be done, security is too tight.  Tell Aramov she asks the impossible.\"/65/Shi Hao:\"Your group has insulted us with your incompetence, and you shall suffer as a result.\""
    ssTimerSet #1 0x0136
    end
  endevent
  event 34 0x0013
    ssXAStop #0
    ssCmd08 #4 0x0000
    ssTimerSet #1 0x0005
    end
  endevent
  event 8 0x0001
    ssNpcMoveNormal 0x00BE
    ssNpcSetTargetNormal 0x00BE
    ssNpcBeating 0x00B0
    ssTimerSet #0 0x0032
    ssVarSet 0x8000 #1
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssNpcBeating 0x00B0
      ssTimerSet #0 0x0032
    else
      ssNpcSetTargetNormal 0x00B0
      ssNpcSetFireMode 0x00B0 #2
    endif
    end
  endevent
  event 40 0x00BF
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssXAPlay 0x0102
    endif
    end
  endevent
  event 15 0x00BF
    ssBoxDisable 0x008B
    ssNpcSetAwareness 0x00BE #2
    end
  endevent
  event 25 0x00BF
    ssBoxDisable 0x008B
    ssNpcSetTarget 0x00BF 0x00C7
    end
  endevent
  event 25 0x8300
    ssBoxDisable 0x008B
    ssDo #1
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0018 0x0000
    then
      ssVarSet #24 0x0063
      ssXAPlay 0x01F7
      subtitle_wait "\"Sniper!  Across the street!\"" 16
      ssNpcMakeRobber 0x00BC
      ssBoxDisable 0x008B
      ssVarSet #13 0x0001
      ssNpcChangeWeapon 0x00BE #4
      ssNpcSetTarget 0x00BB 0x00BC
      ssNpcSetTarget 0x00BE 0x00BC
      ssNpcSetTarget 0x00B0 0x00BC
      ssNpcSetFireMode 0x8300 #2
      ssGeneratorEnable #3
      ssNpcSetTarget 0x00C1 0x00C7
      ssNpcSetTarget 0x00C2 0x00C7
      ssNpcSetTarget 0x00C3 0x00C7
      ssNpcSetFireMode 0x00C1 #3
      ssNpcSetFireMode 0x00C2 #3
      ssNpcSetFireMode 0x00C3 #3
      ssNpcSetAwareness 0x00C1 #2
      ssNpcSetAwareness 0x00C2 #2
      ssNpcSetAwareness 0x00C3 #2
    endif
    end
  endevent
  event 8 0x0010
    ssNpcMakeRobber 0x00BC
    ssNpcCrouch 0x00BC #0
    ssNpcSurrender 0x00BC #0
    ssNpcRun 0x00BC #1
    ssNpcForcePath 0x00BC #5
    end
  endevent
  event 9 0x00BC
    if
      cond ssDATAIsEqual 0x0005
    then
      ssCmd00 #5
      ssXAPlay 0x0235
      ssVarSet 0x8009 #1
      ssGobjSetDisableNever 0x00BC #0
      ssGobjSetActivationDist 0x00BC
      ssNpcDisable 0x00BC
    endif
    end
  endevent
  event 40 0x00BC
    ssNpcSetTarget 0x8300 0x00C7
    ssTimerSet #3 0x003C
    end
  endevent
  event 8 0x0003
    ssGobjSetDisableNever 0x00BC #0
    ssGobjSetActivationDist 0x00BC
    ssNpcDisable 0x00BC
    end
  endevent
  event 6 0x0003
    ssNpcRun THIS #1
    ssNpcSetFireMode THIS #3
    if
      cond ssVarIsEqual 0x000E 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #14 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x000F 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #15 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0010 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #16 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0011 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #17 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0012 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #18 THIS
      ssVarSet #19 0x0001
    endif
    ssVarSet #19 0x0000
    end
  endevent
  event 6 0x0004
    ssNpcRun THIS #1
    ssNpcSetFireMode THIS #3
    if
      cond ssVarIsEqual 0x000E 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #14 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x000F 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #15 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0010 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #16 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0011 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #17 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0012 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #18 THIS
      ssVarSet #19 0x0001
    endif
    ssVarSet #19 0x0000
    end
  endevent
  event 6 0x0005
    ssNpcRun THIS #1
    ssNpcSetFireMode THIS #3
    if
      cond ssVarIsEqual 0x000E 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #14 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x000F 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #15 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0010 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #16 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0011 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #17 THIS
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0012 0x029A
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssVarSet #18 THIS
      ssVarSet #19 0x0001
    endif
    ssVarSet #19 0x0000
    end
  endevent
  event 40 0x200E
    ssTimerSet #11 0x005A
    end
  endevent
  event 8 0x000B
    ssNpcDisable 0x200E
    ssVarSet #14 0x029A
    end
  endevent
  event 40 0x200F
    ssTimerSet #12 0x005A
    end
  endevent
  event 8 0x000C
    ssNpcDisable 0x200F
    ssVarSet #15 0x029A
    end
  endevent
  event 40 0x2010
    ssTimerSet #13 0x005A
    end
  endevent
  event 8 0x000D
    ssNpcDisable 0x2010
    ssVarSet #16 0x029A
    end
  endevent
  event 40 0x2011
    ssTimerSet #14 0x005A
    end
  endevent
  event 8 0x000E
    ssNpcDisable 0x2011
    ssVarSet #17 0x029A
    end
  endevent
  event 40 0x2012
    ssTimerSet #15 0x005A
    end
  endevent
  event 8 0x000F
    ssNpcDisable 0x2012
    ssVarSet #18 0x029A
    end
  endevent
  event 40 0x00BE
    ssTimerSet #2 0x003C
    end
  endevent
  event 8 0x0002
    ssGobjSetDisableNever 0x00BE #0
    ssGobjSetActivationDist 0x00BE
    ssNpcDisable 0x00BE
    end
  endevent
  event 40 0x00B0
    ssTimerSet #6 0x003C
    end
  endevent
  event 8 0x0006
    ssGobjSetDisableNever 0x00B0 #0
    ssGobjSetActivationDist 0x00B0
    ssNpcDisable 0x00B0
    end
  endevent
  event 40 0x00BF
    ssTimerSet #5 0x003C
    end
  endevent
  event 8 0x0005
    ssGobjSetDisableNever 0x00BF #0
    ssGobjSetActivationDist 0x00BF
    ssNpcDisable 0x00BF
    end
  endevent
  event 40 0x00BB
    ssTimerSet #4 0x003C
    end
  endevent
  event 8 0x0004
    ssGobjSetDisableNever 0x00BB #0
    ssGobjSetActivationDist 0x00BB
    ssNpcDisable 0x00BB
    end
  endevent
  event 40 0x00C0
    ssVarInc #21
    ssTimerSet #7 0x003C
    ssDo #0
    end
  endevent
  event 8 0x0007
    ssGobjDisable 0x00C0
    end
  endevent
  event 40 0x00C1
    ssVarInc #21
    ssTimerSet #8 0x003C
    ssDo #0
    end
  endevent
  event 8 0x0008
    ssGobjDisable 0x00C1
    end
  endevent
  event 40 0x00C2
    ssVarInc #21
    ssTimerSet #9 0x003C
    ssDo #0
    end
  endevent
  event 8 0x0009
    ssGobjDisable 0x00C2
    end
  endevent
  event 40 0x00C3
    ssVarInc #21
    ssTimerSet #10 0x003C
    ssDo #0
    end
  endevent
  event 8 0x000A
    ssGobjDisable 0x00C3
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0015 0x0001
    then
      ssXAPlay 0x01F8
    endif
    if
      cond ssVarIsEqual 0x0015 0x0002
    then
      ssXAPlay 0x01F9
    endif
    if
      cond ssVarIsEqual 0x0015 0x0003
    then
      ssXAPlay 0x01E5
    endif
    if
      cond ssVarIsEqual 0x0015 0x0004
    then
    endif
    end
  endevent
  event 8 0x0011
    ssDo #2
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssVarSet #11 0x0063
      ssTimerSet #16 0x001E
    endif
    if
      cond ssGeneratorIsDead 0x0003
      cond ssVarIsEqual 0x0014 0x0001 /and
    then
      ssNpcEnable 0x00C0
      ssNpcEnable 0x00C1
      ssGeneratorEnable #4
      ssVarSet #20 0x0002
    endif
    if
      cond ssGeneratorIsDead 0x0004
      cond ssVarIsEqual 0x0014 0x0002 /and
    then
      ssNpcEnable 0x00C2
      ssGeneratorEnable #5
      ssVarSet #20 0x0003
    endif
    if
      cond ssGeneratorIsDead 0x0005
      cond ssVarIsEqual 0x0014 0x0003 /and
    then
      ssNpcEnable 0x00C3
      ssVarSet #20 0x0000
    endif
    if
      cond ssNpcIsAlive 0x8407 /all
      cond ssVarIsEqual 0x0016 0x0000 /and
    then
      ssVarSet #22 0x0001
    endif
    if
      cond ssNpcIsDead 0x8407 /all
      cond ssVarIsEqual 0x0016 0x0000 /and
    then
      ssVarSet #22 0x0002
      ssDo #1
    endif
    if
      cond ssNpcIsAlive 0x8407 /all
      cond ssVarIsEqual 0x0016 0x0001 /and
    then
      ssVarSet #22 0x0000
    endif
    if
      cond ssVarIsEqual 0x0015 0x0004
      cond ssNpcIsDown 0x00BE /and
      cond ssVarIsEqual 0x0017 0x0000 /and
    then
      ssVarSet #23 0x0063
      ssTimerSet #17 0x0005
      ssNpcGetAmmoCountFcn 0x00C7 #21
      ssVarSetPoint@97 0x800C
      ssNpcGetAmmoCountFcn 0x00C7 #2
      ssVarSetPoint@97 0x800D
      ssNpcGetAmmoCountFcn 0x00C7 #31
      ssVarSetPoint@97 0x800E
    endif
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsGreaterThan 0x800C 0x0007
      cond ssVarIsEqual 0x800D 0x001E /and
      cond ssVarIsEqual 0x800E 0x000A /and
    then
      ssCmd00 #15
      ssXAPlay 0x0235
    else
      ssVarSet 0x800C 0x0058
      ssVarSet 0x800D 0x0058
      ssVarSet 0x800E 0x0058
    endif
    ssGobjEnable #26
    end
  endevent
  event 33 0x001A
    ssGabeTeleport #46 0x000B
    ssXARadio #57 0x0001
    ssVarSet 0x8000 #2
    ssBoxDisable 0x008E
    ssGobjDisable 0x8403
    end
  endevent
  event 34 0x001A
    ssXAStop #0
    ssScriptEnable #13
    ssCmd08 #4 0x0001
    ssScriptDisable #14
    end
  endevent
  tail 0x000D
  leftover 0x68000000
endscript

script DOOR_NAMES
  flags 0x00FF1001
  data 0x0046 0x0047 0x0048 0x0049 0x004A 0x004B 0x004C 0x004D 0x004E 0x004F 0x0050 0x0051 0x0052 0x0053 0x0054 0x0055
  start 0x250
  event 1 0x0000
    ssGobjHide 0x8800
    ssGobjHide 0x8808
    end
  endevent
  event 3 0x0020
    ssGobjShow #70
    end
  endevent
  event 4 0x0020
    ssGobjHide #70
    end
  endevent
  event 3 0x0021
    ssGobjShow #71
    end
  endevent
  event 4 0x0021
    ssGobjHide #71
    end
  endevent
  event 3 0x0022
    ssGobjShow #72
    end
  endevent
  event 4 0x0022
    ssGobjHide #72
    end
  endevent
  event 3 0x0023
    ssGobjShow #73
    end
  endevent
  event 4 0x0023
    ssGobjHide #73
    end
  endevent
  event 3 0x0024
    ssGobjShow #74
    end
  endevent
  event 4 0x0024
    ssGobjHide #74
    end
  endevent
  event 3 0x0025
    ssGobjShow #75
    end
  endevent
  event 4 0x0025
    ssGobjHide #75
    end
  endevent
  event 3 0x0026
    ssGobjShow #76
    end
  endevent
  event 4 0x0026
    ssGobjHide #76
    end
  endevent
  event 3 0x0027
    ssGobjShow #77
    end
  endevent
  event 4 0x0027
    ssGobjHide #77
    end
  endevent
  event 3 0x0028
    ssGobjShow #78
    end
  endevent
  event 4 0x0028
    ssGobjHide #78
    end
  endevent
  event 3 0x0029
    ssGobjShow #79
    end
  endevent
  event 4 0x0029
    ssGobjHide #79
    end
  endevent
  event 3 0x002A
    ssGobjShow #80
    end
  endevent
  event 4 0x002A
    ssGobjHide #80
    end
  endevent
  event 3 0x002B
    ssGobjShow #81
    end
  endevent
  event 4 0x002B
    ssGobjHide #81
    end
  endevent
  event 3 0x002C
    ssGobjShow #82
    end
  endevent
  event 4 0x002C
    ssGobjHide #82
    end
  endevent
  event 3 0x002D
    ssGobjShow #83
    end
  endevent
  event 4 0x002D
    ssGobjHide #83
    end
  endevent
  event 3 0x002E
    ssGobjShow #84
    end
  endevent
  event 4 0x002E
    ssGobjHide #84
    end
  endevent
  event 3 0x002F
    ssGobjShow #85
    end
  endevent
  event 4 0x002F
    ssGobjHide #85
    end
  endevent
  leftover 0x00000000
endscript

script CHIT_CHAT
  flags 0x04141901
  data 0x00B1 0x00B2 0x00B9 0x00BA 0x00B3 0x00B4 0x00B5 0x00B6 0x00B7 0x00B8 0x00B1 0x00B2 0x00B9 0x00BA 0x00B7 0x00B8 0x00B3 0x00B4 0x00B5 0x00B6 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 14 +17
  event 1 0x0000
    ssNpcMakeCop 0x8A00
    ssNpcForcePath 0x8A00 0x0078
    ssNpcSetAwareness 0x8A00 #0
    ssNpcEnable 0x840A
    ssNpcStop 0x00B1
    ssNpcWalk 0x8A00 #1
    ssBoxDisable #49
    end
  endevent
  event 3 0x0071
    ssGobjDisable 0x8410
    ssNpcEnable 0x840A
    end
  endevent
  event 3 0x0072
    ssGobjDisable 0x840A
    ssNpcEnable 0x8410
    end
  endevent
  event 3 0x0073
    ssGobjDisable 0x820E
    ssNpcEnable 0x8410
    end
  endevent
  event 3 0x0074
    ssGobjDisable 0x8410
    ssNpcEnable 0x820E
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x00B3 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B3 0x00C7
      ssVarSet #20 0x00B3
      ssVarSet #24 0x0001
      ssDo #0
    else
      ssNpcSetTargetNormal 0x00B3
      ssNpcForcePath 0x00B3 0x0078
    endif
    if
      cond ssGabeIsNear 0x00B4 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B4 0x00C7
      ssVarSet #20 0x00B4
      ssVarSet #24 0x0001
      ssDo #1
    else
      ssNpcSetTargetNormal 0x00B4
      ssNpcForcePath 0x00B4 0x0078
    endif
    if
      cond ssGabeIsNear 0x00B5 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B5 0x00C7
      ssVarSet #20 0x00B5
      ssVarSet #24 0x0001
      ssDo #2
    else
      ssNpcSetTargetNormal 0x00B5
      ssNpcForcePath 0x00B5 0x0078
    endif
    if
      cond ssGabeIsNear 0x00B6 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B6 0x00C7
      ssVarSet #20 0x00B6
      ssVarSet #24 0x0002
      ssDo #3
    else
      ssNpcSetTargetNormal 0x00B6
      ssNpcForcePath 0x00B6 0x0078
    endif
    if
      cond ssGabeIsNear 0x00B7 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B7 0x00C7
      ssVarSet #20 0x00B7
      ssVarSet #24 0x0002
      ssDo #4
    else
      ssNpcSetTargetNormal 0x00B7
      ssNpcForcePath 0x00B7 0x0078
    endif
    if
      cond ssGabeIsNear 0x00B8 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B8 0x00C7
      ssVarSet #20 0x00B8
      ssVarSet #24 0x0002
      ssDo #5
    else
      ssNpcSetTargetNormal 0x00B8
      ssNpcForcePath 0x00B8 0x0078
    endif
    if
      cond ssGabeIsNear 0x00B9 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00B9 0x00C7
      ssVarSet #20 0x00B9
      ssVarSet #24 0x0001
      ssDo #6
    else
      ssNpcSetTargetNormal 0x00B9
      ssNpcForcePath 0x00B9 0x0078
    endif
    if
      cond ssGabeIsNear 0x00BA 0x0004
    then
      ssNpcSetHeadAimingTarget 0x00BA 0x00C7
      ssVarSet #20 0x00BA
      ssVarSet #24 0x0001
      ssDo #7
    else
      ssNpcSetTargetNormal 0x00BA
      ssNpcForcePath 0x00BA 0x0078
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #8
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #9
    endif
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #10
    endif
    end
  endevent
  event 11 0x0003
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #11
    endif
    end
  endevent
  event 11 0x0004
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #12
    endif
    end
  endevent
  event 11 0x0005
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #13
    endif
    end
  endevent
  event 11 0x0006
    if
      cond ssVarIsEqual 0x0016 0x0000
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #14
    endif
    end
  endevent
  event 11 0x0007
    if
      cond ssVarIsEqual 0x0016 0x0000
      cond ssVarIsEqual 0x800A 0x0000 /and
    then
      ssVarSet #22 0x0001
      ssVarSet #21 0x2014
      ssTimerSet #0 0x012C
      ssNpcStop 0x2015
      ssGobjLookAt 0x2015 0x00C7
      ssDo #15
    endif
    end
  endevent
  event 11 0x0008
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B3
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B3
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B3
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B3
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B3
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B3
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B3
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B3
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B3
      endif
    endif
    end
  endevent
  event 11 0x0009
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B4
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B4
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B4
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B4
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B4
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B4
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B4
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B4
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B4
      endif
    endif
    end
  endevent
  event 11 0x000A
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B5
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B5
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B5
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B5
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B5
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B5
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B5
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B5
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B5
      endif
    endif
    end
  endevent
  event 11 0x000B
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B6
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B6
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B6
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B6
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B6
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B6
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B6
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B6
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B6
      endif
    endif
    end
  endevent
  event 11 0x000C
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B7
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B7
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B7
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B7
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B7
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B7
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B7
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B7
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B7
      endif
    endif
    end
  endevent
  event 11 0x000D
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B8
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B8
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B8
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B8
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B8
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B8
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B8
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B8
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B8
      endif
    endif
    end
  endevent
  event 11 0x000E
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00B9
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00B9
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00B9
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00B9
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00B9
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00B9
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00B9
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00B9
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00B9
      endif
    endif
    end
  endevent
  event 11 0x000F
    ssVarSetRandom #23 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01C5 0x00BA
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0182 0x00BA
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x01B5 0x00BA
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x00F8 0x00BA
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x01C6 0x00BA
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0209 0x00BA
      endif
    endif
    if
      cond ssVarIsEqual 0x0017 0x0002
    then
      if
        cond ssVarIsEqual 0x0018 0x0000
      then
        ssXAPlayGobjLow 0x01F6 0x00BA
      endif
      if
        cond ssVarIsEqual 0x0018 0x0001
      then
        ssXAPlayGobjLow 0x0190 0x00BA
      endif
      if
        cond ssVarIsEqual 0x0018 0x0002
      then
        ssXAPlayGobjLow 0x0172 0x00BA
      endif
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #22 0x0000
    end
  endevent
  event 3 0x0068
    ssNpcSetHeadAimingTarget 0x00B1 0x00C7
    ssBoxDisable #48
    ssBoxEnable #49
    ssBoxDisable #104
    ssBoxDisable #41
    ssGobjEnable #15
    end
  endevent
  event 33 0x000F
    ssGabeTeleport 0x00A6 #0
    ssXAPlay #71
    subtitle_wait .words 0x6C43 0x7265 0x3A6B 0x4322 0x6E61 0x4920 0x6820 0x6C65 0x2070 0x6F79 0x2C75 0x7320 0x7269 0x223F 0x342F 0x2F32 0x6147 0x6562 0x223A 0x2049 0x656E 0x6465 0x6120 0x7220 0x6F6F 0x206D 0x656B 0x2E79 0x2020 0x6F52 0x6D6F 0x3420 0x3331 0x202C 0x6572 0x6967 0x7473 0x7265 0x6465 0x7520 0x646E 0x7265 0x4E20 0x6761 0x6C6F 0x222E 0x372F 0x2F35 0x6C43 0x7265 0x3A6B 0x5922 0x7365 0x7320 0x7269 0x202C 0x6568 0x6572 0x7920 0x756F 0x6120 0x6572 0x222E 0x342F 0x2F35 0x6147 0x6562 0x223A 0x7241 0x6769 0x7461 0x2C6F 0x0022 0xFF00
    end
  endevent
  event 34 0x000F
    ssBoxEnable #105
    ssBoxEnable #106
    ssXAStop #0
    ssNpcSetTargetNormal 0x00B1
    end
  endevent
  event 3 0x0069
    ssBoxDisable #105
    ssBoxDisable #106
    ssGobjEnable #24
    end
  endevent
  event 3 0x006A
    ssBoxDisable #105
    ssBoxDisable #106
    ssGobjEnable #25
    end
  endevent
  event 33 0x0018
    ssVarSet 0x8008 #1
    ssBoxDisable #104
    ssNpcWalk 0x00B1 #1
    ssNpcSetAwareness 0x00B1 #2
    ssNpcFollowGabe 0x00B1 #0
    ssNpcSetHeadAimingTarget 0x00B1 0x00C7
    ssTimerSet #1 0x012C
    ssXAPlayGobjLow 0x0158 0x00B1
    subtitle_wait .words 0x6C43 0x7265 0x3A6B 0x5722 0x6168 0x2074 0x7261 0x2065 0x6F79 0x2075 0x6F64 0x6E69 0x3F67 0x2020 0x654C 0x7661 0x2065 0x6F6E 0x2077 0x726F 0x4920 0x7720 0x6C69 0x206C 0x6163 0x6C6C 0x7420 0x6568 0x7020 0x6C6F 0x6369 0x2165 0x0022 0x00B7
    end
  endevent
  event 34 0x0018
    ssXAStop #0
    end
  endevent
  event 33 0x0019
    ssVarSet 0x8008 #1
    ssBoxDisable #104
    ssNpcWalk 0x00B1 #1
    ssNpcSetAwareness 0x00B1 #2
    ssNpcFollowGabe 0x00B1 #0
    ssNpcSetHeadAimingTarget 0x00B1 0x00C7
    ssTimerSet #1 0x012C
    ssXAPlayGobjLow 0x0158 0x00B1
    subtitle_wait .words 0x6C43 0x7265 0x3A6B 0x5722 0x6168 0x2074 0x7261 0x2065 0x6F79 0x2075 0x6F64 0x6E69 0x3F67 0x2020 0x654C 0x7661 0x2065 0x6F6E 0x2077 0x726F 0x4920 0x7720 0x6C69 0x206C 0x6163 0x6C6C 0x7420 0x6568 0x7020 0x6C6F 0x6369 0x2165 0x0022 0x0018
    end
  endevent
  event 34 0x0019
    ssXAStop #0
    end
  endevent
  event 8 0x0001
    if
      cond ssGabeIsNear 0x00B1 0x0010
    then
      ssXAPlayGobjLow 0x018F 0x00B1
    endif
    ssTimerSet #2 0x012C
    end
  endevent
  event 8 0x0002
    if
      cond ssGabeIsNear 0x00B1 0x0010
    then
      ssXAPlayGobjLow 0x0182 0x00B1
    endif
    ssTimerSet #3 0x012C
    end
  endevent
  event 8 0x0003
    if
      cond ssGabeIsNear 0x00B1 0x0010
    then
      ssXAPlayGobjLow 0x0190 0x00B1
    endif
    ssTimerSet #1 0x012C
    end
  endevent
  leftover 0x77000002
endscript

script XAVALVETWO
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 0 +110
  event 0 0x0000
    if
      cond ssXAIsPlaying 0x0158
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      subtitle_wait "\"What are you doing!?  Leave now or I will call the police!\""
      ssVarSet #0 0x0001
    endif
    if
      cond ssXAIsPlaying 0x01C5
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      subtitle_wait "\"Take your bags, sir?\""
      ssVarSet #1 0x0001
    endif
    if
      cond ssXAIsPlaying 0x0209
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      subtitle_wait "\"Can I help you, sir?\""
      ssVarSet #2 0x0001
    endif
    if
      cond ssXAIsPlaying 0x01B5
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      subtitle_wait "\"Can I show you to your room?\""
      ssVarSet #3 0x0001
    endif
    if
      cond ssXAIsPlaying 0x00F8
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      subtitle_wait .words 0x4B22 0x6E6F 0x696E 0x6863 0x7769 0x2E61 0x2020 0x6F48 0x2077 0x6163 0x206E 0x2049 0x6568 0x706C 0x7920 0x756F 0x223F 0x6F00
      ssVarSet #4 0x0001
    endif
    if
      cond ssXAIsPlaying 0x01F6
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      subtitle_wait .words 0x4722 0x6F6F 0x2064 0x7665 0x6E65 0x6E69 0x2E67 0x0022 0x8000
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 5 0x0158
    ssVarSet #0 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x01C5
    ssVarSet #1 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x0209
    ssVarSet #2 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x01B5
    ssVarSet #3 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x00F8
    ssVarSet #4 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x01F6
    ssVarSet #5 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 13 0x00C7
    ssVarSetRandom #6 0x0002
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssXAPlay 0x00BF
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssXAPlay 0x00B9
    endif
    end
  endevent
  tail 0x0183
  leftover 0xFE1C0001
endscript

script XAVALVE
  flags 0x00000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 0 +94
  event 0 0x0000
    if
      cond ssXAIsPlaying 0x0172
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      subtitle_wait "\"Do you need a taxi?\"" 12
      ssVarSet #0 0x0001
    endif
    if
      cond ssXAIsPlaying 0x0159
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      subtitle_wait "\"Is there anything I can do for you?\"" 20
      ssVarSet #1 0x0001
    endif
    if
      cond ssXAIsPlaying 0x01C6
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      subtitle_wait "\"What are you doing here?\""
      ssVarSet #2 0x0001
    endif
    if
      cond ssXAIsPlaying 0x018F
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      subtitle_wait .words 0x5922 0x756F 0x6420 0x6E6F 0x7427 0x6220 0x6C65 0x6E6F 0x2067 0x6162 0x6B63 0x6820 0x7265 0x2165 0x0022 0x0172
      ssVarSet #3 0x0001
    endif
    if
      cond ssXAIsPlaying 0x0190
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      subtitle_wait .words 0x4722 0x6575 0x7473 0x2073 0x7261 0x6E65 0x7427 0x6120 0x6C6C 0x776F 0x6465 0x6920 0x206E 0x6874 0x7369 0x6120 0x6572 0x2161 0x0022 0x7265
      ssVarSet #4 0x0001
    endif
    if
      cond ssXAIsPlaying 0x0182
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      subtitle_wait .words 0x5922 0x756F 0x7320 0x6F68 0x6C75 0x2064 0x656C 0x7661 0x2065 0x6874 0x7369 0x6120 0x6572 0x2061 0x6D69 0x656D 0x6964 0x7461 0x6C65 0x2179 0x0022 0x6F79
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 5 0x0172
    ssVarSet #0 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x0159
    ssVarSet #1 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x01C6
    ssVarSet #2 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x018F
    ssVarSet #3 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x0190
    ssVarSet #4 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  event 5 0x0182
    ssVarSet #5 0x0000
    ssVarSet 0x800A #0
    end
  endevent
  leftover 0x20737473
endscript

script XATEST
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssXAPlay 0x010E
    end
  endevent
  event 5 0x010E
    ssXAPlay #90
    end
  endevent
  event 5 0x005A
    ssXAPlay 0x00DA
    end
  endevent
  event 5 0x00DA
    ssXAPlay #118
    end
  endevent
  event 5 0x0076
    ssXAPlay 0x010E
    end
  endevent
  leftover 0xC509FF00
endscript

script GO_TO_YOUR_ROOM
  flags 0x02000201
  data 0x0000 0x0000
  timers 0 0
  start event 1 +25
  event 1 0x0000
    ssTimerSet #0 0x0E10
    end
  endevent
  event 8 0x0000
    ssVarInc #0
    ssTimerSet #0 0x0E10
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssVarSet #0 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXARadio 0x00C9 #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXARadio 0x012A #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXARadio 0x010D #2
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXARadio 0x00BE #2
    endif
    end
  endevent
  event 10 0x003B
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssCmd4C #4 0x0058
      ssVarSet #1 0x0063
      ssBoxDisable #41
      ssGobjHide #79
      ssGobjEnable #23
    endif
    end
  endevent
  event 10 0x0058
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssCmd4C #0 0x0058
      ssVarSet #1 0x0063
      ssBoxDisable #41
      ssGobjHide #79
      ssGobjMessage #59 0x0012
      ssGobjEnable #23
    endif
    end
  endevent
  event 33 0x0017
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssVarSet 0x8003 #2
    ssNpcActivateImmediate #89
    ssModelOp #4 0x0059
    ssNpcSetAwareness #89 0x0000
    ssNpcForcePath #89 0x0001
    ssGabeTeleport #44 0x000C
    ssTimerSet #1 0x003C
    end
  endevent
  event 8 0x0001
    ssXAPlay 0x013A
    end
  endevent
  event 34 0x0017
    ssXAStop #0
    ssGobjMessage #59 0x0012
    ssModelOp #5 0x0059
    ssGabeTeleport #45 0x000B
    ssScriptDisable #16
    ssScriptDisable #15
    ssScriptEnable #14
    ssScriptDisable #20
    end
  endevent
  leftover 0x4C840000
endscript

script JEFFELEVATORS
  flags 0x050A0C01
  data 0x003C 0x003D 0x003E 0x003F 0x00B1 0x00B2 0x00B9 0x00BA 0x00B7 0x00B8 0x0000 0x0000
  timers 0 0 0 0 0
  start event 10 +9
  event 1 0x0000
    ssNpcStop 0x00B2
    end
  endevent
  event 16 0x0000
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssGobjEnable 0x00CB
    end
  endevent
  event 33 0x00CB
    ssNpcTeleportToPoint 0x00B2 #1
    ssTimerSet #0 0x01A0
    ssGabeTeleport 0x00D9 #39
    ssNpcActivateImmediate #91
    ssModelOp #4 0x005B
    ssNpcSetAwareness #91 0x0000
    ssNpcWalk #91 0x0001
    ssNpcStop #91
    ssNpcDestinationPoint 0x00B2 #7
    ssXAPlay 0x01B5
    subtitle_wait "Bellhop:\"Show you to your room, sir?\"" 20
    end
  endevent
  event 9 0x00B2
    if
      cond ssDATAIsEqual 0x0007
    then
      ssGobjMessage #60 0x0012
      ssGobjMessage #62 0x0012
      ssNpcDestinationPoint #91 0x0001
      ssNpcDestinationPoint 0x00B2 #9
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssNpcForcePath #91 0x0005
      ssNpcForcePath 0x00B2 #6
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssGobjMessage #60 0x0012
      ssGobjMessage #62 0x0012
      ssNpcForcePath 0x00B2 #10
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcSetHeadAimingTarget 0x00B2 0x005B
      ssTimerSet #3 0x003C
      ssTimerSet #4 0x001E
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
    endif
    end
  endevent
  event 8 0x0004
    ssVarSet #11 0x0001
    end
  endevent
  event 8 0x0003
    ssXAPlay 0x014E
    subtitle_wait "Bellhop:\"Weather sure is crazy.  Raining off and on all night.  Crazy.\"\x09"
    end
  endevent
  event 8 0x0000
    ssVarSet #11 0x0063
    ssGobjMessage #61 0x0012
    ssGobjMessage #63 0x0012
    ssNpcTeleportToPoint 0x00B2 #11
    ssNpcTeleportToPoint #91 0x0006
    ssTimerSet #1 0x001E
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #91 0x0007
    ssTimerSet #2 0x001E
    end
  endevent
  event 8 0x0002
    ssGobjMessage #61 0x0012
    ssGobjMessage #63 0x0012
    end
  endevent
  event 34 0x00CB
    ssVarSet #11 0x0063
    ssTimerSet #3 0x0000
    ssGabeTeleport 0x00DA #5
    ssModelOp #5 0x005B
    ssNpcDisable 0x8404
    ssNpcEnable 0x8208
    ssGobjHide 0x8400
    ssVarSet #10 0x0001
    ssBoxDisable #104
    ssScriptDisable #21
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssControllerShake #0
    endif
    end
  endevent
  leftover 0x4E454F54
endscript

script RAIN_AND_FOG
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +9
  event 1 0x0000
    ssVarSet #0 0x0001
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssFogTerrain 0x09C4 #2
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssFogTerrain 0x0FA0 #2
    endif
    end
  endevent
  event 3 0x005E
    ssVarSet #0 0x0000
    ssFogTerrain 0x0FA0 #2
    end
  endevent
  event 3 0x0063
    ssVarSet #0 0x0001
    ssFogTerrain 0x09C4 #2
    end
  endevent
  event 3 0x005F
    ssVarSet #0 0x0000
    ssFogTerrain 0x0FA0 #2
    end
  endevent
  event 3 0x0064
    ssVarSet #0 0x0001
    ssFogTerrain 0x09C4 #2
    end
  endevent
  event 3 0x0065
    ssVarSet #0 0x0000
    ssFogTerrain 0x09C4 #2
    end
  endevent
  event 3 0x0060
    ssVarSet #0 0x0001
    ssFogTerrain 0x0FA0 #2
    end
  endevent
  event 3 0x0066
    ssVarSet #0 0x0000
    ssFogTerrain 0x09C4 #2
    end
  endevent
  event 3 0x0061
    ssVarSet #0 0x0001
    ssFogTerrain 0x0FA0 #2
    end
  endevent
  event 3 0x0067
    ssVarSet #0 0x0000
    ssFogTerrain 0x09C4 #2
    end
  endevent
  event 3 0x0062
    ssVarSet #0 0x0001
    ssFogTerrain 0x0FA0 #2
    end
  endevent
  tail 0xFF00
  leftover 0x0067C307
endscript

script GLOBALS
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    end
  endevent
  event 10 0x003A
    ssBoxDisable #121
    ssVarSet 0x8004 #1
    ssGobjMessage 0x009C #18
    end
  endevent
  event 3 0x006D
    ssGobjShow 0x0104
    end
  endevent
  event 4 0x006D
    ssGobjHide 0x0104
    end
  endevent
  leftover 0x00000000
endscript

script SOUNDSCRIPT
  flags 0x01040C01
  data 0x00DB 0x00DC 0x00DD 0x00DE 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 8 +5
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssCmd4C #49 0x00F2
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssCmd4C #49 0x00F2
    endif
    if
      cond ssBoxIsInUse 0x0000
      cond ssBoxIsInUse 0x0001 /or
    then
      ssCmd4B #52
    endif
    end
  endevent
  event 11 0x0000
    ssVarSetRandom #4 0x0002
    ssTimerSet #0 0x0140
    if
      cond ssBoxIsInUse 0x006E
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssCmd4C #59 0x00EF
    endif
    if
      cond ssBoxIsInUse 0x006E
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssCmd4C #60 0x00F0
    endif
    end
  endevent
  event 8 0x0000
    ssDo #0
    end
  endevent
  event 13 0x8400
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      if
        cond ssBoxIsInUse 0x006F
      then
        ssCmd4C #49 0x00F2
      endif
      ssVarSet #7 0x0001
      ssVarSet #10 0x0063
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x006F
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #6 0x0001
      ssVarSet #8 0x0001
      ssCmd4C #49 0x00F2
    endif
    if
      cond ssBoxIsInUse 0x006F /not
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #6 0x0000
      ssVarSet #8 0x0000
      ssCmd4D #49
    endif
    if
      cond ssBoxIsInUse 0x006F
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #6 0x0001
      ssVarSet #9 0x0001
      ssCmd4C #49 0x00F2
    endif
    if
      cond ssBoxIsInUse 0x006F /not
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #6 0x0000
      ssVarSet #9 0x0000
      ssCmd4D #49
    endif
    if
      cond ssGabeIsNear 0x00A7 0x0014
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssVarSet #11 0x0001
      ssCmd4C #53 0x00A7
    endif
    if
      cond ssGabeIsNear 0x00A7 0x0014 /not
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssVarSet #11 0x0000
      ssCmd4D #53
    endif
    end
  endevent
  event 3 0x0000
    if
      cond ssBoxIsInUse 0x0001 /not
    then
      ssCmd4B #52
    endif
    end
  endevent
  event 4 0x0000
    if
      cond ssBoxIsInUse 0x0001 /not
    then
      ssCmd4D #52
    endif
    end
  endevent
  event 3 0x0001
    if
      cond ssBoxIsInUse 0x0000 /not
    then
      ssCmd4B #52
    endif
    end
  endevent
  event 4 0x0001
    if
      cond ssBoxIsInUse 0x0000 /not
    then
      ssCmd4D #52
    endif
    end
  endevent
  event 3 0x0075
    ssCmd4B #57
    end
  endevent
  event 4 0x0075
    ssCmd4D #57
    end
  endevent
  event 3 0x0076
    ssCmd4B #57
    end
  endevent
  event 4 0x0076
    ssCmd4D #57
    end
  endevent
  event 3 0x0057
    ssCmd4B #54
    end
  endevent
  event 4 0x0057
    ssCmd4D #54
    end
  endevent
  event 3 0x0058
    ssCmd4B #55
    end
  endevent
  event 4 0x0058
    ssCmd4D #55
    end
  endevent
  event 3 0x0059
    ssCmd4B #56
    end
  endevent
  event 4 0x0059
    ssCmd4D #56
    end
  endevent
  event 3 0x005A
    ssCmd4B #54
    end
  endevent
  event 4 0x005A
    ssCmd4D #54
    end
  endevent
  event 3 0x005B
    ssCmd4B #55
    end
  endevent
  event 4 0x005B
    ssCmd4D #55
    end
  endevent
  event 3 0x0070
    ssCmd4B #51
    end
  endevent
  event 4 0x0070
    ssCmd4D #51
    end
  endevent
  leftover 0x00048440
endscript

script FACESWAPPING
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 2 +38
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcSetTexture 0x00B1 #0
    ssNpcSetTexture 0x00B2 #1
    ssNpcSetTexture 0x00B3 #2
    ssNpcSetTexture 0x00B4 #3
    ssNpcSetTexture 0x00B5 #4
    ssNpcSetTexture 0x00B6 #0
    ssNpcSetTexture 0x00B8 #1
    ssNpcSetTexture #10 0x0002
    ssNpcSetTexture #11 0x0003
    ssNpcSetTexture #12 0x0004
    ssNpcSetTexture 0x00B0 #5
    ssNpcSetTexture 0x00BB #6
    ssNpcSetTexture 0x00BF #7
    ssNpcSetTexture #52 0x0008
    ssNpcSetTexture #53 0x0009
    ssNpcSetTexture #54 0x000A
    ssNpcSetTexture #55 0x0007
    ssNpcSetTexture 0x009B #10
    ssNpcSetTexture 0x00A8 #5
    ssNpcSetTexture 0x00A9 #6
    ssNpcSetTexture 0x00AA #7
    ssNpcSetTexture 0x00AB #8
    ssNpcSetTexture 0x00AC #9
    ssNpcSetTexture 0x00AD #10
    ssNpcSetTexture 0x00AE #5
    ssNpcSetTexture 0x00AF #6
    ssNpcSetTexture 0x00A3 #7
    ssNpcSetTexture 0x00A4 #8
    ssNpcSetTexture 0x00A5 #9
    ssNpcSetTexture 0x00FC #10
    ssNpcSetTexture 0x00FD #5
    ssNpcSetTexture 0x00FE #6
    ssNpcSetTexture 0x00FF #7
    ssNpcSetTexture 0x0100 #8
    ssNpcSetTexture 0x0101 #9
    ssNpcSetTexture 0x0102 #10
    ssNpcSetTexture 0x00BE #11
    ssNpcSetTexture 0x00C0 #11
    ssNpcSetTexture 0x00C1 #11
    ssNpcSetTexture 0x00C2 #11
    ssNpcSetTexture 0x00C3 #11
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #10
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #9
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0009
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #10
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #9
    end
  endevent
  event 6 0x000E
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0012
    ssNpcSetTexture THIS #10
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #9
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0015
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0016
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0017
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0003
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #9
      ssVarSet #0 0x0005
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #8
      ssVarSet #0 0x0004
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #7
      ssVarSet #0 0x0003
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #6
      ssVarSet #0 0x0002
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #5
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 6 0x0004
    if
      cond ssVarIsEqual 0x0001 0x0004
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #10
      ssVarSet #1 0x0005
    endif
    if
      cond ssVarIsEqual 0x0001 0x0003
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #9
      ssVarSet #1 0x0004
    endif
    if
      cond ssVarIsEqual 0x0001 0x0002
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #8
      ssVarSet #1 0x0003
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #7
      ssVarSet #1 0x0002
    endif
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #6
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 6 0x0005
    if
      cond ssVarIsEqual 0x0002 0x0004
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #7
      ssVarSet #2 0x0005
    endif
    if
      cond ssVarIsEqual 0x0002 0x0003
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #8
      ssVarSet #2 0x0004
    endif
    if
      cond ssVarIsEqual 0x0002 0x0002
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #10
      ssVarSet #2 0x0003
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #9
      ssVarSet #2 0x0002
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssGobjForceSorting THIS #4
      ssNpcSetTexture THIS #6
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #10
    end
  endevent
  tail 0x8400
  leftover 0x00020002
endscript

script MASTEROBJECTIVE
  flags 0x00000201
  data 0x0000 0x0000
  start event 3 +1
  event 10 0x00F4
    ssBoxDisable #123
    ssVarInc #0
    ssDo #0
    end
  endevent
  event 10 0x00F5
    ssBoxDisable #122
    ssVarInc #0
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlayLow 0x00C9
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlayLow 0x010D
    endif
    end
  endevent
  event 3 0x0036
    ssBoxDisable #54
    ssBoxEnable #53
    ssBoxEnable #55
    end
  endevent
  event 3 0x0037
    ssBoxDisable #55
    subtitle_wait .words 0x7453 0x7961 0x4F20 0x204E 0x6174 0x6B73 0x0021 0xFE07
    end
  endevent
  event 3 0x0035
    ssBoxDisable #53
    ssCmd08 #2 0x0000
    end
  endevent
  tail 0x8400
  leftover 0x00020000
endscript

script DOUBLESECRETSECRET
  flags 0x02000101
  data 0x0000 0x0000
  timers 0 0
  start event 2 +5
  event 1 0x0000
    ssTimerSet #1 0x0258
    end
  endevent
  event 8 0x0001
    ssScriptDisable #27
    end
  endevent
  event 3 0x0012
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssTimerSet #0 0x0064
    else
      ssScriptDisable #27
    endif
    end
  endevent
  event 3 0x0013
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
    else
      ssVarSet #0 0x0063
      ssScriptDisable #27
    endif
    end
  endevent
  event 3 0x0014
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssVarSet #0 0x0002
    else
      ssVarSet #0 0x0063
      ssScriptDisable #27
    endif
    end
  endevent
  event 3 0x0015
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssVarSet #0 0x0003
    else
      ssVarSet #0 0x0063
      ssScriptDisable #27
    endif
    end
  endevent
  event 3 0x0016
    ssVarSet #0 0x0063
    end
  endevent
  event 8 0x0000
    if
      cond ssGabeIsCrouching 0x0000
      cond ssBoxIsInUse 0x0012 /and
      cond ssNpcIsInViewCone 0x0030 /not,and
      cond ssVarIsEqual 0x0000 0x0003 /and
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssCmd00 #0
    ssCmd00 #5
    ssCmd00 #6
    ssCmd00 #7
    ssCmd00 #8
    ssCmd00 #9
    ssCmd00 #10
    ssCmd00 #11
    ssCmd00 #12
    ssCmd00 #13
    ssCmd00 #14
    ssCmd00 #15
    ssCmd00 #1
    ssCmd00 #2
    ssCmd4B #59
    ssScriptDisable #27
    end
  endevent
  tail 0x0002
  leftover 0x00030180
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #18
    end
  endevent
  event 33 0x0012
    ssXARadio #73 0x0001
    end
  endevent
  event 34 0x0012
    ssXAStop #0
    ssScriptEnable #21
    ssScriptDisable #28
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x02001101
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x274
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #0
    ssScriptEnable #23
    ssScriptEnable #22
    ssScriptEnable #20
    ssScriptEnable #16
    ssScriptEnable #15
    ssScriptEnable #25
    ssScriptEnable #26
    ssScriptEnable #24
    ssBoxDisable #124
    ssBoxDisable #2
    ssGobjHide #7
    ssBoxDisable #53
    ssBoxDisable #55
    ssBoxDisable #105
    ssBoxDisable #106
    ssBoxDisable #120
    ssGobjHide 0x00F3
    ssBoxDisable #51
    ssGobjHide #87
    ssNpcCASAction #50 0x005A
    ssNpcCASAction #51 0x005A
    end
  endevent
  event 16 0x0000
    ssNpcCASAction #50 0x005A
    ssNpcCASAction #51 0x005A
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssScriptEnable #28
      ssVarSet #16 0x0001
    endif
    end
  endevent
  tail 0x5348
  leftover 0x00504157
endscript
