; RIDGE.SS: 20 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000201
  data 0x0000 0x0000
  start event 1 +21
  event 1 0x0000
    ssModelOp #0 0x0001
    ssModelOp #1 0x003F
    ssVarSet #0 0x0001
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet 0x8005 #1
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet 0x8005 #2
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8005 0x0001
    then
      ssVarSet 0x8005 #0
      ssModelOp #3 0x00EB
      ssModelOp #1 0x003F
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x8005 0x0002
    then
      ssVarSet 0x8005 #0
      ssModelOp #3 0x003F
      ssModelOp #1 0x00EB
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
    endif
    end
  endevent
  leftover 0x0005FE0F
endscript

script NPCFACETEXTURES
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +6
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssVarSet #0 0x0001
    ssNpcSetTexture 0x00DA #1
    ssNpcSetTexture 0x00DB #2
    ssNpcSetTexture 0x00DC #7
    ssNpcSetTexture 0x00DD #7
    ssNpcSetTexture 0x00DE #4
    ssNpcSetTexture 0x00DF #4
    ssNpcSetTexture 0x00E0 #5
    ssNpcSetTexture 0x00E1 #5
    ssNpcSetTexture 0x00E2 #6
    ssNpcSetTexture 0x00E3 #7
    ssNpcSetTexture 0x00E4 #8
    ssNpcSetTexture 0x00E5 #9
    ssNpcSetTexture 0x00E6 #10
    end
  endevent
  event 6 0x0003
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssNpcSetTexture THIS #1
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssNpcSetTexture THIS #2
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssNpcSetTexture THIS #3
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssNpcSetTexture THIS #4
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssNpcSetTexture THIS #5
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssNpcSetTexture THIS #6
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0007
    then
      ssNpcSetTexture THIS #7
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0008
    then
      ssNpcSetTexture THIS #8
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x0009
    then
      ssNpcSetTexture THIS #9
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x000A
    then
      ssNpcSetTexture THIS #10
      ssVarSet #0 0x0001
    endif
    end
  endevent
  leftover 0x00090000
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00010201
  data 0x001D 0x0000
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
    ssScriptDisable #2
    end
  endevent
  leftover 0xFE078100
endscript

script XAQUIPSREDNECKS
  flags 0x02000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x128
  event 14 0x8000
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSetRandom #0 0x0004
      ssVarInc #0
      ssDo #1
      ssVarSet #3 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlayLow 0x019D
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssXAPlayLow 0x0205
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssXAPlayLow 0x01D7
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssXAPlayLow 0x01BC
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #3 0x0000
    end
  endevent
  event 6 0x0003
    ssVarSet #4 THIS
    end
  endevent
  event 25 0x2004
    ssDo #0
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPSSPOOKS
  flags 0x02091001
  data 0x00AD 0x00AE 0x00AF 0x00B0 0x00B1 0x00B2 0x00B3 0x00B4 0x0008 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x258
  event 14 0x8900
    ssDo #0
    end
  endevent
  event 40 0x8900
    ssXAStop #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssVarSetRandom #9 0x0007
      ssVarInc #9
      ssDo #1
      ssVarSet #12 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssXAPlayLow 0x019E
    endif
    if
      cond ssVarIsEqual 0x0009 0x0002
    then
      ssXAPlayLow 0x019F
    endif
    if
      cond ssVarIsEqual 0x0009 0x0003
    then
      ssXAPlayLow 0x0161
    endif
    if
      cond ssVarIsEqual 0x0009 0x0004
    then
      ssXAPlayLow 0x018B
    endif
    if
      cond ssVarIsEqual 0x0009 0x0005
    then
      ssXAPlayLow 0x0156
    endif
    if
      cond ssVarIsEqual 0x0009 0x0006
    then
      ssXAPlayLow 0x019C
    endif
    if
      cond ssVarIsEqual 0x0009 0x0007
    then
      ssXAPlayLow 0x017C
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #12 0x0000
    end
  endevent
  event 6 0x0002
    ssVarSet #13 THIS
    end
  endevent
  event 25 0x200D
    ssDo #0
    end
  endevent
  event 40 0x00AD
    ssXAStop #0
    end
  endevent
  event 40 0x00AE
    ssXAStop #0
    end
  endevent
  leftover 0x00000000
endscript

script FINALLINES
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 0 0x0000
    if
      cond ssGabeIsNear 0x00E5 0x0014
      cond ssNpcIsDown 0x00E5 /not,and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssXAPlay #83
      ssVarSet #0 0x0001
    endif
    if
      cond ssGabeIsNear 0x00E6 0x0014
      cond ssNpcIsDown 0x00E6 /not,and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssXAPlay #83
      ssVarSet #0 0x0001
    endif
    end
  endevent
  leftover 0xFE0D0001
endscript

script MATTRESS
  flags 0x00FF0801
  data 0x00DA 0x00DC 0x00DE 0x00E0 0x00E2 0x00E3 0x00E5 0x00E6
  start 0x140
  event 1 0x0000
    ssBoxEnable #14
    end
  endevent
  event 10 0x00A4
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      if
        cond ssObjectiveIsCompleted 0x0003
        cond ssObjectiveIsCompleted 0x0004 /or
      then
        ssCmd00 #14
      endif
    endif
    ssCmd4D #12
    ssGobjEnable #28
    end
  endevent
  leftover 0x00000000
endscript

script ALAMO
  flags 0x03080C01
  data 0x00AF 0x00B0 0x00B1 0x00E5 0x00E6 0x00F3 0x00F4 0x00F5 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start 0x1CC
  event 1 0x0000
    ssNpcForcePath 0x00E5 #14
    ssNpcForcePath 0x00E6 #16
    ssNpcMakeCop 0x8203
    ssNpcDisable 0x00E4
    ssNpcEnable 0x8300
    ssBoxEnable #30
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00AF
      cond ssNpcIsDown 0x00B0 /and
      cond ssNpcIsDown 0x00B1 /and
    then
      ssNpcSetTargetNormal 0x8203
      ssNpcSetFireMode 0x8203 #1
      ssScriptEnable #5
    endif
    end
  endevent
  event 9 0x00E5
    if
      cond ssDATAIsEqual 0x000E
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssNpcStop 0x00E5
      ssVarSet #8 0x0001
    endif
    end
  endevent
  event 9 0x00E6
    if
      cond ssDATAIsEqual 0x0010
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssNpcStop 0x00E6
      ssVarSet #9 0x0001
    endif
    end
  endevent
  event 3 0x0042
    ssXAPlayGobj #126 0x00E5
    ssTimerSet #0 0x006E
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0000
    ssBoxDisable #30
    ssNpcSetTargetNormal 0x8203
    ssNpcMoveNormal 0x8203
    ssNpcSetHeadShot 0x8203 #1
    ssNpcMoveNormal 0x8300
    ssNpcSetAwareness 0x8300 #2
    ssNpcCrouch 0x8203 #0
    ssNpcRun 0x8203 #1
    ssNpcForcePath 0x00E5 #23
    ssNpcForcePath 0x00E6 #29
    ssNpcSetFireMode 0x8203 #3
    end
  endevent
  event 3 0x001E
    ssVarSet #11 0x0001
    ssTimerSet #0 0x0000
    ssNpcDisable 0x8305
    ssNpcDisable 0x00E4
    ssNpcEnable 0x8300
    if
      cond ssXAIsPlaying 0x007E
    then
      ssXAStop #0
    endif
    ssXAPlayGobj 0x0135 0x00E5
    ssBoxDisable #66
    ssBoxDisable #30
    ssNpcMoveNormal 0x8300
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetTargetNormal 0x8300
    ssNpcSetFireMode 0x8300 #3
    ssTimerSet #2 0x003C
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0002
    ssNpcSetHeadShot 0x00B0 #1
    ssNpcMoveNormal 0x8203
    ssNpcSetTargetNormal 0x8203
    ssNpcSetFireMode 0x8203 #0
    ssNpcForcePath 0x00E5 #23
    ssNpcForcePath 0x00E6 #29
    ssGobjDamage 0x00E5 #50
    ssGobjDamage 0x00E6 #50
    end
  endevent
  event 8 0x0001
    ssScriptEnable #6
    end
  endevent
  leftover 0x00000000
endscript

script SNIPERWAR
  flags 0x040B0E01
  data 0x00F3 0x00F4 0x00F3 0x00F4 0x00F5 0x00E4 0x00E5 0x00E6 0x00AF 0x00B0 0x00B1 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start events +224
  event 1 0x0000
    ssNpcEnable 0x8200
    ssNpcEnable 0x8305
    ssNpcMakeCop 0x00E4
    ssNpcMakeCop 0x00E5
    ssNpcMakeCop 0x00E6
    ssNpcStop 0x8305
    ssNpcSetFireMode 0x8305 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00E4
      cond ssNpcIsInViewCone 0x00E4 /not,and
      cond ssNpcIsActive 0x00E4 /and
    then
      ssNpcDisable 0x00E4
      if
        cond ssNpcIsDown 0x00F5 /not
        cond ssNpcIsActive 0x00F5 /not,and
      then
        ssNpcEnable 0x00F5
      endif
    endif
    if
      cond ssNpcIsDown 0x00F3
      cond ssNpcIsDown 0x00F4 /and
      cond ssNpcIsDown 0x00F5 /and
    then
      ssScriptEnable #7
      ssBoxDisable #13
      ssBoxDisable #53
    endif
    if
      cond ssNpcIsInViewCone 0x00F3 /not
      cond ssNpcIsDown 0x00F3 /and
      cond ssNpcIsActive 0x00F3 /and
    then
      ssNpcDisable 0x00F3
      if
        cond ssNpcIsDown 0x00F5 /not
        cond ssNpcIsActive 0x00F5 /not,and
      then
        ssNpcEnable 0x00F5
      endif
    endif
    if
      cond ssNpcIsInViewCone 0x00F4 /not
      cond ssNpcIsDown 0x00F4 /and
      cond ssNpcIsActive 0x00F4 /and
    then
      ssNpcDisable 0x00F4
      if
        cond ssNpcIsDown 0x00F5 /not
        cond ssNpcIsActive 0x00F5 /not,and
      then
        ssNpcEnable 0x00F5
      endif
    endif
    if
      cond ssNpcIsInViewCone 0x00F5 /not
      cond ssNpcIsDown 0x00F5 /and
      cond ssNpcIsActive 0x00F5 /and
    then
      ssNpcDisable 0x00F5
    endif
    if
      cond ssNpcTargetIsLOS 0x00F3
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssNpcSetHeadShot 0x00F3 #1
    endif
    if
      cond ssNpcTargetIsLOS 0x00F4
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssNpcSetHeadShot 0x00F4 #1
    endif
    if
      cond ssNpcTargetIsLOS 0x00F5
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssNpcSetHeadShot 0x00F5 #1
    endif
    if
      cond ssNpcTargetIsLOS 0x00F3 /not
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssNpcSetHeadShot 0x00F3 #0
    endif
    if
      cond ssNpcTargetIsLOS 0x00F4 /not
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssNpcSetHeadShot 0x00F4 #0
    endif
    if
      cond ssNpcTargetIsLOS 0x00F5 /not
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssNpcSetHeadShot 0x00F5 #0
    endif
    if
      cond ssVarIsEqual 0x000C 0x0002
      cond ssBoxIsInUse 0x0035 /and
    then
      ssVarSet #12 0x0064
      ssGobjEnable #2
    endif
    end
  endevent
  event 17 0x00E4
    ssDo #0
    end
  endevent
  event 17 0x00E5
    ssDo #0
    end
  endevent
  event 17 0x00E6
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssNpcSetTarget 0x8305 0x00D8
    ssNpcSetFireMode 0x8305 #3
    ssNpcMakeCopMean 0x8305
    ssBoxDisable #53
    ssVarSet #12 0x0064
    ssVarSet #13 0x0064
    end
  endevent
  event 33 0x0002
    ssNpcDisable 0x00E4
    ssXAPlay #22
    ssGabeTeleport #26 0x0009
    ssNpcSetTarget 0x00E5 0x00D8
    ssNpcSetTarget 0x00E6 0x00D8
    ssNpcSetHeadAimingTarget 0x00E5 0x00D8
    ssNpcSetHeadAimingTarget 0x00E6 0x00D8
    end
  endevent
  event 34 0x0002
    ssXAStop #0
    ssNpcSetTargetNormal 0x00E5
    ssNpcSetTargetNormal 0x00E6
    end
  endevent
  event 3 0x0040
    ssXAPlayGobj 0x00D7 0x00E4
    ssTimerSet #1 0x0045
    ssBoxDisable #64
    end
  endevent
  event 8 0x0001
    ssNpcMoveNormal 0x8305
    ssNpcRun 0x8305 #1
    ssNpcSetFireMode 0x8305 #3
    ssNpcSetTarget 0x00E5 0x00F6
    ssNpcSetTarget 0x00E6 0x00F7
    ssNpcForcePath 0x00E5 #2
    ssNpcForcePath 0x00E6 #3
    ssNpcForcePath 0x00E4 #2
    end
  endevent
  event 9 0x00E4
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcSetTarget 0x8200 0x00E4
      ssNpcSetHeadShot 0x8200 #1
      ssNpcSetFireMode 0x8200 #3
      ssNpcSetTargetHitProbability 0x8200 #3
      ssNpcForcePath 0x00E4 #6
    endif
    end
  endevent
  event 9 0x00E5
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcStop 0x00E5
      ssNpcSetFireMode 0x8305 #3
    endif
    if
      cond ssDATAIsEqual 0x0010
    then
      ssVarInc #12
    endif
    end
  endevent
  event 9 0x00E6
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop 0x00E6
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssVarInc #12
    endif
    end
  endevent
  event 7 0x00E4
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssNpcSetHeadShot 0x8200 #0
      ssNpcSetTargetNormal 0x8200
      ssNpcSetFireMode 0x8200 #1
      ssNpcSetTargetHitProbability 0x8200 #0
      ssNpcSetTargetNormal 0x8305
      ssNpcSetFireMode 0x8305 #1
      ssNpcMoveNormal 0x8305
      ssXAPlayGobj 0x0204 0x00E5
      ssNpcForcePath 0x00E5 #16
      ssNpcForcePath 0x00E6 #19
      ssNpcSetTarget 0x8302 0x00D8
      ssVarSet #11 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode 0x8200 #0
    end
  endevent
  event 3 0x0015
    ssNpcSetTarget 0x00F4 0x00D8
    ssNpcSetHeadShot 0x00F4 #1
    ssNpcSetFireMode 0x00F4 #3
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability 0x00F4 #3
    endif
    end
  endevent
  event 3 0x0016
    ssNpcSetTarget 0x00F4 0x00D8
    ssNpcSetHeadShot 0x00F4 #1
    ssNpcSetFireMode 0x00F4 #3
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability 0x00F4 #3
    endif
    end
  endevent
  event 3 0x0017
    ssNpcSetTarget 0x8302 0x00D8
    ssNpcSetHeadShot 0x8302 #1
    ssNpcSetFireMode 0x8302 #3
    if
      cond ssHARD 0x0000
    then
      ssNpcSetTargetHitProbability 0x8302 #3
    endif
    end
  endevent
  event 3 0x000D
    ssNpcDisable 0x8302
    ssNpcEnable 0x8308
    ssNpcSetAwareness 0x8308 #2
    ssNpcSetTarget 0x8308 0x00D8
    ssNpcSetTargetHitProbability 0x8308 #3
    ssTimerSet #3 0x0064
    end
  endevent
  event 8 0x0003
    ssScriptEnable #6
    end
  endevent
  leftover 0x0007FE09
endscript

script AMBUSHTHEAMBUSH
  flags 0x01020401
  data 0x00E2 0x00E3 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 1 +22
  event 1 0x0000
    ssOnScreenTimerStop #0
    ssGobjHide 0x00A1
    if
      cond ssNpcIsDown 0x00DC /not
      cond ssHARD 0x0000 /not,and
    then
      ssNpcSetTargetHitProbability 0x8200 #3
    endif
    if
      cond ssNpcIsDown 0x00DA /not
      cond ssHARD 0x0000 /not,and
    then
      ssNpcSetHeadShot 0x8200 #1
    endif
    ssNpcRun 0x8200 #1
    ssNpcForcePath 0x00E2 #10
    ssNpcMakeCop 0x00E2
    ssNpcSetTargetNormal 0x00E2
    ssNpcCrouch 0x00E2 #0
    ssNpcForcePath 0x00E3 #6
    ssNpcMakeCop 0x00E3
    ssNpcSetTargetNormal 0x00E3
    ssNpcCrouch 0x00E3 #0
    end
  endevent
  event 0 0x0000
    if
      cond ssGeneratorIsDead 0x0001
      cond ssNpcIsDown 0x00E3 /and
    then
      ssScriptDisable #9
    endif
    if
      cond ssGeneratorIsDead 0x0001
      cond ssNpcIsDown 0x00E3 /not,and
    then
      ssNpcFollowGabe 0x00E3 #0
      ssVarSet 0x8002 #1
      ssScriptDisable #9
    endif
    if
      cond ssGabeIsNear 0x00E2 0x0014
      cond ssGabeIsNear 0x00E3 0x0014 /and
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssVarIsEqual 0x0003 0x0001 /and
    then
      ssXAPlayGobjLow #127 0x00E2
      ssTimerSet #0 0x0032
      ssVarSet #3 0x0014
    endif
    end
  endevent
  event 3 0x001A
    ssTimerSet #0 0x0005
    ssVarSet #3 0x0014
    end
  endevent
  event 9 0x00E2
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcStop 0x00E2
      ssNpcSetAwareness 0x00E2 #2
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 9 0x00E3
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcStop 0x00E3
      ssNpcSetAwareness 0x00E3 #2
      ssVarSet #3 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcStop 0x00E3
      ssNpcSetFireMode 0x00E3 #0
    endif
    end
  endevent
  event 7 0x00E2
    ssNpcMoveNormal 0x00E3
    ssNpcForcePath 0x00E3 #14
    ssXAPlayGobjLow 0x00DE 0x00E3
    end
  endevent
  event 17 0x00E2
    ssNpcSetTarget 0x00E3 0x00D8
    ssNpcSetFireMode 0x00E3 #0
    end
  endevent
  event 17 0x00E3
    ssNpcSetTarget 0x00E2 0x00D8
    ssNpcSetFireMode 0x00E2 #0
    end
  endevent
  event 8 0x0000
    ssNpcRun 0x8200 #1
    ssNpcSetFireMode 0x8200 #3
    ssNpcForcePath 0x00E2 #19
    ssNpcForcePath 0x00E3 #10
    ssGeneratorEnable #1
    end
  endevent
  tail 0xC307
  leftover 0x0280001A
endscript

script ELCAJANEGRO
  flags 0x00FF0001
  start events +0
  event 10 0x0009
    if
      cond ssObjectiveIsEnabled 0x0003
    then
      ssCmd08 #4 0x0003
    endif
    if
      cond ssObjectiveIsEnabled 0x0004
    then
      ssCmd08 #4 0x0004
    endif
    ssScriptDisable #10
    end
  endevent
  leftover 0x00000000
endscript

script THREEAMIGOS
  flags 0x07051001
  data 0x00E2 0x00E3 0x00B2 0x00B3 0x00B4 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0
  start event 9 +15
  event 1 0x0000
    ssNpcDisable 0x8302
    ssNpcEnable 0x8200
    ssNpcSetFireMode 0x00E3 #1
    ssBoxDisable #12
    ssNpcStop 0x00E3
    ssNpcStop 0x00E2
    ssNpcSetHeadAimingTarget 0x00E2 0x00E3
    ssNpcSetFireMode 0x00E2 #1
    ssNpcStop 0x00E3
    ssNpcSetHeadAimingTarget 0x00E3 0x00E2
    ssNpcSetFireMode 0x00E3 #1
    ssBoxDisable #12
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x00E2 0x0028
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet #5 0x0001
      ssXAPlayGobj #61 0x00E2
    endif
    if
      cond ssGabeIsNear 0x00E2 0x0014
      cond ssVarIsEqual 0x0005 0x0001 /and
    then
      if
        cond ssXAIsPlaying 0x003D
      then
        ssXAStop #0
      endif
      ssBoxEnable #55
      ssBoxEnable #56
      ssNpcSetHeadAimingTarget 0x00E2 0x00D8
      ssNpcSetHeadAimingTarget 0x00E3 0x00D8
      ssVarSet #5 0x0002
      ssGobjShow 0x00A1
      ssXAPlayGobj 0x008A 0x00E2
      ssTimerSet #6 0x00C8
    endif
    if
      cond ssGabeIsCrouching 0x0000
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0002 /and
    then
      ssVarSet #6 0x0001
    endif
    if
      cond ssGabeIsCrouching 0x0000 /not
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0002 /and
    then
      ssVarSet #6 0x0000
    endif
    if
      cond ssGabeIsWalking 0x0000
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssVarIsEqual 0x0005 0x0002 /and
    then
      ssVarSet #6 0x0000
    endif
    if
      cond ssBoxIsInUse 0x0022 /not
      cond ssVarIsEqual 0x000F 0x0001 /and
    then
      ssDo #10
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssVarIsEqual 0x0006 0x0001 /or
    then
      if
        cond ssVarIsEqual 0x000F 0x0001
      then
        ssDo #0
      endif
    endif
    if
      cond ssVarIsEqual 0x0005 0x0003
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssVarIsEqual 0x0006 0x0001 /or
    then
      if
        cond ssVarIsEqual 0x000F 0x0001
      then
        ssDo #0
      endif
    endif
    end
  endevent
  event 5 0x008A
    ssVarSet #15 0x0001
    ssBoxEnable #34
    end
  endevent
  event 40 0x00E2
    ssNpcSetTarget 0x00E3 0x00D8
    ssNpcSetFireMode 0x00E3 #0
    ssScriptDisable #11
    end
  endevent
  event 40 0x00E3
    ssNpcSetTarget 0x00E2 0x00D8
    ssNpcSetFireMode 0x00E2 #0
    ssScriptDisable #11
    end
  endevent
  event 8 0x0006
    ssVarSet #13 0x0001
    ssDo #0
    end
  endevent
  event 3 0x0037
    ssVarSet #13 0x0001
    ssDo #0
    end
  endevent
  event 3 0x0038
    ssVarSet #13 0x0001
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssGabeIsCrouching 0x0000 /not
      cond ssVarIsEqual 0x000D 0x0001 /and
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssDo #10
    endif
    if
      cond ssGabeIsCrouching 0x0000
      cond ssVarIsEqual 0x0005 0x0002 /and
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #5 0x0003
      ssTimerSet #0 0x0000
      ssDo #1
      ssNpcMoveNormal 0x00E2
      ssNpcMakeCop 0x00E2
      ssNpcMoveNormal 0x00E3
      ssNpcMakeCop 0x00E3
      ssNpcWalk 0x00E2 #1
      ssNpcForcePath 0x00E2 #1
      ssNpcSetHeadAimingTarget 0x00E2 0x00D8
      ssNpcSetHeadAimingTarget 0x00E3 0x00D8
    endif
    end
  endevent
  event 11 0x000A
    ssXAStop #0
    ssVarSet #5 0x0064
    ssVarSet #6 0x0064
    ssVarSet #7 0x0064
    ssVarSet #8 0x0064
    ssVarSet #9 0x0064
    ssNpcMoveNormal 0x00E2
    ssNpcSetAwareness 0x00E2 #2
    ssNpcSetHeadShot 0x00E2 #1
    ssNpcSetTarget 0x00E2 0x00D8
    ssNpcSetTargetHitProbability 0x00E2 #3
    ssNpcSetFireMode 0x00E2 #3
    ssNpcMoveNormal 0x00E3
    ssNpcSetAwareness 0x00E3 #2
    ssNpcSetHeadShot 0x00E3 #1
    ssNpcSetTarget 0x00E3 0x00D8
    ssNpcSetTargetHitProbability 0x00E3 #3
    ssNpcSetFireMode 0x00E3 #3
    end
  endevent
  event 5 0x004A
    ssVarSet #10 0x0002
    ssDo #1
    end
  endevent
  event 5 0x005D
    ssNpcSetFireMode 0x8200 #1
    ssCheckpoint #0
    ssScriptDisable #11
    end
  endevent
  event 5 0x0043
    ssOnScreenTimerStop #0
    ssNpcSetFireMode 0x8200 #1
    ssCheckpoint #0
    ssScriptDisable #11
    end
  endevent
  event 5 0x0036
    ssScriptEnable #9
    ssNpcSetFireMode 0x8200 #1
    ssCheckpoint #0
    ssScriptDisable #11
    end
  endevent
  event 11 0x0001
    ssVarSet #13 0x0001
    ssVarSet #8 0x0001
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssXAPlayGobj #74 0x00E2
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
      cond ssNpcIsDown 0x00DE /and
      cond ssNpcIsDown 0x00E0 /and
    then
      ssXAPlayGobj #93 0x00E2
      ssGobjHide 0x00A1
      ssVarSet #15 0x0000
      ssBoxDisable #34
      ssVarSet #5 0x0004
      ssVarSet #7 0x0001
      ssVarSet #13 0x0000
      ssBoxDisable #55
      ssBoxDisable #56
      ssNpcStop 0x00E2
      ssNpcStop 0x00E3
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
      cond ssNpcIsDown 0x00DE /not,and
      cond ssNpcIsDown 0x00E0 /not,and
    then
      ssXAPlayGobj #54 0x00E2
      ssGobjHide 0x00A1
      ssVarSet #5 0x0004
      ssVarSet #7 0x0001
      ssVarSet #13 0x0000
      ssTimerSet #4 0x0064
      ssBoxDisable #55
      ssBoxDisable #56
      ssNpcStop 0x00E2
      ssNpcStop 0x00E3
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
      cond ssVarIsEqual 0x8001 0x0001 /and
    then
      ssXAPlayGobj #67 0x00E2
      ssGobjHide 0x00A1
      ssVarSet #5 0x0004
      ssVarSet #7 0x0001
      ssVarSet #13 0x0000
      ssTimerSet #4 0x0064
      ssBoxDisable #55
      ssBoxDisable #56
      ssNpcStop 0x00E2
      ssNpcStop 0x00E3
      ssGobjShow #57
      ssBoxEnable #80
    endif
    end
  endevent
  event 8 0x0005
    ssScriptEnable #9
    end
  endevent
  leftover 0x8D000008
endscript

script SAVINGAGENTRYAN
  flags 0x05030401
  data 0x00B2 0x00B3 0x00B4 0x0000
  timers 0 0 0 0 0
  start event 3 +19
  event 1 0x0000
    ssNpcEnable 0x00EB
    ssNpcSurrender 0x00EB #1
    ssNpcSetAwareness 0x00EB #0
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssBoxIsInUse 0x002B /not,and
    then
      ssVarSet #3 0x0001
      ssTimerSet #3 0x0028
    endif
    end
  endevent
  event 8 0x0003
    if
      cond ssBoxIsInUse 0x002B /not
    then
      ssGobjEnable 0x00E8
    endif
    if
      cond ssBoxIsInUse 0x002B
    then
      ssXAStop #0
      ssNpcDisable 0x00EC
      ssCheckpoint #0
      ssScriptDisable #12
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssVarIsEqual 0x8001 0x0000
    then
      ssNpcSetHeadShot 0x00EB #1
      ssNpcSetTargetHitProbability 0x00EB #3
      ssNpcSetFireMode 0x00EB #3
    endif
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssNpcSetTargetHitProbability 0x00EB #3
      ssNpcSetFireMode 0x00EB #3
    endif
    end
  endevent
  event 3 0x001D
    ssXAPlay #104
    ssGobjRadarBlink 0x00EB #1
    ssBoxDisable #29
    end
  endevent
  event 10 0x00FA
    ssGobjEnable 0x00E7
    end
  endevent
  event 33 0x00E7
    ssNpcMoveNormal 0x00EB
    ssGabeTeleport #42 0x0003
    ssNpcSurrender 0x00EB #0
    ssNpcForcePath 0x00EB #1
    end
  endevent
  event 9 0x00EB
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcCrouch 0x00EB #1
      ssNpcStop 0x00EB
      ssGobjShow 0x0102
      ssGobjHide 0x0100
      ssTimerSet #0 0x0014
      ssTimerSet #4 0x0005
    endif
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcFollowGabe 0x00EB #8
    endif
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcFollowGabe 0x00EB #4
    endif
    end
  endevent
  event 8 0x0004
    ssNpcChangeWeapon 0x00EB #3
    ssCmd4B #0
    end
  endevent
  event 16 0x0000
    ssNpcChangeWeapon 0x00EB #3
    end
  endevent
  event 8 0x0000
    ssNpcCrouch 0x00EB #0
    ssNpcMoveNormal 0x00EB
    ssNpcForcePath 0x00EB #4
    end
  endevent
  event 34 0x00E7
    ssNpcMoveNormal 0x00EB
    ssNpcRun 0x00EB #1
    ssNpcEnable 0x8300
    ssNpcSetAwareness 0x00EB #2
    ssNpcSetFireMode 0x8300 #2
    ssNpcSetTargetHitProbability 0x8300 #3
    ssNpcForcePath 0x00B2 #7
    ssNpcForcePath 0x00B3 #6
    ssNpcForcePath 0x00B4 #11
    ssNpcFollowGabe 0x00EB #8
    ssTimerSet #2 0x003C
    if
      cond ssObjectiveIsEnabled 0x0005
    then
      ssCmd08 #4 0x0005
    endif
    if
      cond ssObjectiveIsEnabled 0x0006
    then
      ssCmd08 #4 0x0006
    endif
    end
  endevent
  event 3 0x002B
    if
      cond ssNpcIsAlive 0x8300 /any
    then
      ssGobjDamage 0x00EB 0x03E8
    else
      ssVarSet #3 0x0001
      ssNpcDisable 0x00EB
      ssScriptEnable #11
    endif
    end
  endevent
  event 33 0x00E8
    ssNpcDisable 0x00EB
    ssNpcEnable 0x00EC
    ssGabeTeleport #41 0x0003
    ssNpcSetHeadAimingTarget 0x00EC 0x00D8
    ssNpcStop 0x00EC
    ssXAPlay #75
    ssTimerSet #1 0x00B4
    end
  endevent
  event 8 0x0001
    ssNpcMoveNormal 0x00EC
    ssNpcSetTargetNormal 0x00EC
    ssNpcForcePath 0x00EC #10
    end
  endevent
  event 34 0x00E8
    ssXAStop #0
    ssNpcDisable 0x00EC
    ssCheckpoint #0
    ssScriptDisable #12
    end
  endevent
  event 40 0x00EB
    ssXAPlay 0x01ED
    ssCmd1E #2 0x0002
    end
  endevent
  tail 0x0003
  leftover 0x00EB3340
endscript

script TAKEOUTTHEHOSTAGE
  flags 0x03050B01
  data 0x00DC 0x00AB 0x00AC 0x00AB 0x00AC 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start event 12 +33
  event 1 0x0000
    ssNpcDisable NPCS
    ssNpcEnable 0x8300
    ssNpcSetFireMode 0x8300 #1
    ssNpcStop 0x8300
    ssNpcMoveNormal 0x00AC
    ssNpcSurrender 0x00DC #1
    ssTimerSet #0 0x0050
    ssNpcBeating 0x00AB
    ssGobjMessage 0x00F2 #16
    ssXAPlayGobj 0x0083 0x00AB
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00AB
      cond ssNpcIsDown 0x00AC /and
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssGabeIsNear 0x00DC 0x0008 /and
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      if
        cond ssNpcIsActive 0x00DC
      then
        ssGobjEnable #58
        ssVarSet #5 0x0001
      endif
    endif
    if
      cond ssNpcIsDown 0x00AB
      cond ssNpcIsDown 0x00AC /and
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssTimerSet #0 0x0000
      ssTimerSet #1 0x0000
      ssNpcBeating 0x00AB
      ssNpcBeating 0x00AC
      ssVarSet #7 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssNpcBeating 0x00AB
    ssTimerSet #0 0x003C
    ssTimerSet #1 0x0014
    end
  endevent
  event 8 0x0001
    ssGobjDamage 0x00DC #25
    end
  endevent
  event 7 0x00DC
    ssVarSet #6 0x0001
    end
  endevent
  event 40 0x00AB
    ssXAStop #0
    ssDo #0
    end
  endevent
  event 40 0x00AC
    ssXAStop #0
    ssDo #0
    end
  endevent
  event 25 0x00AB
    ssDo #0
    end
  endevent
  event 25 0x00AC
    ssDo #0
    end
  endevent
  event 22 0x00D8
    ssDo #0
    end
  endevent
  event 40 0x00DC
    ssDo #1
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0001
      ssGobjMessage 0x00F2 #17
      ssNpcSetAwareness 0x8203 #2
      ssNpcMoveNormal 0x8203
      ssNpcSetTargetNormal 0x8203
      ssNpcSetTargetHitProbability 0x8203 #0
      ssNpcSetFireMode 0x8203 #0
      ssNpcSetHeadShot 0x8203 #0
      ssNpcMoveNormal 0x8203
      ssTimerSet #0 0x0000
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssVarSet #10 0x0001
      ssTimerSet #0 0x0000
      ssTimerSet #1 0x0000
      if
        cond ssNpcIsDown 0x00DC /not
      then
        ssGobjMessage 0x00F2 #17
        ssNpcSetTargetHitProbability 0x8203 #3
        ssNpcSetAwareness 0x8203 #2
        ssNpcMoveNormal 0x8203
        ssNpcSetTarget 0x8203 0x00DC
        ssNpcSetHeadShot 0x8203 #1
        ssNpcSetFireMode 0x8203 #3
        if
          cond ssXAIsPlaying 0x0083
        then
          ssXAStop #0
          ssXAPlayGobj 0x0109 0x00AB
        endif
      endif
    endif
    end
  endevent
  event 33 0x003A
    ssNpcDisable 0x00DC
    ssVarSet 0x8006 #1
    ssGabeTeleport #62 0x0014
    ssNpcEnable 0x00DD
    ssNpcStop 0x00DD
    ssNpcCrouch 0x00DD #1
    ssXAPlay #12
    end
  endevent
  event 34 0x003A
    ssXAStop #0
    ssCmd08 #0 0x0001
    ssCmd08 #1 0x0000
    ssCheckpoint #0
    end
  endevent
  event 40 0x00AB
    if
      cond ssXAIsPlaying 0x0083
    then
      ssXAStop #0
    endif
    if
      cond ssXAIsPlaying 0x0109
    then
      ssXAStop #0
    endif
    end
  endevent
  leftover 0x00000000
endscript

script BUGTHEGENERAL
  flags 0x09000401
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 5
  event 1 0x0000
    ssGobjMessage 0x00F2 #16
    ssGobjShow 0x00A0
    ssBoxEnable #9
    ssBoxEnable #31
    ssNpcWalk #63 0x0001
    ssNpcMoveNormal #63
    ssNpcForcePath #63 0x0003
    ssNpcMoveNormal #8
    ssGobjHide #63
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssNpcDisable #7
      ssNpcEnable #8
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0007 /not
      cond ssGabeIsNear 0x003F 0x0008 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssDo #6
      ssVarSet #1 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0008
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssDo #6
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 3 0x001F
    ssGobjHide #63
    end
  endevent
  event 4 0x001F
    ssGobjShow #63
    end
  endevent
  event 17 0x003F
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x0009
    ssGobjHide 0x00A0
    end
  endevent
  event 22 0x00D8
    ssDo #6
    end
  endevent
  event 22 0x0008
    ssDo #6
    end
  endevent
  event 9 0x003F
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop #63
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssNpcRadio #63 0x0002
    ssNpcCrouch #63 0x0001
    ssVarSet #2 0x0001
    ssXAPlayGobjLow #101 0x003F
    ssTimerSet #0 0x0104
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #7
    endif
    end
  endevent
  event 8 0x0000
    ssBoxDisable #7
    ssNpcRadio #63 0x0000
    ssNpcCrouch #63 0x0000
    ssVarSet #2 0x0000
    ssTimerSet #5 0x0064
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssBoxEnable #8
    endif
    end
  endevent
  event 8 0x0005
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssDo #2
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssGobjEnable #14
    else
      ssNpcRadio #63 0x0002
      ssNpcCrouch #63 0x0001
      ssVarSet #2 0x0001
      ssXAPlayGobjLow #53 0x003F
      ssTimerSet #1 0x0104
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #7
    endif
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssGobjEnable #14
    else
      ssNpcRadio #63 0x0002
      ssNpcCrouch #63 0x0001
      ssVarSet #2 0x0001
      ssXAPlayGobjLow #47 0x003F
      ssTimerSet #1 0x0104
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #7
    endif
    end
  endevent
  event 8 0x0001
    ssBoxDisable #7
    ssNpcRadio #63 0x0000
    ssNpcCrouch #63 0x0000
    ssVarSet #2 0x0000
    ssTimerSet #6 0x0064
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssBoxEnable #8
      if
        cond ssHARD 0x0000 /not
      then
        ssTimerSet #5 0x0064
      endif
    endif
    end
  endevent
  event 8 0x0006
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssDo #4
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssDo #3
    endif
    end
  endevent
  event 11 0x0003
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssGobjEnable #14
    else
      ssNpcRadio #63 0x0002
      ssNpcCrouch #63 0x0001
      ssVarSet #2 0x0001
      ssXAPlayGobjLow #79 0x003F
      ssTimerSet #8 0x0064
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #7
    endif
    if
      cond ssHARD 0x0000
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssGobjEnable #14
    endif
    end
  endevent
  event 11 0x0004
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssGobjEnable #14
    else
      ssNpcRadio #63 0x0002
      ssNpcCrouch #63 0x0001
      ssVarSet #2 0x0001
      ssXAPlayGobjLow #47 0x003F
      ssTimerSet #2 0x0104
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #7
    endif
    end
  endevent
  event 8 0x0002
    ssBoxDisable #7
    ssNpcRadio #63 0x0000
    ssNpcCrouch #63 0x0000
    ssVarSet #2 0x0000
    ssNpcSetTargetNormal #63
    ssTimerSet #7 0x0064
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssBoxEnable #8
      if
        cond ssHARD 0x0000 /not
      then
        ssTimerSet #5 0x0064
      endif
    endif
    end
  endevent
  event 8 0x0007
    ssDo #5
    end
  endevent
  event 11 0x0005
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssGobjEnable #14
    else
      ssNpcRadio #63 0x0002
      ssNpcCrouch #63 0x0001
      ssVarSet #2 0x0001
      ssXAPlayGobjLow #79 0x003F
      ssTimerSet #8 0x0096
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssBoxEnable #7
    endif
    if
      cond ssHARD 0x0000
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssGobjEnable #14
    endif
    end
  endevent
  event 8 0x0008
    ssGobjEnable #15
    ssBoxDisable #7
    end
  endevent
  event 25 0x003F
    ssDo #6
    end
  endevent
  event 3 0x0041
    ssBoxDisable #65
    ssDo #6
    end
  endevent
  event 11 0x0006
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0001
      ssVarSet #0 0x0000
      ssGobjMessage 0x00F2 #17
      ssXAStop #0
      ssTimerSet #0 0x0000
      ssTimerSet #1 0x0000
      ssTimerSet #2 0x0000
      ssTimerSet #8 0x0000
      ssTimerSet #4 0x0000
      ssTimerSet #3 0x0005
      ssTimerSet #5 0x0000
      ssTimerSet #6 0x0000
      ssTimerSet #7 0x0000
      ssBoxDisable #7
      ssNpcMoveNormal #63
      ssNpcSetAwareness #63 0x0002
      ssNpcRadio #63 0x0000
      ssNpcCrouch #63 0x0000
      ssNpcRun #63 0x0001
      ssNpcSetTarget #63 0x00D8
      ssNpcSetHeadShot #63 0x0001
    endif
    end
  endevent
  event 8 0x0003
    ssCmd08 #2 0x0002
    end
  endevent
  event 33 0x000E
    ssGobjShow #63
    ssNpcSetAwareness #63 0x0000
    ssVarSet #3 0x0001
    ssNpcRadio #63 0x0001
    ssNpcCrouch #63 0x0001
    ssXAPlayGobj #79 0x003F
    ssTimerSet #4 0x00A0
    end
  endevent
  event 33 0x000F
    ssNpcSetAwareness #63 0x0000
    ssVarSet #3 0x0001
    ssTimerSet #4 0x00A0
    ssGobjShow #63
    end
  endevent
  event 8 0x0004
    ssNpcMoveNormal #63
    ssNpcRadio #63 0x0000
    ssNpcCrouch #63 0x0000
    ssNpcRun #63 0x0001
    ssNpcForcePath #63 0x000B
    end
  endevent
  event 34 0x000E
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssCmd08 #2 0x0002
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssDo #7
    endif
    ssNpcDisable #63
    end
  endevent
  event 34 0x000F
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssCmd08 #2 0x0002
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssDo #7
    endif
    ssNpcDisable #63
    end
  endevent
  event 10 0x000C
    ssVarSet #0 0x0001
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssDo #6
    endif
    ssBoxEnable #59
    ssBoxEnable #61
    ssBoxDisable #58
    ssBoxDisable #31
    ssBoxDisable #2
    ssBoxDisable #5
    end
  endevent
  event 3 0x003B
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssDo #7
    endif
    end
  endevent
  event 3 0x003D
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssDo #7
    endif
    end
  endevent
  event 11 0x0007
    ssGobjMessage 0x00F2 #17
    ssBoxDisable #59
    ssBoxDisable #60
    ssBoxDisable #61
    ssNpcDisable #63
    ssVarSet 0x8003 #1
    ssNpcDisable #8
    ssCmd08 #4 0x0002
    if
      cond ssBoxIsInUse 0x0006
    then
      ssGabeTeleport 0x00B7 #0
    endif
    ssXARadio #39 0x0000
    ssScriptEnable #12
    ssVarSet 0x8005 #2
    ssScriptDisable #14
    end
  endevent
  event 5 0x0027
    ssCmd08 #4 0x0002
    end
  endevent
  tail 0xFF00
  leftover 0x0008C805
endscript

script GENERALMOVIE
  flags 0x03FF0401
  data 0x003F 0x0048 0x00A2 0x0101
  timers 0 0 0
  start event 5
  event 3 0x0019
    ssGobjMessage #0 0x0012
    ssScriptEnable #2
    ssBoxDisable #25
    ssNpcSetAwareness #63 0x0000
    ssVarSet 0x8004 #1
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssGobjEnable #65
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssGobjEnable #64
    endif
    end
  endevent
  event 33 0x0040
    ssBoxDisable #0
    ssNpcEnable 0x8200
    ssNpcStop 0x8200
    ssNpcActivateImmediate #29
    ssNpcRadio #29 0x0002
    ssModelOp #4 0x001D
    ssXAPlay #77
    ssTimerSet #0 0x01EA
    end
  endevent
  event 5 0x004D
    ssXAPlay #24
    end
  endevent
  event 5 0x0018
    ssXAPlay #25
    end
  endevent
  event 33 0x0041
    ssNpcEnable 0x8200
    ssNpcStop 0x8200
    ssNpcActivateImmediate #29
    ssNpcRadio #29 0x0002
    ssModelOp #4 0x001D
    ssXAPlay #24
    ssTimerSet #0 0x013E
    end
  endevent
  event 34 0x0040
    ssNpcDisable #72
    ssNpcDisable #29
    ssModelOp #5 0x001D
    ssScriptEnable #14
    ssGabeTeleport 0x00B6 #0
    ssCmd1E #0 0x0001
    ssCmd08 #0 0x0002
    ssCheckpoint #0
    ssScriptDisable #15
    ssXAStop #0
    end
  endevent
  event 34 0x0041
    ssNpcDisable #72
    ssNpcDisable #29
    ssModelOp #5 0x001D
    ssScriptEnable #14
    ssGabeTeleport 0x00B6 #0
    ssCmd1E #0 0x0001
    ssCmd08 #0 0x0002
    ssCheckpoint #0
    ssScriptDisable #15
    ssXAStop #0
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal #72
    ssNpcRun #72 0x0001
    ssNpcForcePath #72 0x0003
    ssTimerSet #2 0x0064
    end
  endevent
  leftover 0x00000000
endscript

script DOUBLEHOSTAGES
  flags 0x09040B01
  data 0x00DE 0x00E0 0x00AD 0x00AE 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 5 +89
  event 1 0x0000
    ssNpcDisable 0x00B5
    ssNpcDisable #7
    ssNpcEnable 0x8400
    ssNpcStop 0x8400
    ssNpcSurrender 0x00DE #1
    ssNpcSurrender 0x00E0 #1
    ssGobjMessage 0x00F2 #16
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssXAPlayGobjLow #69 0x00AE
      ssVarSet #6 0x0001
    endif
    ssNpcSetAwareness 0x00AD #2
    ssNpcSetHeadAimingTarget 0x00AD 0x00E0
    ssNpcSetTarget 0x00AD 0x00E0
    ssNpcSetHeadShot 0x00AD #1
    ssNpcSetTargetHitProbability 0x00AD #3
    ssNpcSetFireMode 0x00AD #1
    ssNpcSetAwareness 0x00AE #2
    ssNpcSetHeadAimingTarget 0x00AE 0x00DE
    ssNpcSetTarget 0x00AE 0x00DE
    ssNpcSetHeadShot 0x00AE #1
    ssNpcSetTargetHitProbability 0x00AE #3
    ssNpcSetFireMode 0x00AE #1
    end
  endevent
  event 16 0x0000
    ssTimerSet #8 0x001E
    end
  endevent
  event 8 0x0008
    ssXAPlayGobj #69 0x00AE
    end
  endevent
  event 5 0x0045
    if
      cond ssHARD 0x0000 /not
    then
      ssTimerSet #7 0x0064
    endif
    if
      cond ssHARD 0x0000
    then
      ssTimerSet #7 0x0028
    endif
    end
  endevent
  event 8 0x0007
    ssNpcSetFireMode 0x00AD #3
    ssNpcSetFireMode 0x00AE #3
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssScriptDisable #16
    endif
    if
      cond ssGabeIsNear 0x00AE 0x0018
    then
      if
        cond ssVarIsEqual 0x0005 0x0000
      then
        ssVarSet #5 0x0001
        ssDo #0
      endif
    endif
    if
      cond ssGabeIsNear 0x00DE 0x0008
      cond ssNpcIsDown 0x00AD /and
      cond ssNpcIsDown 0x00AE /and
      cond ssNpcIsDown 0x00DE /not,and
    then
      if
        cond ssVarIsEqual 0x0004 0x0000
      then
        ssDo #4
      endif
    endif
    if
      cond ssGabeIsNear 0x00E0 0x0008
      cond ssNpcIsDown 0x00AD /and
      cond ssNpcIsDown 0x00AE /and
      cond ssNpcIsDown 0x00E0 /not,and
    then
      if
        cond ssVarIsEqual 0x0004 0x0000
      then
        ssDo #4
      endif
    endif
    if
      cond ssNpcIsDown 0x00AD
      cond ssNpcIsDown 0x00AE /and
      cond ssVarIsEqual 0x000A 0x0000 /and
    then
      ssTimerSet #6 0x0028
      ssVarSet #10 0x0001
    endif
    if
      cond ssNpcIsDead 0x8400 /all
    then
      ssScriptDisable #16
    endif
    if
      cond ssNpcIsDown 0x00DE
      cond ssNpcIsDown 0x00E0 /and
    then
      ssNpcSetFireMode 0x00AD #0
      ssNpcSetHeadShot 0x00AD #0
      ssNpcSetTargetHitProbability 0x00AD #0
      ssNpcSetTarget 0x00AD 0x00D8
      ssNpcSetFireMode 0x00AE #0
      ssNpcSetHeadShot 0x00AE #0
      ssNpcSetTargetHitProbability 0x00AE #0
      ssNpcSetTarget 0x00AE 0x00D8
      ssVarSet #8 0x0001
    endif
    if
      cond ssNpcIsDown 0x00AD
      cond ssNpcIsDown 0x00DE /and
    then
      ssNpcSetTarget 0x00AE 0x00E0
    endif
    if
      cond ssNpcIsDown 0x00AE
      cond ssNpcIsDown 0x00E0 /and
    then
      ssNpcSetTarget 0x00AE 0x00DE
    endif
    end
  endevent
  event 3 0x0010
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssNpcEnable 0x8400
      ssBoxEnable #15
      ssBoxDisable #16
    else
      ssVarSet #9 0x0001
      ssBoxEnable #15
      ssBoxDisable #16
    endif
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssBoxEnable #16
    ssNpcDisable 0x8400
    ssNpcEnable #7
    ssGobjMessage 0x00F2 #16
    end
  endevent
  event 40 0x00AD
    if
      cond ssXAIsPlaying 0x0134
    then
      ssXAStop #0
    endif
    end
  endevent
  event 31 0x00AE
    ssDo #0
    end
  endevent
  event 31 0x00AD
    ssDo #0
    end
  endevent
  event 40 0x00DE
    ssDo #0
    end
  endevent
  event 40 0x00E0
    ssDo #0
    end
  endevent
  event 22 0x00D8
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      if
        cond ssXAIsPlaying 0x0045
      then
        ssXAStop #0
        if
          cond ssNpcIsDown 0x00AD /not
        then
          ssXAPlayGobjLow 0x0134 0x00AD
        endif
      endif
      ssGobjMessage 0x00F2 #17
      ssNpcSurrender 0x00DE #0
      ssNpcMoveNormal 0x00DE
      ssNpcRun 0x00DE #1
      ssNpcDestinationPoint 0x00DE #5
      ssNpcSurrender 0x00E0 #0
      ssNpcMoveNormal 0x00E0
      ssNpcRun 0x00E0 #1
      ssNpcDestinationPoint 0x00E0 #5
      ssNpcMakeCop 0x00E0
      ssNpcMakeCop 0x00DE
      ssNpcSetAwareness 0x00AD #2
      ssNpcSetAwareness 0x00AE #2
      ssNpcMoveNormal 0x00AD
      ssNpcMoveNormal 0x00AE
      ssNpcSetTarget 0x00AD 0x00DE
      ssNpcSetTarget 0x00AE 0x00E0
      ssNpcSetTargetHitProbability 0x00AD #3
      ssNpcSetTargetHitProbability 0x00AE #3
      ssNpcSetFireMode 0x00AD #3
      ssNpcSetFireMode 0x00AE #3
      ssNpcSetHeadShot 0x00AD #1
      ssNpcSetHeadShot 0x00AE #1
      ssVarSet #8 0x0001
    endif
    end
  endevent
  event 11 0x0004
    ssVarSet #4 0x0001
    ssGobjEnable #10
    end
  endevent
  event 33 0x000A
    ssGabeTeleport 0x00D9 #24
    ssNpcCrouch 0x00E0 #0
    if
      cond ssNpcIsDown 0x00DE
      cond ssNpcIsDown 0x00E0 /not,and
    then
      ssXAPlayGobj #17 0x00FB
    endif
    if
      cond ssNpcIsDown 0x00E0
      cond ssNpcIsDown 0x00DE /not,and
    then
      ssXAPlayGobj #17 0x00FB
    endif
    if
      cond ssNpcIsDown 0x00E0 /not
      cond ssNpcIsDown 0x00DE /not,and
    then
      ssXAPlayGobj #4 0x00FB
    endif
    end
  endevent
  event 34 0x000A
    ssXAStop #0
    ssCmd08 #0 0x0006
    ssCmd08 #1 0x0005
    if
      cond ssNpcIsDown 0x00E0 /not
      cond ssNpcIsDown 0x00DE /not,and
    then
      ssCmd08 #1 0x0003
      ssCmd08 #0 0x0004
    endif
    ssScriptDisable #16
    end
  endevent
  event 9 0x00DE
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcCrouch 0x00DE #1
      ssNpcSetHeadAimingTarget 0x00DE 0x00D8
    endif
    end
  endevent
  event 9 0x00E0
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcCrouch 0x00E0 #1
      ssNpcSetHeadAimingTarget 0x00E0 0x00D8
    endif
    end
  endevent
  tail 0x8400
  leftover 0x00018004
endscript

script ACTIVATION
  flags 0x05171F01
  data 0x00A5 0x00A6 0x00DA 0x00DA 0x00A6 0x00A9 0x00AA 0x00DC 0x00AB 0x00AC 0x003F 0x0048 0x00A2 0x0101 0x00DE 0x00E0 0x00AD 0x00AE 0x00E2 0x00E3 0x00B2 0x00B3 0x00B4 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  start event 44
  event 1 0x0000
    ssGobjMessage 0x00F2 #17
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x003E
    then
      ssCmd4B #39
    endif
    if
      cond ssBoxIsInUse 0x0020
    then
      ssCmd4C #5 0x00F0
    endif
    if
      cond ssBoxIsInUse 0x0021
    then
      ssCmd4C #5 0x00F1
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsInViewCone 0x00DA
      cond ssVarIsEqual 0x0017 0x0000 /and
    then
      ssVarSet #23 0x0001
      ssNpcDestinationPoint 0x00DA #4
      ssNpcSetTarget 0x00A6 0x00DA
      ssNpcSetHeadShot 0x00A6 #1
      ssNpcSetTargetHitProbability 0x00A6 #3
    endif
    if
      cond ssNpcIsDown 0x00A5
      cond ssNpcIsDown 0x00A6 /and
    then
      ssNpcSetFireMode 0x00DA #1
    endif
    if
      cond ssGabeIsNear 0x00B5 0x000A
      cond ssVarIsEqual 0x001B 0x0000 /and
    then
      ssNpcSetMissFire 0x00B5 #0
      ssNpcSetFireMode 0x00B5 #0
      ssVarSet #27 0x0001
    endif
    end
  endevent
  event 3 0x0031
    ssBoxDisable #69
    ssGobjSetActivationDist 0x00B5
    ssNpcEnable 0x00B5
    ssNpcSetMissFire 0x00B5 #1
    ssNpcSetFireMode 0x00B5 #3
    ssNpcSetAwareness 0x00B5 #2
    ssNpcSetTarget 0x00B5 0x00D8
    end
  endevent
  event 3 0x003E
    ssCmd4B #39
    end
  endevent
  event 4 0x003E
    ssCmd4D #39
    end
  endevent
  event 3 0x0020
    ssCmd4C #5 0x00F0
    end
  endevent
  event 4 0x0020
    ssCmd4D #5
    end
  endevent
  event 3 0x0021
    ssCmd4C #5 0x00F1
    end
  endevent
  event 4 0x0021
    ssCmd4D #5
    end
  endevent
  event 3 0x0012
    ssNpcEnable 0x8300
    ssNpcSetAwareness 0x8300 #2
    ssBoxDisable #18
    ssNpcRun 0x8300 #1
    ssXAPlayGobj 0x018A 0x00DA
    ssNpcDestinationPoint 0x00DA #2
    end
  endevent
  event 40 0x00DA
    ssNpcSetTargetNormal 0x00A6
    ssNpcSetHeadShot 0x00A6 #0
    ssNpcSetTargetHitProbability 0x00A6 #0
    if
      cond ssXAIsPlaying 0x018A
    then
      ssXAStop #0
    endif
    end
  endevent
  event 3 0x0036
    ssNpcEnable 0x00A7
    ssNpcSetAwareness 0x00A7 #0
    ssNpcStop 0x00A7
    ssNpcEnable 0x00DB
    ssNpcSetAwareness 0x00DB #0
    ssNpcStop 0x00DB
    end
  endevent
  event 3 0x002D
    ssNpcSetAwareness 0x00DB #2
    ssNpcSetTarget 0x00DB 0x00A7
    ssNpcSetFireMode 0x00DB #3
    ssNpcSetTargetHitProbability 0x00DB #3
    ssNpcSetHeadShot 0x00DB #1
    ssNpcSetAwareness 0x00A7 #2
    ssNpcSetMissFire 0x00A7 #1
    ssNpcSetTarget 0x00A7 0x00DB
    ssNpcEnable 0x00A8
    ssNpcStop 0x00A8
    ssNpcThrowGrenade 0x00A8 #16
    ssTimerSet #3 0x003C
    end
  endevent
  event 8 0x0003
    ssNpcChangeWeapon 0x00A8 #6
    ssNpcSetAwareness 0x00A8 #2
    end
  endevent
  event 40 0x00A7
    ssNpcSetAwareness 0x00DB #3
    ssNpcSetTargetNormal 0x00DB
    ssNpcSetHeadShot 0x00DB #1
    ssNpcSetFireMode 0x00DB #0
    ssNpcSetMissFire 0x00DB #1
    ssNpcSetTargetHitProbability 0x00DB #0
    end
  endevent
  event 40 0x00DB
    ssNpcDisable 0x00A7
    ssNpcMoveNormal 0x00A8
    ssNpcSetTarget 0x00A8 0x00D8
    ssNpcForcePath 0x00A8 #6
    end
  endevent
  event 3 0x002F
    ssGeneratorEnable #0
    ssNpcDisable 0x8300
    if
      cond ssNpcIsDown 0x00A9
      cond ssBoxIsInUse 0x002F /and
    then
      ssNpcDisable 0x00A9
      ssNpcDisable 0x00DB
      ssNpcEnable 0x00AA
      ssNpcSetAwareness 0x00AA #2
      ssNpcSetTarget 0x00AA 0x00D8
      ssNpcDestinationPoint 0x00AA #6
    endif
    end
  endevent
  event 3 0x0030
    ssGeneratorBegone #0
    end
  endevent
  event 3 0x0011
    ssBoxDisable #17
    ssCheckpoint #0
    end
  endevent
  event 3 0x0039
    ssNpcDisable 0x8205
    end
  endevent
  event 3 0x0044
    ssBoxDisable #68
    ssScriptEnable #13
    end
  endevent
  event 3 0x0045
    ssBoxDisable #69
    if
      cond ssNpcIsDown 0x00DC /not
      cond ssNpcIsDown 0x00AB /not,and
      cond ssNpcIsDown 0x00AC /not,and
    then
      ssNpcBeating 0x00AB
      ssNpcEnable 0x8307
    endif
    if
      cond ssNpcIsDown 0x00DC /not
      cond ssNpcIsDown 0x00AB /and
      cond ssNpcIsDown 0x00AC /and
    then
      ssNpcEnable 0x00DD
    endif
    end
  endevent
  event 3 0x0043
    ssNpcDisable 0x8307
    ssNpcDisable 0x00DD
    ssNpcBeating 0x00AB
    ssNpcBeating 0x00AC
    ssBoxEnable #69
    end
  endevent
  event 3 0x0014
    ssNpcEnable #7
    ssNpcStop #7
    ssNpcSetFireMode #7 0x0001
    ssNpcRadio #7 0x0002
    if
      cond ssVarIsEqual 0x0019 0x0000
    then
      ssXAPlayGobjLow #19 0x0007
      ssVarSet #25 0x0001
    endif
    ssBoxEnable #69
    ssTimerSet #1 0x006E
    end
  endevent
  event 25 0x0007
    ssVarSet #30 0x0001
    ssNpcSetFireMode #7 0x0000
    ssXAStop #0
    if
      cond ssVarIsEqual 0x001D 0x0000
      cond ssVarIsEqual 0x001E 0x0001 /and
    then
      ssXAPlay 0x0133
      ssVarSet #29 0x0001
    endif
    end
  endevent
  event 5 0x0013
    if
      cond ssVarIsEqual 0x001E 0x0001 /not
    then
      ssVarSet #29 0x0001
    endif
    end
  endevent
  event 5 0x0013
    ssNpcRadio #7 0x0000
    ssNpcSetFireMode #7 0x0000
    ssNpcMoveNormal #7
    end
  endevent
  event 3 0x0013
    ssNpcDisable #7
    end
  endevent
  event 40 0x0007
    ssVarSet 0x8000 #1
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssXAStop #0
    ssScriptEnable #16
    ssCheckpoint #0
    end
  endevent
  event 10 0x0000
    ssCmd4B #4
    end
  endevent
  event 3 0x0018
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssNpcDisable 0x840E
      ssScriptEnable #15
    endif
    ssBoxDisable #24
    end
  endevent
  event 3 0x003A
    ssBoxDisable #58
    ssBoxEnable #2
    ssTimerSet #2 0x003C
    end
  endevent
  event 8 0x0002
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x0002
    ssBoxEnable #58
    ssBoxDisable #2
    ssTimerSet #2 0x0000
    end
  endevent
  event 3 0x000C
    if
      cond ssNpcIsActive 0x00EB
    then
      ssTimerSet #4 0x0064
    else
      ssScriptEnable #11
    endif
    end
  endevent
  event 4 0x000C
    if
      cond ssNpcIsActive 0x00EB
    then
      ssTimerSet #4 0x0000
    endif
    end
  endevent
  event 8 0x0004
    if
      cond ssObjectiveIsEnabled 0x0005
    then
      ssCmd08 #2 0x0005
    endif
    if
      cond ssObjectiveIsEnabled 0x0006
    then
      ssCmd08 #2 0x0006
    endif
    end
  endevent
  event 3 0x003C
    ssGobjMessage 0x00F2 #17
    ssBoxDisable #59
    ssBoxDisable #60
    ssNpcDisable #63
    ssNpcDisable #8
    ssCmd08 #4 0x0002
    ssScriptEnable #12
    ssVarSet 0x8005 #2
    ssScriptDisable #14
    end
  endevent
  event 3 0x002C
    ssBoxDisable #44
    ssScriptDisable #11
    ssGeneratorEnable #1
    end
  endevent
  event 10 0x0001
    ssCmd4B #4
    end
  endevent
  event 3 0x004A
    ssBoxDisable #74
    ssBoxEnable #75
    ssGeneratorDisable #1
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    if
      cond ssVarIsEqual 0x001C 0x0000
    then
      ssScriptEnable #3
      ssVarSet #28 0x0001
    endif
    end
  endevent
  event 3 0x004A
    ssBoxDisable #75
    ssBoxEnable #74
    ssGeneratorEnable #1
    ssGeneratorDisable #2
    ssGeneratorDisable #3
    end
  endevent
  event 6 0x0003
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssNpcMakeCop THIS
      ssScriptDisable #3
    endif
    end
  endevent
  event 3 0x0049
    ssGeneratorDeactivate #2
    ssGeneratorDeactivate #3
    ssBoxEnable #71
    ssBoxDisable #73
    end
  endevent
  event 3 0x0047
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    ssBoxDisable #71
    ssBoxEnable #73
    end
  endevent
  event 3 0x0048
    ssGeneratorBegone #2
    ssGeneratorBegone #3
    ssBoxDisable #72
    end
  endevent
  event 3 0x0004
    ssScriptEnable #10
    end
  endevent
  event 3 0x003F
    ssScriptEnable #8
    ssBoxDisable #63
    end
  endevent
  event 40 0x00DE
    ssVarInc 0x8001
    end
  endevent
  event 40 0x00E0
    ssVarInc 0x8001
    end
  endevent
  tail 0x4741
  leftover 0x00444547
endscript

script TRUELEVELSTART
  flags 0x00FF0201
  data 0x00A0 0x00A1
  start 0x78
  event 1 0x0000
    ssBoxDisable #69
    ssBoxDisable #80
    ssGobjHide 0x8200
    ssGobjHide #57
    ssGobjHide 0x0102
    ssGobjEnable #16
    end
  endevent
  event 33 0x0010
    ssXARadio #23 0x0001
    end
  endevent
  event 34 0x0010
    ssXAStop #0
    ssScriptEnable #17
    ssScriptEnable #1
    ssScriptEnable #4
    ssScriptDisable #18
    end
  endevent
  leftover 0x00000000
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
      ssScriptEnable #18
      ssVarSet #7 0x0001
    endif
    end
  endevent
  leftover 0x4E444556
endscript
