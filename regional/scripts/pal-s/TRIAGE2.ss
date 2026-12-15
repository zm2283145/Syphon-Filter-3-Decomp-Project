; TRIAGE2.SS: 13 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000201
  data 0x0000 0x0000
  start event 1 +21
  event 1 0x0000
    ssModelOp #0 0x0001
    ssModelOp #1 0x001C
    ssVarSet #0 0x0001
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet 0x8004 #1
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet 0x8004 #2
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssVarSet 0x8004 #0
      ssModelOp #3 0x0054
      ssModelOp #1 0x001C
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x8004 0x0002
    then
      ssVarSet 0x8004 #0
      ssModelOp #3 0x001C
      ssModelOp #1 0x0054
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
    ssVarSet #0 0x0009
    ssNpcSetTexture #89 0x0000
    ssNpcSetTexture #90 0x0001
    ssNpcSetTexture #50 0x0002
    ssNpcSetTexture #51 0x0003
    ssNpcSetTexture #52 0x0004
    ssNpcSetTexture #53 0x0005
    ssNpcSetTexture #54 0x0006
    ssNpcSetTexture #55 0x0007
    ssNpcSetTexture #56 0x0008
    end
  endevent
  event 6 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0009
    then
      ssNpcSetTexture THIS #9
      ssVarSet #0 0x000A
    endif
    if
      cond ssVarIsEqual 0x0000 0x000A
    then
      ssNpcSetTexture THIS #10
      ssVarSet #0 0x0000
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSetTexture THIS #0
      ssVarSet #0 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssNpcSetTexture THIS #1
      ssVarSet #0 0x0002
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssNpcSetTexture THIS #2
      ssVarSet #0 0x0003
    endif
    end
  endevent
  leftover 0x09410001
endscript

script XAQUIPS
  flags 0x02091601
  data 0x0032 0x0033 0x0034 0x0035 0x0036 0x0037 0x0038 0x0059 0x005A 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x31C
  event 25 0x8900
    ssVarSet 0x8005 #1
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssVarSetRandom #9 0x000A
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
      ssXAPlayLow 0x01F6
    endif
    if
      cond ssVarIsEqual 0x0009 0x0002
    then
      ssXAPlayLow 0x01C5
    endif
    if
      cond ssVarIsEqual 0x0009 0x0003
    then
      ssXAPlayLow 0x0134
    endif
    if
      cond ssVarIsEqual 0x0009 0x0004
    then
      ssXAPlayLow 0x016E
    endif
    if
      cond ssVarIsEqual 0x0009 0x0005
    then
      ssXAPlayLow 0x020C
    endif
    if
      cond ssVarIsEqual 0x0009 0x0006
    then
      ssXAPlayLow 0x014C
    endif
    if
      cond ssVarIsEqual 0x0009 0x0007
    then
      ssXAPlayLow 0x0136
    endif
    if
      cond ssVarIsEqual 0x0009 0x0008
    then
      ssXAPlayLow 0x0196
    endif
    if
      cond ssVarIsEqual 0x0009 0x0009
    then
      ssXAPlayLow 0x0111
    endif
    if
      cond ssVarIsEqual 0x0009 0x000A
    then
      ssXAPlayLow 0x01B1
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #12 0x0000
    end
  endevent
  event 6 0x0000
    ssVarSet #13 THIS
    end
  endevent
  event 25 0x200D
    ssDo #0
    end
  endevent
  leftover 0x424F4726
endscript

script XAVALVE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    end
  endevent
  event 5 0x0007
    ssXAPlay #25
    end
  endevent
  event 5 0x0019
    ssXAPlay 0x0135
    end
  endevent
  event 5 0x0135
    ssXAPlay #48
    end
  endevent
  event 5 0x0030
    ssXAPlay 0x00C8
    end
  endevent
  event 5 0x00C8
    ssXAPlay 0x01F6
    end
  endevent
  event 5 0x01F6
    ssXAPlay 0x01C5
    end
  endevent
  event 5 0x01C5
    ssXAPlay 0x0136
    end
  endevent
  event 5 0x0136
    ssXAPlay 0x0111
    end
  endevent
  event 5 0x0111
    ssXAPlay #7
    end
  endevent
  leftover 0x315F4158
endscript

script SPOTLIGHTS
  flags 0x00000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 5 +5
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0059 0x0050
    then
      ssNpcEnable #89
    else
      ssNpcDisable #89
    endif
    if
      cond ssGabeIsNear 0x005A 0x0050
    then
      ssNpcEnable #90
    else
      ssNpcDisable #90
    endif
    if
      cond ssNpcIsDown 0x0059
      cond ssNpcIsDown 0x005A /and
      cond ssVarIsEqual 0x0004 0x0002 /and
    then
      ssScriptDisable #4
    endif
    end
  endevent
  event 40 0x0059
    ssGobjDamage #82 0x03E8
    ssVarInc #4
    end
  endevent
  event 40 0x005A
    ssGobjDamage #83 0x03E8
    ssVarInc #4
    end
  endevent
  event 13 0x0052
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssNpcSetAwareness #89 0x0002
      ssVarSet #1 0x0001
      ssNpcSetHeadShot #89 0x0000
    endif
    end
  endevent
  event 13 0x0053
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssNpcSetAwareness #90 0x0002
      ssVarSet #2 0x0001
      ssNpcSetHeadShot #90 0x0000
    endif
    end
  endevent
  event 26 0x0000
    if
      cond ssBoxIsInUse 0x0002
    then
      ssVarSet #3 0x0001
    else
      ssVarSet #3 0x0000
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssBoxIsInUse 0x0004 /and
      cond ssNpcIsDown 0x0059 /not,and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssNpcSetAwareness #89 0x0002
      ssVarSet #1 0x0001
      ssNpcSetHeadShot #89 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssBoxIsInUse 0x0005 /and
      cond ssNpcIsDown 0x005A /not,and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssNpcSetAwareness #90 0x0002
      ssVarSet #2 0x0001
      ssNpcSetHeadShot #90 0x0001
    endif
    end
  endevent
  event 4 0x0004
    ssVarSet #0 0x0000
    end
  endevent
  event 4 0x0005
    ssVarSet #0 0x0000
    end
  endevent
  leftover 0xCD10FF00
endscript

script NEWPOP
  flags 0x05040601
  data 0x0018 0x0019 0x003D 0x003E 0x0000 0x0000
  timers 0 0 0 0 0
  start 0x104
  event 1 0x0000
    ssTimerSet #0 0x00C8
    end
  endevent
  event 0 0x0000
    if
      cond ssGeneratorIsDead 0x0000
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssBoxEnable #1
      ssVarSet #4 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0001
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssTimerSet #3 0x0028
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssXARadio #48 0x0001
    ssTimerSet #1 0x0078
    ssTimerSet #4 0x0960
    end
  endevent
  event 8 0x0004
    ssXARadio 0x00C8 #1
    end
  endevent
  event 8 0x0001
    ssCmd08 #0 0x0002
    end
  endevent
  event 10 0x001B
    if
      cond ssVarIsEqual 0x8005 0x0000
    then
      ssCmd00 #9
      ssXAPlay 0x022B
    endif
    ssTimerSet #4 0x0000
    ssGobjEnable #94
    end
  endevent
  event 33 0x005E
    ssGabeTeleport #70 0x0002
    ssTimerSet #2 0x001E
    end
  endevent
  event 8 0x0002
    ssGobjShow 0x8400
    end
  endevent
  event 34 0x005E
    ssGabeTeleport #72 0x0018
    ssGeneratorEnable #0
    ssCmd08 #4 0x0002
    end
  endevent
  event 8 0x0003
    ssCmd4D #37
    ssCmd4D #38
    ssGobjEnable #31
    end
  endevent
  leftover 0x00000000
endscript

script KILLEM
  flags 0x03000101
  data 0x0000 0x0000
  timers 0 0 0
  start event 1 +8
  event 1 0x0000
    ssGobjEnable #75
    ssVarSet 0x8003 #1
    end
  endevent
  event 33 0x004B
    ssVarSet 0x8002 #1
    ssGabeTeleport #58 0x0016
    ssTimerSet #0 0x0046
    ssXAPlay 0x0135
    end
  endevent
  event 5 0x0135
    ssXAPlay 0x014E
    end
  endevent
  event 8 0x0000
    ssTimerSet #1 0x003C
    ssNpcSetTarget #84 0x0006
    ssNpcSetHeadShot #84 0x0001
    ssNpcSetAwareness #84 0x0002
    ssNpcSetTargetHitProbability #84 0x0003
    end
  endevent
  event 8 0x0001
    ssNpcSetTarget #84 0x0008
    end
  endevent
  event 40 0x0008
    ssNpcSetFireMode #84 0x0001
    ssNpcSetFireMode #56 0x0001
    ssXAPlay 0x01D0
    end
  endevent
  event 5 0x01D0
    end
  endevent
  event 34 0x004B
    ssXAStop #0
    ssVarSet 0x8002 #0
    ssGabeTeleportReturn #0
    ssCmd1E #2 0x0000
    ssNpcRadio NPCS #0
    ssScriptDisable #6
    end
  endevent
  leftover 0x014124CB
endscript

script KILLEM2
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssVarSet 0x8003 #1
    if
      cond ssNpcIsDown 0x0038 /not
    then
      ssXAPlayGobjLow 0x0179 #56
    endif
    ssNpcMoveNormal #84
    ssNpcSetTarget #84 0x0006
    ssNpcSetHeadShot #84 0x0001
    ssNpcSetAwareness #84 0x0002
    ssNpcSetTargetHitProbability #84 0x0003
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssNpcSetTarget #56 0x003F
    endif
    if
      cond ssNpcIsDown 0x0054
    then
      ssNpcSetTarget #56 0x0006
      ssNpcSetAwareness #56 0x0002
    endif
    end
  endevent
  event 40 0x0054
    ssNpcSetTarget #56 0x0006
    ssNpcSetAwareness #56 0x0002
    ssNpcSetTargetHitProbability #56 0x0003
    end
  endevent
  event 40 0x0006
    ssCmd1E #2 0x0000
    ssNpcSetTarget #84 0x0008
    ssTimerSet #0 0x003C
    if
      cond ssNpcIsDown 0x0054
    then
      ssNpcSetTarget #56 0x0008
    endif
    end
  endevent
  event 40 0x0008
    ssNpcSetTarget #84 0x003F
    ssNpcSetTarget #56 0x003F
    end
  endevent
  event 8 0x0000
    ssScriptDisable #7
    end
  endevent
  leftover 0x13B80054
endscript

script ABORIGENES
  flags 0x06000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 1 +75
  event 1 0x0000
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjRadarBlink #6 0x0001
      ssGobjRadarBlink #8 0x0001
      ssGobjRadarBlink #10 0x0001
      ssGobjRadarBlink #12 0x0001
      ssGobjRadarBlink #14 0x0001
      ssGobjRadarBlink #16 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0006 0x0050
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssNpcEnable #6
      ssNpcSurrender #6 0x0001
      ssNpcStop #6
    else
      ssNpcDisable #6
    endif
    if
      cond ssGabeIsNear 0x0008 0x0050
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcEnable #8
      ssNpcSurrender #8 0x0001
      ssNpcStop #8
    else
      ssNpcDisable #8
    endif
    if
      cond ssGabeIsNear 0x000A 0x001E
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssNpcEnable #10
      ssNpcCrouch #10 0x0001
      ssNpcStop #10
    else
      ssNpcDisable #10
    endif
    if
      cond ssGabeIsNear 0x000C 0x001E
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssNpcEnable #12
      ssNpcCrouch #12 0x0001
      ssNpcStop #12
    else
      ssNpcDisable #12
    endif
    if
      cond ssGabeIsNear 0x000E 0x0014
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssNpcEnable #14
      ssNpcCrouch #14 0x0001
      ssNpcStop #14
    else
      ssNpcDisable #14
    endif
    if
      cond ssGabeIsNear 0x0010 0x001E
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssNpcEnable #16
      ssNpcCrouch #16 0x0001
      ssNpcStop #16
    else
      ssNpcDisable #16
    endif
    end
  endevent
  event 40 0x0006
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssCmd1E #2 0x0000
    endif
    end
  endevent
  event 40 0x0008
    if
      cond ssVarIsEqual 0x8002 0x0000
    then
      ssCmd1E #2 0x0000
    endif
    end
  endevent
  event 40 0x000A
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x000C
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x000E
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0010
    ssCmd1E #2 0x0000
    end
  endevent
  event 10 0x0000
    ssGobjEnable #18
    ssVarInc 0x8001
    end
  endevent
  event 33 0x0012
    ssVarSet #0 0x0001
    ssNpcEnable #7
    ssNpcSetHeadAimingTarget #7 0x003F
    ssXAPlay 0x022F
    ssTimerSet #0 0x001E
    end
  endevent
  event 8 0x0000
    ssNpcSetTargetNormal #7
    ssNpcRun #7 0x0001
    ssNpcForcePath #7 0x000A
    end
  endevent
  event 34 0x0012
    ssGobjRadarBlink #6 0x0000
    ssNpcDisable #7
    ssCheckpoint #0
    end
  endevent
  event 10 0x0001
    ssGobjEnable #19
    ssVarInc 0x8001
    end
  endevent
  event 33 0x0013
    ssVarSet #1 0x0001
    ssNpcEnable #9
    ssNpcSetHeadAimingTarget #9 0x003F
    ssXAPlay 0x022F
    ssTimerSet #1 0x001E
    end
  endevent
  event 8 0x0001
    ssNpcSetTargetNormal #9
    ssNpcRun #9 0x0001
    ssNpcForcePath #9 0x000A
    end
  endevent
  event 34 0x0013
    ssGobjRadarBlink #8 0x0000
    ssNpcDisable #9
    ssCheckpoint #0
    end
  endevent
  event 10 0x0002
    ssGobjEnable #20
    ssVarInc 0x8001
    end
  endevent
  event 33 0x0014
    ssVarSet #2 0x0001
    ssNpcEnable #11
    ssNpcSetHeadAimingTarget #11 0x003F
    ssXAPlay 0x022F
    ssTimerSet #2 0x001E
    end
  endevent
  event 8 0x0002
    ssNpcSetTargetNormal #11
    ssNpcRun #11 0x0001
    ssNpcForcePath #11 0x0005
    end
  endevent
  event 34 0x0014
    ssGobjRadarBlink #10 0x0000
    ssNpcDisable #11
    ssCheckpoint #0
    end
  endevent
  event 10 0x0003
    ssGobjEnable #21
    ssVarInc 0x8001
    end
  endevent
  event 33 0x0015
    ssVarSet #3 0x0001
    ssNpcEnable #13
    ssNpcSetHeadAimingTarget #13 0x003F
    ssXAPlay 0x022F
    ssTimerSet #3 0x001E
    end
  endevent
  event 8 0x0003
    ssNpcSetTargetNormal #13
    ssNpcRun #13 0x0001
    ssNpcForcePath #13 0x0007
    end
  endevent
  event 34 0x0015
    ssGobjRadarBlink #12 0x0000
    ssNpcDisable #13
    ssCheckpoint #0
    end
  endevent
  event 10 0x0004
    ssGobjEnable #22
    ssVarInc 0x8001
    end
  endevent
  event 33 0x0016
    ssVarSet #4 0x0001
    ssNpcEnable #15
    ssNpcSetHeadAimingTarget #15 0x003F
    ssXAPlay 0x022F
    ssTimerSet #4 0x001E
    end
  endevent
  event 8 0x0004
    ssNpcSetTargetNormal #15
    ssNpcRun #15 0x0001
    ssNpcForcePath #15 0x0006
    end
  endevent
  event 34 0x0016
    ssGobjRadarBlink #14 0x0000
    ssNpcDisable #15
    ssCheckpoint #0
    end
  endevent
  event 10 0x0005
    ssGobjEnable #23
    ssVarInc 0x8001
    end
  endevent
  event 33 0x0017
    ssVarSet #5 0x0001
    ssNpcEnable #17
    ssNpcSetHeadAimingTarget #17 0x003F
    ssXAPlay 0x022F
    ssTimerSet #5 0x001E
    end
  endevent
  event 8 0x0005
    ssNpcSetTargetNormal #17
    ssNpcRun #17 0x0001
    ssNpcForcePath #17 0x0006
    end
  endevent
  event 34 0x0017
    ssGobjRadarBlink #16 0x0000
    ssNpcDisable #17
    ssCheckpoint #0
    end
  endevent
  tail 0x0012
  leftover 0x00010180
endscript

script ACTIVATION
  flags 0x08FF0001
  timers 0 0 0 0 0 0 0 0
  start events +0
  event 1 0x0000
    ssScriptEnable #8
    ssNpcStop #84
    ssXARadio #25 0x0000
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0003
    then
      ssCmd4C #37 0x0057
      ssCmd4C #38 0x0058
    endif
    end
  endevent
  event 8 0x0007
    ssXARadio #25 0x0000
    end
  endevent
  event 5 0x0019
    ssCmd08 #0 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0054 0x0050
    then
      ssNpcEnable #84
    else
      ssNpcDisable #84
    endif
    if
      cond ssGabeIsNear 0x0032 0x0050
    then
      ssNpcEnable #50
    else
      ssNpcDisable #50
    endif
    if
      cond ssGabeIsNear 0x0033 0x0050
    then
      ssNpcEnable #51
    else
      ssNpcDisable #51
    endif
    if
      cond ssGabeIsNear 0x0034 0x0050
      cond ssNpcIsDown 0x0054 /and
    then
      ssNpcEnable #52
    else
      ssNpcDisable #52
    endif
    if
      cond ssGabeIsNear 0x0035 0x0050
    then
      ssNpcEnable #53
    else
      ssNpcDisable #53
    endif
    if
      cond ssGabeIsNear 0x0036 0x0050
    then
      ssNpcEnable #54
    else
      ssNpcDisable #54
    endif
    if
      cond ssGabeIsNear 0x0037 0x0050
    then
      ssNpcEnable #55
    else
      ssNpcDisable #55
    endif
    if
      cond ssGabeIsNear 0x0038 0x0050
    then
      ssNpcEnable #56
    else
      ssNpcDisable #56
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
      cond ssVarIsEqual 0x8001 0x0006 /and
    then
      ssScriptEnable #5
      ssVarSet 0x8001 #10
      ssBoxEnable #20
    endif
    if
      cond ssNpcIsDown 0x0054
      cond ssNpcIsDown 0x0038 /and
      cond ssVarIsEqual 0x8000 0x0000 /and
    then
      ssCmd08 #4 0x0000
      ssScriptEnable #2
      ssVarSet 0x8000 #1
    endif
    end
  endevent
  event 3 0x0003
    ssCmd4C #37 0x0057
    ssCmd4C #38 0x0058
    end
  endevent
  event 4 0x0003
    ssCmd4D #37
    ssCmd4D #38
    end
  endevent
  event 25 0x0032
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 #50
      ssNpcRadio #50 0x0001
      ssTimerSet #0 0x003C
    endif
    end
  endevent
  event 40 0x0032
    ssTimerSet #0 0x0000
    ssXAStop #0
    end
  endevent
  event 25 0x0033
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 #51
      ssNpcRadio #51 0x0001
      ssTimerSet #1 0x003C
    endif
    end
  endevent
  event 40 0x0033
    ssTimerSet #1 0x0000
    ssXAStop #0
    end
  endevent
  event 25 0x0035
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 #53
      ssNpcRadio #53 0x0001
      ssTimerSet #2 0x003C
    endif
    end
  endevent
  event 40 0x0035
    ssTimerSet #2 0x0000
    ssXAStop #0
    end
  endevent
  event 25 0x0036
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 #54
      ssNpcRadio #54 0x0001
      ssTimerSet #3 0x003C
    endif
    end
  endevent
  event 40 0x0036
    ssTimerSet #3 0x0000
    ssXAStop #0
    end
  endevent
  event 25 0x0037
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 #55
      ssNpcRadio #55 0x0001
      ssTimerSet #4 0x003C
    endif
    end
  endevent
  event 40 0x0037
    ssTimerSet #4 0x0000
    ssXAStop #0
    end
  endevent
  event 25 0x0038
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssScriptEnable #7
    endif
    end
  endevent
  event 25 0x0054
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssScriptEnable #7
    endif
    end
  endevent
  event 25 0x0059
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 0x0059
      ssNpcRadio #89 0x0001
      ssTimerSet #5 0x003C
    endif
    end
  endevent
  event 40 0x0059
    ssTimerSet #5 0x0000
    ssXAStop #0
    end
  endevent
  event 25 0x005A
    if
      cond ssNpcIsDown 0x0054 /not
    then
      ssXAPlayGobjLow 0x0124 0x005A
      ssNpcRadio #90 0x0001
      ssTimerSet #6 0x003C
    endif
    end
  endevent
  event 40 0x005A
    ssTimerSet #6 0x0000
    ssXAStop #0
    end
  endevent
  event 8 0x0000
    ssScriptEnable #6
    end
  endevent
  event 8 0x0001
    ssScriptEnable #6
    end
  endevent
  event 8 0x0002
    ssScriptEnable #6
    end
  endevent
  event 8 0x0003
    ssScriptEnable #6
    end
  endevent
  event 8 0x0004
    ssScriptEnable #6
    end
  endevent
  event 8 0x0005
    ssScriptEnable #6
    end
  endevent
  event 8 0x0006
    ssScriptEnable #6
    end
  endevent
  event 10 0x005B
    ssGabeAddAmmo #21 0x0003
    end
  endevent
  event 40 0x0054
    end
  endevent
  tail 0x0054
  leftover 0x01247776
endscript

script VIEWDISTANCES
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +2
  event 1 0x0000
    ssNpcSetVisibilityDistances 0x0500 #0
    end
  endevent
  event 16 0x0000
    ssNpcSetVisibilityDistances 0x0500 #0
    ssVarSet #0 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsCrouching 0x0000
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssNpcSetVisibilityDistances 0x03C0 #0
    endif
    if
      cond ssGabeIsCrouching 0x0000 /not
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssVarSet #0 0x0000
      ssNpcSetVisibilityDistances 0x0500 #0
    endif
    end
  endevent
  leftover 0x5E400001
endscript

script TRUELEVELSTART
  flags 0x00FF0601
  data 0x001C 0x0020 0x0018 0x0019 0x003D 0x003E
  start 0x100
  event 1 0x0000
    ssScriptEnable #1
    ssNpcActivateImmediate #32
    ssNpcActivateImmediate #28
    ssModelOp #4 0x0020
    ssNpcStop 0x8200
    ssGobjHide #57
    ssGobjHide 0x8402
    ssGobjEnable #29
    end
  endevent
  event 33 0x001D
    ssNpcSetHeadAimingTarget #28 0x0020
    ssNpcSetHeadAimingTarget #32 0x001C
    ssXAPlay #7
    end
  endevent
  event 34 0x001D
    ssNpcDisable 0x8200
    ssModelOp #5 0x0020
    ssVarSet 0x8004 #2
    ssGabeTeleport #70 0x0002
    ssScriptEnable #9
    ssScriptEnable #4
    ssScriptDisable #11
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x11C
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssScriptEnable #0
    ssScriptEnable #10
    ssNpcCASAction #28 0x005A
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssScriptEnable #11
      ssVarSet #6 0x0001
    endif
    end
  endevent
  event 16 0x0000
    ssNpcCASAction #28 0x005A
    end
  endevent
  leftover 0x00000000
endscript
