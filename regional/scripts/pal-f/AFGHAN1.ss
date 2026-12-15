; AFGHAN1.SS: 29 level scripts (format: docs/LEVEL_SCRIPTS.md)

script ELLISKEEPINGUPWITHTRUCK
  flags 0x02000201
  data 0x0000 0x0000
  timers 0 0
  start event 1 +25
  event 1 0x0000
    ssTimerSet #0 0x0014
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssGobjDistanceFcn #8 0x0077
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjDistanceFcn #8 0x0078
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0002
    then
      ssGobjDistanceFcn #8 0x0079
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0003
    then
      ssGobjDistanceFcn #8 0x007A
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0004
    then
      ssGobjDistanceFcn #8 0x007B
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0005
    then
      ssGobjDistanceFcn #8 0x007C
      ssVarSetPoint@97 #0
    endif
    if
      cond ssVarIsEqual 0x8003 0x0006
    then
      ssGobjDistanceFcn #8 0x007D
      ssVarSetPoint@97 #0
    endif
    ssTimerSet #1 0x0005
    end
  endevent
  event 8 0x0001
    if
      cond ssVarIsGreaterThan 0x0000 0x0018
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcWalk #8 0x0000
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsLessThan 0x0000 0x0018
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcRun #8 0x0000
      ssNpcWalk #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0018
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcWalk #8 0x0000
      ssNpcRun #8 0x0001
    endif
    ssTimerSet #0 0x0028
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0008
    then
      ssNpcRun #8 0x0000
      ssNpcWalk #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8003 0x0009
    then
      ssNpcWalk #8 0x0000
      ssNpcRun #8 0x0001
    endif
    end
  endevent
  tail 0xFF00
  leftover 0x0001C83B
endscript

script FACESWAPPING
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcSetTexture #63 0x0000
    ssNpcSetTexture #64 0x0001
    ssNpcSetTexture #65 0x0000
    ssNpcSetTexture #66 0x0001
    ssNpcSetTexture #67 0x0000
    ssNpcSetTexture #68 0x0001
    ssNpcSetTexture #69 0x0000
    ssNpcSetTexture #70 0x0001
    ssNpcSetTexture #71 0x0000
    ssNpcSetTexture #72 0x0001
    ssNpcSetTexture #73 0x0000
    ssNpcSetTexture #74 0x0001
    ssNpcSetTexture #75 0x0000
    ssNpcSetTexture #76 0x0001
    ssNpcSetTexture #77 0x0000
    ssNpcSetTexture #78 0x0001
    ssNpcSetTexture #79 0x0000
    ssNpcSetTexture #80 0x0001
    ssNpcSetTexture #81 0x0000
    ssNpcSetTexture #82 0x0001
    ssNpcSetTexture #83 0x0000
    ssNpcSetTexture #84 0x0001
    ssNpcSetTexture #85 0x0000
    ssNpcSetTexture #86 0x0001
    ssNpcSetTexture #87 0x0000
    ssNpcSetTexture #88 0x0001
    ssNpcSetTexture #89 0x0000
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0005
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0009
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x000E
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0012
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #1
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
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0018
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0019
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x001A
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x001B
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x001C
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x001D
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x001E
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x001F
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0020
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0021
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0022
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0023
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0024
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0025
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0026
    ssNpcSetTexture THIS #1
    end
  endevent
  leftover 0x00000000
endscript

script FINALWAYISCLEAR
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x0041
    ssXARadio 0x00ED #0
    ssBoxEnable #58
    end
  endevent
  event 8 0x0000
    ssCmd08 #0 0x0007
    end
  endevent
  leftover 0x00000000
endscript

script FINALGUYSONWALL
  flags 0x01001001
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4345
  start event 7
  event 8 0x0000
    ssVarSet 0x8000 #5
    ssCheckpoint #0
    ssBoxEnable #21
    ssBoxEnable #20
    ssGeneratorEnable #9
    ssGeneratorEnable #12
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssGeneratorEnable #8
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0012
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssTimerSet #0 0x000A
    endif
    if
      cond ssGeneratorIsDead 0x0009
      cond ssGeneratorIsDead 0x000A /and
      cond ssGeneratorIsDead 0x000B /and
      cond ssGeneratorIsDead 0x000C /and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #2 0x0004
    endif
    if
      cond ssGeneratorIsDead 0x0004
      cond ssGeneratorIsDead 0x0005 /and
      cond ssGeneratorIsDead 0x0006 /and
      cond ssGeneratorIsDead 0x0007 /and
      cond ssGeneratorIsDead 0x0008 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #1 0x0005
    endif
    if
      cond ssGeneratorIsDead 0x0009
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet #3 0x0001
      ssGeneratorEnable #10
    endif
    if
      cond ssGeneratorIsDead 0x000C
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet #4 0x0001
      ssGeneratorEnable #11
    endif
    if
      cond ssGeneratorIsDead 0x0004
      cond ssVarIsEqual 0x0005 0x0000 /and
    then
      ssVarSet #5 0x0001
      ssGeneratorEnable #8
    endif
    if
      cond ssGeneratorIsDead 0x0005
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0001
      ssGeneratorEnable #7
    endif
    if
      cond ssGeneratorIsDead 0x0006
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #6 0x0001
      ssGeneratorEnable #7
    endif
    if
      cond ssVarIsEqual 0x0001 0x0005
      cond ssVarIsNonZero 0x0002 /and
    then
      ssBoxDisable #21
      ssBoxDisable #20
      ssNpcCrouch #8 0x0000
      ssNpcSetFireMode #8 0x0000
      ssScriptEnable #2
      ssScriptDisable #3
    endif
    end
  endevent
  event 6 0x0009
    ssVarSet #7 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x000A
    ssVarSet #8 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x000B
    ssVarSet #9 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x000C
    ssVarSet #10 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x0004
    ssVarSet #11 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x0005
    ssVarSet #12 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x0006
    ssVarSet #13 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x000D 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x0007
    ssVarSet #14 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x000E 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x000E 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x0008
    ssVarSet #15 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    if
      cond ssVarIsEqual 0x000F 0x0000
    then
      ssNpcSetTarget THIS #62
    endif
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssNpcSetTarget THIS #8
    endif
    end
  endevent
  event 6 0x0000
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #62
    end
  endevent
  event 6 0x0001
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #62
    end
  endevent
  event 6 0x0002
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #62
    end
  endevent
  event 6 0x0003
    ssNpcSetAwareness THIS #2
    ssNpcSetFireMode THIS #3
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #62
    end
  endevent
  event 3 0x0014
    ssBoxDisable #20
    ssXARadio 0x00FB #0
    end
  endevent
  tail 0x4242
  leftover 0x14431FFF
endscript

script POSTVALLEY
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x000A
    end
  endevent
  event 8 0x0000
    ssNpcCrouch #8 0x0001
    ssVarSet 0x8001 #7
    ssXAPlayGobjLow 0x0213 #8
    ssTimerSet #1 0x0096
    end
  endevent
  event 8 0x0001
    ssVarSet 0x8002 #17
    ssNpcCrouch #8 0x0000
    ssScriptEnable #0
    ssScriptDisable #4
    end
  endevent
  leftover 0x00000000
endscript

script TRIPTHRUVALLEY
  flags 0x06000401
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 5 +14
  event 1 0x0000
    ssTimerSet #0 0x000A
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode #8 0x0000
    ssNpcWalk #8 0x0001
    ssVarSet 0x8001 #6
    ssVarSet 0x8002 #16
    ssTimerSet #3 0x01F4
    ssTimerSet #4 0x005A
    ssNpcSetHitpoints #8 0x0320
    if
      cond ssNpcIsDead 0x007C /not
    then
      ssXAPlayLow 0x00A1
    endif
    end
  endevent
  event 13 0x007C
    if
      cond ssXAIsPlaying 0x00A1
    then
      ssXAStop #0
    endif
    end
  endevent
  event 8 0x0004
    ssCmd08 #0 0x0008
    end
  endevent
  event 21 0x007C
    ssVarSet #3 0x0001
    ssVarSet #1 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssBoxIsInUse 0x0056 /and
    then
      ssVarSet #3 0x0063
      ssGeneratorEnable #35
      ssGeneratorEnable #36
      ssGeneratorEnable #37
      ssGeneratorEnable #38
      ssTimerSet #2 0x04B0
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      if
        cond ssBoxIsInUse 0x0056 /not
        cond ssVarIsEqual 0x0002 0x0000 /and
      then
        ssVarSet #2 0x0063
        ssTimerSet #1 0x0003
      endif
    endif
    if
      cond ssGeneratorIsDead 0x0023
      cond ssGeneratorIsDead 0x0024 /and
      cond ssGeneratorIsDead 0x0025 /and
      cond ssGeneratorIsDead 0x0026 /and
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0062
      ssTimerSet #1 0x0000
      ssTimerSet #2 0x0005
    endif
    end
  endevent
  event 8 0x0003
    end
  endevent
  event 3 0x0056
    ssBoxEnable #87
    ssGeneratorEnable #35
    ssGeneratorEnable #36
    ssGeneratorEnable #37
    ssGeneratorEnable #38
    ssTimerSet #1 0x0000
    end
  endevent
  event 4 0x0056
    ssGeneratorDisable #35
    ssGeneratorDisable #36
    ssGeneratorDisable #37
    ssGeneratorDisable #38
    end
  endevent
  event 3 0x0057
    ssGeneratorDisable #35
    ssGeneratorDisable #36
    ssGeneratorDisable #37
    ssGeneratorDisable #38
    end
  endevent
  event 6 0x0023
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetFireMode THIS #3
    ssNpcSetTargetHitProbability THIS #3
    end
  endevent
  event 6 0x0024
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #62
    ssNpcSetFireMode THIS #3
    ssNpcSetTargetHitProbability THIS #3
    end
  endevent
  event 6 0x0025
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetFireMode THIS #3
    ssNpcSetTargetHitProbability THIS #3
    end
  endevent
  event 6 0x0026
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetFireMode THIS #3
    ssNpcSetTargetHitProbability THIS #3
    end
  endevent
  event 8 0x0001
    ssTimerSet #2 0x0000
    ssTimerSet #5 0x00A0
    ssBoxDisable #86
    ssBoxDisable #87
    if
      cond ssBoxIsInUse 0x0030
    then
      ssDo #0
    endif
    if
      cond ssBoxIsInUse 0x0031
    then
      ssDo #1
    endif
    if
      cond ssBoxIsInUse 0x0032
    then
      ssDo #2
    endif
    if
      cond ssBoxIsInUse 0x0033
    then
      ssDo #3
    endif
    end
  endevent
  event 40 0x0055
    ssDo #1
    ssDo #2
    ssDo #3
    end
  endevent
  event 40 0x0056
    ssDo #0
    ssDo #2
    ssDo #3
    end
  endevent
  event 40 0x0057
    ssDo #0
    ssDo #1
    ssDo #3
    end
  endevent
  event 40 0x0058
    ssDo #0
    ssDo #1
    ssDo #2
    end
  endevent
  event 11 0x0000
    ssGobjSetActivationDist #85
    ssGobjSetDisableNever #85 0x0001
    ssNpcEnable #85
    ssNpcRun #85 0x0001
    ssNpcForcePath #85 0x0007
    ssNpcSetTarget #85 0x0008
    ssNpcSetFireMode #85 0x0003
    ssNpcSetHeadShot #85 0x0001
    ssNpcSetTargetHitProbability #85 0x0003
    end
  endevent
  event 11 0x0001
    ssGobjSetActivationDist #86
    ssGobjSetDisableNever #86 0x0001
    ssNpcEnable #86
    ssNpcRun #86 0x0001
    ssNpcForcePath #86 0x0005
    ssNpcSetTarget #86 0x0008
    ssNpcSetFireMode #86 0x0003
    ssNpcSetHeadShot #86 0x0001
    ssNpcSetTargetHitProbability #86 0x0003
    end
  endevent
  event 11 0x0002
    ssGobjSetActivationDist #87
    ssGobjSetDisableNever #87 0x0001
    ssNpcEnable #87
    ssNpcRun #87 0x0001
    ssNpcForcePath #87 0x0003
    ssNpcSetTarget #87 0x007C
    ssNpcSetFireMode #87 0x0003
    ssNpcSetTargetHitProbability #87 0x0003
    end
  endevent
  event 11 0x0003
    ssGobjSetActivationDist #88
    ssGobjSetDisableNever #88 0x0001
    ssNpcEnable #88
    ssNpcRun #88 0x0001
    ssNpcForcePath #88 0x0005
    ssNpcSetTarget #88 0x0008
    ssNpcSetFireMode #88 0x0003
    ssNpcSetHeadShot #88 0x0001
    ssNpcSetTargetHitProbability #88 0x0003
    end
  endevent
  event 8 0x0005
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  event 9 0x0053
    ssNpcCrouch #83 0x0001
    end
  endevent
  event 13 0x0008
    ssNpcSetTarget #83 0x007C
    end
  endevent
  event 8 0x0002
    if
      cond ssNpcIsDown 0x0008 /not
    then
      ssVarSet #1 0x0063
      ssVarSet #0 0x0063
      ssBoxDisable #86
      ssGeneratorDisable #35
      ssGeneratorDisable #36
      ssGeneratorDisable #37
      ssGeneratorDisable #38
      ssTimerSet #1 0x0000
      ssTimerSet #5 0x0000
      ssCmd08 #4 0x0008
      ssScriptEnable #4
      ssScriptDisable #5
    endif
    end
  endevent
  tail 0xFF00
  leftover 0x0001C81D
endscript

script ELLISFLANKED
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x001E
    end
  endevent
  event 8 0x0000
    if
      cond ssGabeIsNear 0x0008 0x0050
    then
      ssXAPlayGobjLow 0x01F9 #8
    else
      ssXAPlayLow 0x01F9
    endif
    ssGobjSetActivationDist #84
    ssGobjSetDisableNever #84 0x0001
    ssNpcEnable #84
    ssNpcForcePath #84 0x0003
    ssNpcSetFireMode #84 0x0003
    ssNpcSetMissFire #84 0x0001
    ssNpcSetTarget #84 0x0008
    ssNpcSetFireMode #8 0x0003
    ssNpcSetMissFire #8 0x0001
    ssNpcSetTarget #8 0x0054
    ssTimerSet #1 0x012C
    end
  endevent
  event 8 0x0001
    ssNpcSetFireMode #84 0x0003
    ssNpcSetMissFire #84 0x0000
    ssNpcSetHeadShot #84 0x0001
    ssNpcSetTargetHitProbability #84 0x0003
    end
  endevent
  event 40 0x0054
    ssTimerSet #1 0x0000
    ssGobjSetDisableNever #84 0x0000
    ssGobjSetActivationDist #84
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
    ssGeneratorDisable #20
    ssGeneratorDisable #21
    ssGeneratorDisable #22
    ssGeneratorDisable #23
    ssGeneratorDisable #24
    ssGeneratorDisable #25
    ssGeneratorDisable #26
    ssGeneratorDisable #27
    ssGeneratorDisable #28
    ssGeneratorDisable #29
    ssGeneratorDisable #30
    ssScriptEnable #5
    ssScriptDisable #6
    end
  endevent
  leftover 0x02810054
endscript

script VALLEYSNIPERSCRIPT
  flags 0x01FF0201
  data 0x0051 0x0052
  timers 0
  timerpad 0x424F
  start events +32
  event 1 0x0000
    ssTimerSet #0 0x04B0
    ssNpcEnable 0x8200
    ssGobjSetActivationDist 0x8200
    ssGobjSetDisableNever 0x8200 #1
    ssNpcSetTarget 0x8200 #8
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetVisibilityDistances 0x0FA0 0x0FA0
    ssGeneratorEnable #20
    ssGeneratorEnable #21
    ssGeneratorEnable #22
    ssGeneratorEnable #23
    ssGeneratorEnable #24
    ssGeneratorEnable #25
    ssGeneratorEnable #26
    ssGeneratorEnable #27
    ssGeneratorEnable #28
    ssGeneratorEnable #29
    ssGeneratorEnable #30
    end
  endevent
  event 8 0x0000
    ssNpcSetTarget 0x8200 0x007B
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #0
    ssNpcSetTargetHitProbability 0x8200 #3
    end
  endevent
  event 3 0x0055
    ssNpcSetTarget 0x8200 #62
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #0
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTargetHitProbability 0x8200 #3
    end
  endevent
  event 4 0x0055
    ssNpcSetHeadShot 0x8200 #0
    ssNpcSetTarget 0x8200 #8
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #1
    ssNpcSetHeadShot 0x8200 #0
    ssNpcSetTargetHitProbability 0x8200 #0
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8200 /all
    then
      ssGeneratorDisable #20
      ssGeneratorDisable #21
      ssGeneratorDisable #22
      ssGeneratorDisable #23
      ssGeneratorDisable #24
      ssGeneratorDisable #25
      ssGeneratorDisable #26
      ssGeneratorDisable #27
      ssGeneratorDisable #28
      ssGeneratorDisable #29
      ssGeneratorDisable #30
      ssTimerSet #0 0x0000
      ssCmd08 #4 0x0006
      ssScriptEnable #6
      ssScriptDisable #7
    endif
    end
  endevent
  event 4 0x005A
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x0173 #8
    else
      ssXARadio 0x0173 #0
    endif
    ssBoxDisable #90
    end
  endevent
  event 3 0x0059
    ssBoxDisable #89
    ssNpcSetTarget 0x8200 0x007B
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #0
    ssNpcSetTargetHitProbability 0x8200 #3
    ssGobjDamage #123 0x03E8
    ssGobjDamage #123 0x03E8
    end
  endevent
  event 4 0x0058
    ssBoxDisable #88
    ssNpcSetTarget 0x8200 0x007B
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetMissFire 0x8200 #0
    ssNpcSetTargetHitProbability 0x8200 #3
    ssGobjDamage #123 0x03E8
    ssGobjDamage #123 0x03E8
    end
  endevent
  leftover 0xFE08005A
endscript

script MINEFIELDTHREAT
  flags 0x00000201
  data 0x0000 0x0000
  start event 2 +9
  event 1 0x0000
    ssGobjHide #44
    ssGobjHide #45
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssGobjHide #12
    ssGobjDamage #1 0x03E8
    ssGobjDamage #1 0x03E8
    if
      cond ssGabeIsNear 0x0008 0x000C
    then
      ssGobjDamage #8 0x03E8
    endif
    end
  endevent
  event 3 0x0036
    ssBoxDisable #54
    ssGobjHide #14
    ssGobjDamage #91 0x03E8
    ssGobjDamage #91 0x03E8
    if
      cond ssGabeIsNear 0x0008 0x000C
    then
      ssGobjDamage #8 0x03E8
    endif
    end
  endevent
  event 3 0x0011
    ssGobjShow #45
    end
  endevent
  event 4 0x0011
    ssGobjHide #45
    end
  endevent
  event 3 0x0010
    ssGobjShow #44
    end
  endevent
  event 4 0x0010
    ssGobjHide #44
    end
  endevent
  leftover 0x0EB60036
endscript

script MINEFIELDAMBUSH
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    ssGeneratorEnable #17
    ssGeneratorEnable #33
    ssGeneratorEnable #34
    end
  endevent
  event 6 0x000D
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #10
    end
  endevent
  event 6 0x000E
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #14
    end
  endevent
  event 6 0x000F
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #13
    end
  endevent
  event 6 0x0010
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #12
    end
  endevent
  event 6 0x0011
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #5
    end
  endevent
  event 6 0x0021
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #21
    end
  endevent
  event 6 0x0022
    ssNpcRun THIS #1
    ssNpcSetTarget THIS #8
    ssNpcSetAwareness THIS #2
    ssNpcForcePath THIS #14
    end
  endevent
  leftover 0x00000000
endscript

script MORTARFIRE
  flags 0x08000801
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0
  start event 5 +10
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssGobjSetDisableNever #47 0x0001
    ssGobjSetActivationDist #47
    ssGobjEnable #47
    ssNpcFakeSetTarget #47 0x0030
    ssNpcFakeSetFireMode #47 0x0001
    ssNpcFakeChangeWeapon #47 0x0018
    ssTimerSet #3 0x0010
    ssGobjSetDisableNever #48 0x0001
    ssGobjSetActivationDist #48
    ssGobjSetDisableNever #49 0x0001
    ssGobjSetActivationDist #49
    ssGobjSetDisableNever #50 0x0001
    ssGobjSetActivationDist #50
    ssGobjSetDisableNever #51 0x0001
    ssGobjSetActivationDist #51
    ssGobjEnable #51
    ssNpcFakeSetTarget #51 0x0034
    ssNpcFakeSetFireMode #51 0x0001
    ssNpcFakeChangeWeapon #51 0x0018
    ssTimerSet #4 0x0010
    ssGobjSetDisableNever #52 0x0001
    ssGobjSetActivationDist #52
    ssGobjSetDisableNever #53 0x0001
    ssGobjSetActivationDist #53
    ssGobjSetDisableNever #54 0x0001
    ssGobjSetActivationDist #54
    ssGobjSetDisableNever #55 0x0001
    ssGobjSetActivationDist #55
    ssGobjEnable #55
    ssNpcFakeSetTarget #55 0x0038
    ssNpcFakeSetFireMode #55 0x0001
    ssNpcFakeChangeWeapon #55 0x0018
    ssTimerSet #5 0x0010
    ssGobjSetDisableNever #56 0x0001
    ssGobjSetActivationDist #56
    ssGobjSetDisableNever #57 0x0001
    ssGobjSetActivationDist #57
    ssGobjSetDisableNever #58 0x0001
    ssGobjSetActivationDist #58
    ssGobjSetDisableNever #59 0x0001
    ssGobjSetActivationDist #59
    ssGobjSetDisableNever #60 0x0001
    ssGobjSetActivationDist #60
    ssGobjSetDisableNever #61 0x0001
    ssGobjSetActivationDist #61
    ssBoxEnable #29
    ssBoxEnable #30
    ssBoxEnable #31
    ssBoxEnable #32
    ssTimerSet #6 0x03E8
    ssTimerSet #7 0x09C4
    ssNpcSetVisibilityDistances 0x0FA0 0x0FA0
    end
  endevent
  event 8 0x0003
    if
      cond ssNpcIsAlive 0x002F
    then
      ssNpcFakeSetFireMode #47 0x0003
    endif
    end
  endevent
  event 15 0x002F
    if
      cond ssNpcIsAlive 0x002F
    then
      ssNpcFakeSetFireMode #47 0x0001
      ssVarSet #4 0x0001
      ssTimerSet #0 0x0050
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsAlive 0x002F
    then
      if
        cond ssVarIsEqual 0x0001 0x0000
        cond ssVarIsEqual 0x0004 0x0001 /and
      then
        ssNpcFakeSetTarget #47 0x0030
        ssVarSet #4 0x0000
        ssVarSet #1 0x0001
      endif
      if
        cond ssVarIsEqual 0x0001 0x0001
        cond ssVarIsEqual 0x0004 0x0001 /and
      then
        ssNpcFakeSetTarget #47 0x0031
        ssVarSet #4 0x0000
        ssVarSet #1 0x0002
      endif
      if
        cond ssVarIsEqual 0x0001 0x0002
        cond ssVarIsEqual 0x0004 0x0001 /and
      then
        ssNpcFakeSetTarget #47 0x0032
        ssVarSet #4 0x0000
        ssVarSet #1 0x0000
      endif
      if
        cond ssVarIsEqual 0x0001 0x0009
        cond ssVarIsEqual 0x0004 0x0001 /and
      then
        ssNpcFakeSetTarget #47 0x003B
        ssVarSet #4 0x0000
        ssVarSet #1 0x0009
      endif
      ssNpcFakeSetFireMode #47 0x0003
    endif
    end
  endevent
  event 8 0x0004
    if
      cond ssNpcIsAlive 0x0033
    then
      ssNpcFakeSetFireMode #51 0x0003
    endif
    end
  endevent
  event 15 0x0033
    if
      cond ssNpcIsAlive 0x0033
    then
      ssNpcFakeSetFireMode #51 0x0001
      ssVarSet #5 0x0001
      ssTimerSet #1 0x0050
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssNpcIsAlive 0x0033
    then
      if
        cond ssVarIsEqual 0x0002 0x0000
        cond ssVarIsEqual 0x0005 0x0001 /and
      then
        ssNpcFakeSetTarget #51 0x0034
        ssVarSet #5 0x0000
        ssVarSet #2 0x0001
      endif
      if
        cond ssVarIsEqual 0x0002 0x0001
        cond ssVarIsEqual 0x0005 0x0001 /and
      then
        ssNpcFakeSetTarget #51 0x0035
        ssVarSet #5 0x0000
        ssVarSet #2 0x0002
      endif
      if
        cond ssVarIsEqual 0x0002 0x0002
        cond ssVarIsEqual 0x0005 0x0001 /and
      then
        ssNpcFakeSetTarget #51 0x0036
        ssVarSet #5 0x0000
        ssVarSet #2 0x0000
      endif
      if
        cond ssVarIsEqual 0x0002 0x0009
        cond ssVarIsEqual 0x0005 0x0001 /and
      then
        ssNpcFakeSetTarget #51 0x003C
        ssVarSet #5 0x0000
        ssVarSet #2 0x0009
      endif
      ssNpcFakeSetFireMode #51 0x0003
    endif
    end
  endevent
  event 8 0x0005
    if
      cond ssNpcIsAlive 0x0037
    then
      ssNpcFakeSetFireMode #55 0x0003
    endif
    end
  endevent
  event 15 0x0037
    if
      cond ssNpcIsAlive 0x0037
    then
      ssNpcFakeSetFireMode #55 0x0001
      ssVarSet #6 0x0001
      ssTimerSet #2 0x0050
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssNpcIsAlive 0x0037
    then
      if
        cond ssVarIsEqual 0x0003 0x0000
        cond ssVarIsEqual 0x0006 0x0001 /and
      then
        ssNpcFakeSetTarget #55 0x0038
        ssVarSet #6 0x0000
        ssVarSet #3 0x0001
      endif
      if
        cond ssVarIsEqual 0x0003 0x0001
        cond ssVarIsEqual 0x0006 0x0001 /and
      then
        ssNpcFakeSetTarget #55 0x0039
        ssVarSet #6 0x0000
        ssVarSet #3 0x0002
      endif
      if
        cond ssVarIsEqual 0x0003 0x0002
        cond ssVarIsEqual 0x0006 0x0001 /and
      then
        ssNpcFakeSetTarget #55 0x003A
        ssVarSet #6 0x0000
        ssVarSet #3 0x0000
      endif
      if
        cond ssVarIsEqual 0x0003 0x0009
        cond ssVarIsEqual 0x0006 0x0001 /and
      then
        ssNpcFakeSetTarget #55 0x003D
        ssVarSet #6 0x0000
        ssVarSet #3 0x0009
      endif
      ssNpcFakeSetFireMode #55 0x0003
    endif
    end
  endevent
  event 8 0x0006
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x00EB #8
    else
      ssXARadio 0x00EB #0
    endif
    end
  endevent
  event 8 0x0007
    ssVarSet #1 0x0009
    ssVarSet #2 0x0009
    ssVarSet #3 0x0009
    end
  endevent
  event 3 0x001D
    ssBoxDisable #29
    ssTimerSet #6 0x0000
    ssGobjDamage #8 0x03E8
    ssGobjDamage #8 0x03E8
    ssGobjDamage #119 0x03E8
    ssGobjDamage #119 0x03E8
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssTimerSet #6 0x0000
    ssXARadio 0x00EB #0
    end
  endevent
  event 3 0x001F
    ssBoxDisable #31
    ssTimerSet #6 0x0000
    ssGobjDamage #8 0x03E8
    ssGobjDamage #8 0x03E8
    ssGobjDamage #119 0x03E8
    ssGobjDamage #119 0x03E8
    end
  endevent
  event 3 0x0020
    ssBoxDisable #32
    ssTimerSet #6 0x0000
    ssXARadio 0x00EB #0
    end
  endevent
  leftover 0x00018400
endscript

script CASTLETERROR
  flags 0x00090B01
  data 0x0046 0x0047 0x0048 0x002F 0x0033 0x0037 0x0092 0x0093 0x0091 0x0000 0x0000 0x0000
  start 0x1AC
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssBoxDisable #23
      ssXARadio 0x0115 #0
      ssVarSet #9 0x0001
      ssBoxEnable #69
      ssBoxDisable #76
      ssBoxDisable #75
      ssNpcDisable #47
      ssNpcDisable #51
      ssNpcDisable #55
      ssVarSet #10 0x0001
      ssVarSet 0x8007 #2
    endif
    if
      cond ssNpcIsDead 0x8306 /all
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssBoxDisable #23
      ssXARadio 0x0115 #0
      ssVarSet #9 0x0001
      ssBoxEnable #69
      ssBoxDisable #76
      ssBoxDisable #75
      ssNpcDisable #47
      ssNpcDisable #51
      ssNpcDisable #55
      ssVarSet #10 0x0001
      ssVarSet 0x8007 #2
    endif
    end
  endevent
  event 5 0x0115
    ssCmd08 #4 0x0001
    ssScriptDisable #10
    end
  endevent
  event 3 0x004C
    ssBoxEnable #23
    ssVarSet 0x8007 #1
    ssNpcFakeSetFireMode #47 0x0001
    ssNpcFakeSetFireMode #51 0x0001
    ssNpcFakeSetFireMode #55 0x0001
    ssGobjSetDisableNever #47 0x0000
    ssGobjSetDisableNever #51 0x0000
    ssGobjSetDisableNever #55 0x0000
    ssGobjDisable #47
    ssGobjDisable #51
    ssGobjDisable #55
    ssScriptDisable #10
    end
  endevent
  event 3 0x004B
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssVarSet 0x8007 #0
      ssScriptEnable #10
      ssGobjSetDisableNever #47 0x0001
      ssGobjSetDisableNever #51 0x0001
      ssGobjSetDisableNever #55 0x0001
      ssGobjEnable #47
      ssGobjEnable #51
      ssGobjEnable #55
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssVarSet 0x8007 #2
      ssGobjSetDisableNever #47 0x0000
      ssGobjSetDisableNever #51 0x0000
      ssGobjSetDisableNever #55 0x0000
      ssScriptDisable #11
    endif
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssGobjDamage #119 0x03E8
    ssGobjDamage #119 0x03E8
    end
  endevent
  leftover 0x00000000
endscript

script ELLISBUFFER
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssTimerSet #0 0x0028
    ssTimerSet #1 0x00A0
    ssNpcSetFireMode #8 0x0001
    ssScriptDisable #0
    end
  endevent
  event 8 0x0000
    ssNpcTeleportToPoint #8 0x000C
    ssVarSet 0x8001 #2
    end
  endevent
  event 8 0x0001
    ssNpcRun #8 0x0001
    ssVarSet 0x8002 #5
    ssScriptDisable #12
    end
  endevent
  leftover 0x00000000
endscript

script MOVETHETRUCKS
  flags 0x01040701
  data 0x008D 0x008E 0x008F 0x0090 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 1 +99
  event 1 0x0000
    ssGobjHide #120
    ssGobjHide #121
    ssGobjHide #122
    ssGobjHide #123
    ssGobjHide #124
    ssGobjHide #125
    ssGobjSetDisableNever 0x8400 #1
    end
  endevent
  event 16 0x0000
    ssGobjSetDisableNever 0x8400 #1
    ssDo #2
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssCmd4C #60 0x0077
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssCmd4C #60 0x0078
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
    then
      ssCmd4C #60 0x0079
    endif
    if
      cond ssVarIsEqual 0x0005 0x0003
    then
      ssCmd4C #60 0x007A
    endif
    if
      cond ssVarIsEqual 0x0005 0x0004
    then
      ssCmd4C #60 0x007B
    endif
    if
      cond ssVarIsEqual 0x0005 0x0005
    then
      ssCmd4C #60 0x007C
    endif
    if
      cond ssVarIsEqual 0x0005 0x0006
    then
      ssCmd4C #60 0x007D
    endif
    if
      cond ssVarIsEqual 0x0005 0x000A
    then
      ssCmd4C #58 0x0077
    endif
    if
      cond ssVarIsEqual 0x0005 0x000B
    then
      ssCmd4C #58 0x0078
    endif
    if
      cond ssVarIsEqual 0x0005 0x000C
    then
      ssCmd4C #58 0x0079
    endif
    if
      cond ssVarIsEqual 0x0005 0x000D
    then
      ssCmd4C #58 0x007A
    endif
    if
      cond ssVarIsEqual 0x0005 0x000E
    then
      ssCmd4C #58 0x007B
    endif
    if
      cond ssVarIsEqual 0x0005 0x000F
    then
      ssCmd4C #58 0x007C
    endif
    if
      cond ssVarIsEqual 0x0005 0x0010
    then
      ssCmd4C #58 0x007D
    endif
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssGobjShow #119
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x0077
      ssGobjEnable 0x8400
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssGobjHide #119
      ssGobjShow #120
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x0078
      ssGobjEnable 0x8400
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
      ssGobjHide #120
      ssGobjShow #121
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x0079
      ssGobjEnable 0x8400
    endif
    if
      cond ssVarIsEqual 0x0006 0x0003
    then
      ssGobjHide #121
      ssGobjShow #122
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007A
      ssGobjEnable 0x8400
    endif
    if
      cond ssVarIsEqual 0x0006 0x0004
    then
      ssGobjHide #122
      ssGobjShow #123
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007B
      ssGobjEnable 0x8400
    endif
    if
      cond ssVarIsEqual 0x0006 0x0005
    then
      ssGobjHide #123
      ssGobjShow #124
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007C
      ssGobjEnable 0x8400
    endif
    if
      cond ssVarIsEqual 0x0006 0x0006
    then
      ssGobjHide #124
      ssGobjShow #125
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007D
      ssGobjEnable 0x8400
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssGobjSetActivationDist #119
      ssGobjSetDisableNever #119 0x0001
      ssVarSet #6 0x0000
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x0077
      ssGobjEnable 0x8400
      ssGobjEnable #119
      ssCmd4D #58
      ssCmd4C #60 0x0077
      ssVarSet #5 0x0000
      ssVarSet 0x8003 #0
      ssVarSet 0x8001 #0
    endif
    if
      cond ssVarIsEqual 0x8001 0x0002
    then
      ssGobjSetActivationDist #120
      ssGobjSetDisableNever #120 0x0001
      ssNpcGetHitpointsFcn #119
      ssVarSetPoint@97 #4
      ssNpcSetHitpoints #120 0x2004
      ssGobjSetDisableNever #119 0x0000
      ssGobjDisable #119
      ssGobjHide #119
      ssVarSet #6 0x0001
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x0078
      ssGobjEnable 0x8400
      ssGobjShow #120
      ssGobjEnable #120
      ssScriptDisable #0
      ssCmd4D #58
      ssCmd4C #60 0x0078
      ssVarSet #5 0x0001
      ssVarSet 0x8003 #1
      ssVarSet 0x8001 #0
    endif
    if
      cond ssVarIsEqual 0x8001 0x0003
    then
      ssGobjSetActivationDist #121
      ssGobjSetDisableNever #121 0x0001
      ssNpcGetHitpointsFcn #120
      ssVarSetPoint@97 #4
      ssNpcSetHitpoints #121 0x2004
      ssGobjSetDisableNever #120 0x0000
      ssGobjDisable #120
      ssGobjHide #120
      ssVarSet #6 0x0002
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x0079
      ssGobjEnable 0x8400
      ssGobjShow #121
      ssGobjEnable #121
      ssCmd4D #58
      ssCmd4C #60 0x0079
      ssVarSet #5 0x0002
      ssVarSet 0x8003 #2
      ssVarSet 0x8001 #0
    endif
    if
      cond ssVarIsEqual 0x8001 0x0004
    then
      ssGobjSetActivationDist #122
      ssGobjSetDisableNever #122 0x0001
      ssNpcGetHitpointsFcn #121
      ssVarSetPoint@97 #4
      ssNpcSetHitpoints #122 0x2004
      ssGobjSetDisableNever #121 0x0000
      ssGobjDisable #121
      ssGobjHide #121
      ssVarSet #6 0x0003
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007A
      ssGobjEnable 0x8400
      ssGobjShow #122
      ssGobjEnable #122
      ssCmd4D #58
      ssCmd4C #60 0x007A
      ssVarSet #5 0x0003
      ssVarSet 0x8003 #3
      ssVarSet 0x8004 #1
      ssVarSet 0x8001 #0
    endif
    if
      cond ssVarIsEqual 0x8001 0x0005
    then
      ssGobjSetActivationDist #123
      ssGobjSetDisableNever #123 0x0001
      ssVarSet #5 0x0004
      ssNpcGetHitpointsFcn #122
      ssVarSetPoint@97 #4
      ssNpcSetHitpoints #123 0x2004
      ssGobjSetDisableNever #122 0x0000
      ssGobjDisable #122
      ssGobjHide #122
      ssVarSet #6 0x0004
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007B
      ssGobjEnable 0x8400
      ssGobjShow #123
      ssGobjEnable #123
      ssCmd4D #58
      ssCmd4C #60 0x007B
      ssVarSet 0x8003 #4
      ssVarSet 0x8005 #1
      ssVarSet 0x8001 #0
    endif
    if
      cond ssVarIsEqual 0x8001 0x0006
    then
      ssGobjSetActivationDist #124
      ssGobjSetDisableNever #124 0x0001
      ssNpcGetHitpointsFcn #123
      ssVarSetPoint@97 #4
      ssNpcSetHitpoints #124 0x2004
      ssGobjSetDisableNever #123 0x0000
      ssGobjDisable #123
      ssGobjHide #123
      ssVarSet #6 0x0005
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007C
      ssGobjEnable 0x8400
      ssGobjShow #124
      ssGobjEnable #124
      ssCmd4D #58
      ssCmd4C #60 0x007C
      ssVarSet #5 0x0005
      ssVarSet 0x8003 #5
      ssVarSet 0x8001 #0
    endif
    if
      cond ssVarIsEqual 0x8001 0x0007
    then
      ssGobjSetActivationDist #125
      ssGobjSetDisableNever #125 0x0001
      ssNpcGetHitpointsFcn #124
      ssVarSetPoint@97 #4
      ssNpcSetHitpoints #125 0x2004
      ssGobjSetDisableNever #124 0x0000
      ssGobjDisable #124
      ssGobjHide #124
      ssVarSet #6 0x0006
      ssGobjShow 0x8400
      ssCmd41 0x8400 0x007D
      ssGobjEnable 0x8400
      ssGobjShow #125
      ssGobjEnable #125
      ssCmd4D #58
      ssCmd4C #60 0x007D
      ssVarSet #5 0x0006
      ssVarSet 0x8003 #6
      ssVarSet 0x8001 #0
    endif
    end
  endevent
  event 8 0x0000
    ssCmd08 #0 0x0001
    end
  endevent
  event 21 0x0077
    ssNpcWalk #8 0x0000
    ssNpcRun #8 0x0001
    ssVarSet 0x8002 #3
    ssBoxDisable #81
    ssScriptEnable #10
    ssTimerSet #0 0x0078
    if
      cond ssGabeIsNear 0x0008 0x0064
    then
      ssXAPlayGobjLow 0x0095 #8
    endif
    if
      cond ssGabeIsNear 0x0008 0x0064 /not
    then
      ssXARadio 0x0095 #0
    endif
    ssCmd4D #60
    ssCmd4C #58 0x0077
    ssVarSet #5 0x000A
    end
  endevent
  event 21 0x0078
    ssScriptDisable #0
    ssNpcWalk #8 0x0000
    ssNpcRun #8 0x0001
    ssCmd4D #60
    ssCmd4C #58 0x0078
    ssVarSet #5 0x000B
    end
  endevent
  event 21 0x0079
    ssCmd4D #60
    ssCmd4C #58 0x0079
    ssVarSet #5 0x000C
    end
  endevent
  event 21 0x007A
    ssCmd4D #60
    ssCmd4C #58 0x007A
    ssVarSet #5 0x000D
    end
  endevent
  event 21 0x007B
    ssVarSet 0x8002 #15
    ssCmd4D #60
    ssCmd4C #58 0x007B
    ssVarSet #5 0x000E
    end
  endevent
  event 21 0x007C
    ssCmd4D #60
    ssCmd4C #58 0x007C
    ssVarSet #5 0x000F
    end
  endevent
  event 21 0x007D
    ssCmd4D #60
    ssCmd4C #58 0x007D
    ssVarSet #5 0x0010
    ssScriptEnable #3
    end
  endevent
  event 3 0x0045
    ssBoxDisable #69
    ssXARadio 0x00D9 #0
    ssBoxEnable #11
    ssBoxEnable #10
    ssBoxEnable #13
    ssBoxEnable #12
    ssNpcStop #8
    ssCmd08 #0 0x0002
    ssCheckpoint #0
    ssScriptEnable #12
    end
  endevent
  tail 0x0007
  leftover 0x2DFD38FD
endscript

script ELLISMOVEMENTE
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssTimerSet #1 0x000A
    end
  endevent
  event 8 0x0001
    ssVarSet 0x8001 #5
    ssNpcCrouch #8 0x0000
    ssNpcForcePath #8 0x001E
    ssNpcRun #8 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8002 0x000F
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0021
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0010
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0030
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0011
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0024
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0012
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x002D
      ssNpcRun #8 0x0001
    endif
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x001E
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0021
    then
      ssDo #1
    endif
    if
      cond ssDATAIsEqual 0x0030
    then
      ssDo #2
    endif
    if
      cond ssDATAIsEqual 0x0024
    then
      ssDo #4
    endif
    if
      cond ssDATAIsEqual 0x002D
    then
      ssDo #5
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x0126 #8
    else
      ssXARadio 0x0126 #0
    endif
    end
  endevent
  event 5 0x0126
    ssCmd08 #0 0x0006
    end
  endevent
  event 11 0x0001
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
    else
    endif
    end
  endevent
  event 11 0x0002
    ssNpcCrouch #8 0x0001
    end
  endevent
  event 11 0x0004
    ssVarSet 0x8002 #18
    end
  endevent
  event 8 0x0000
    ssGobjDamage #8 0x03E8
    ssGobjDamage #8 0x03E8
    ssGobjDamage #125 0x03E8
    ssGobjDamage #125 0x03E8
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssBoxEnable #21
    ssTimerSet #0 0x0000
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    ssGobjDamage #8 0x03E8
    ssGobjDamage #8 0x03E8
    ssGobjDamage #125 0x03E8
    ssGobjDamage #125 0x03E8
    end
  endevent
  event 11 0x0005
    ssNpcCrouch #8 0x0001
    ssNpcSetCoverFire #8 0x0001
    ssNpcSetFireMode #8 0x0003
    end
  endevent
  leftover 0x03E826FD
endscript

script ELLISMOVEMENTD
  flags 0x05000301
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0
  timerpad 0x4752
  start event 2 +32
  event 1 0x0000
    ssTimerSet #4 0x000A
    end
  endevent
  event 8 0x0004
    ssNpcForcePath #8 0x0019
    ssNpcRun #8 0x0001
    ssVarSet 0x8001 #4
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssNpcTargetIsLOS 0x004F /not,and
    then
      ssVarSet #0 0x0058
      ssNpcSetTarget #79 0x007A
      ssNpcSetTargetHitProbability #79 0x0003
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssNpcTargetIsLOS 0x0050 /not,and
    then
      ssVarSet #0 0x0058
      ssNpcSetTarget #80 0x007A
      ssNpcSetTargetHitProbability #80 0x0003
    endif
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0019
    then
      if
        cond ssBoxIsInUse 0x005E
      then
        ssNpcEnable #79
        ssGobjSetDisableNever #79 0x0001
        ssGobjSetActivationDist #79
        ssNpcForcePath #79 0x000F
        ssNpcSetFireMode #79 0x0003
        ssNpcSetTarget #79 0x0008
        ssNpcSetTarget #8 0x004F
        ssNpcSetHitpoints #79 0x01F4
        ssNpcSetFireMode #8 0x0000
        ssTimerSet #3 0x012C
      endif
      if
        cond ssBoxIsInUse 0x005E /not
      then
        ssNpcEnable #80
        ssGobjSetDisableNever #80 0x0001
        ssGobjSetActivationDist #80
        ssNpcForcePath #80 0x000D
        ssNpcSetFireMode #80 0x0003
        ssNpcSetTarget #80 0x0008
        ssNpcSetTarget #8 0x0050
        ssNpcSetHitpoints #80 0x01F4
        ssNpcSetFireMode #8 0x0000
        ssTimerSet #3 0x012C
      endif
    endif
    if
      cond ssDATAIsEqual 0x001A
    then
      ssScriptEnable #9
      ssNpcSetTarget #8 0x000E
      ssGobjLookAt #8 0x000E
      ssNpcChangeWeapon #8 0x0000
      ssNpcCrouch #8 0x0001
      ssNpcCASAction #8 0x0054
      ssNpcSetFireMode #8 0x0001
      ssTimerSet #0 0x0320
    endif
    if
      cond ssDATAIsEqual 0x001C
    then
      ssNpcStop #8
    endif
    end
  endevent
  event 9 0x004F
    ssVarSet #1 0x0001
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x01F8 #8
    endif
    ssNpcCrouch #79 0x0001
    end
  endevent
  event 9 0x0050
    ssVarSet #2 0x0001
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x01F8 #8
    endif
    ssNpcCrouch #80 0x0001
    end
  endevent
  event 8 0x0003
    ssNpcSetHeadShot #79 0x0001
    ssNpcSetTargetHitProbability #79 0x0003
    ssNpcSetHeadShot #80 0x0001
    ssNpcSetTargetHitProbability #80 0x0003
    end
  endevent
  event 40 0x004F
    ssDo #0
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x00AE #8
    endif
    end
  endevent
  event 40 0x0050
    ssDo #0
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x00AE #8
    endif
    end
  endevent
  event 11 0x0000
    ssNpcCrouch #8 0x0000
    ssNpcForcePath #8 0x001A
    ssNpcRun #8 0x0001
    ssBoxEnable #28
    ssBoxEnable #26
    ssBoxEnable #27
    ssCmd08 #0 0x0005
    end
  endevent
  event 8 0x0000
    ssScriptEnable #7
    ssBoxDisable #28
    ssBoxDisable #26
    ssBoxDisable #27
    ssNpcCASAction #8 0x0094
    ssNpcCrouch #8 0x0000
    ssNpcChangeWeapon #8 0x0009
    ssNpcSetFireMode #8 0x0000
    ssNpcSetTargetNormal #8
    ssNpcRun #8 0x0001
    ssNpcForcePath #8 0x001C
    ssTimerSet #1 0x0005
    ssBoxDisable #17
    ssBoxDisable #54
    ssGobjHide #13
    ssGobjHide #14
    ssGobjHide #45
    ssGobjHide #91
    end
  endevent
  event 8 0x0001
    ssCmd08 #4 0x0005
    ssScriptEnable #14
    ssScriptDisable #15
    end
  endevent
  leftover 0x0004FE13
endscript

script ELLISMOVEMENTC
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4952
  start event 1 +2
  event 1 0x0000
    ssNpcCrouch #8 0x0000
    ssNpcForcePath #8 0x0016
    ssNpcRun #8 0x0001
    ssVarSet 0x8002 0x0063
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0016
    then
      if
        cond ssGabeIsNear 0x0008 0x003C
      then
        ssXAPlayGobjLow #105 0x0008
      else
        ssXARadio #105 0x0000
      endif
      ssNpcSetTarget #8 0x000C
      ssGobjLookAt #8 0x000C
      ssNpcChangeWeapon #8 0x0000
      ssNpcCrouch #8 0x0001
      ssNpcCASAction #8 0x0054
      ssNpcSetFireMode #8 0x0001
      ssTimerSet #0 0x0168
    endif
    end
  endevent
  event 5 0x0069
    ssCmd08 #0 0x0004
    end
  endevent
  event 8 0x0000
    ssNpcCASAction #8 0x0094
    ssNpcCrouch #8 0x0000
    ssNpcSetTargetNormal #8
    ssNpcChangeWeapon #8 0x0009
    ssNpcSetFireMode #8 0x0000
    ssVarSet #0 0x0001
    ssBoxDisable #5
    ssBoxDisable #16
    ssGobjHide #1
    ssGobjHide #11
    ssGobjHide #12
    ssGobjHide #44
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0004
      cond ssBoxIsInUse 0x005B /and
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssVarSet #0 0x0063
      ssDo #0
    endif
    if
      cond ssObjectiveIsCompleted 0x0004
      cond ssBoxIsInUse 0x005C /and
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssVarSet #0 0x0063
      ssDo #0
    endif
    if
      cond ssObjectiveIsCompleted 0x0004
      cond ssBoxIsInUse 0x005D /and
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssVarSet #0 0x0063
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    ssBoxDisable #1
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssCheckpoint #0
    ssNpcCrouch #8 0x0000
    ssScriptEnable #15
    ssScriptDisable #16
    end
  endevent
  leftover 0xFE0C2880
endscript

script SNIPEROVERBRIDGE
  flags 0x05FF0001
  timers 0 0 0 0 0
  start events +0
  event 1 0x0000
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x0156 #8
    else
      ssXARadio 0x0156 #0
    endif
    ssCmd08 #0 0x0003
    ssTimerSet #2 0x07D0
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssTimerSet #3 0x01F4
      ssTimerSet #4 0x03E8
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssVarSet 0x8000 #2
      ssBoxDisable #74
      ssBoxEnable #70
      ssBoxEnable #71
      ssBoxEnable #72
      ssBoxEnable #73
      ssDo #0
    endif
    if
      cond ssNpcIsDown 0x0059
      cond ssNpcIsInViewCone 0x0059 /not,and
      cond ssNpcIsActive 0x0059 /and
    then
      ssNpcDisable #89
    endif
    end
  endevent
  event 11 0x0000
    ssGobjSetActivationDist #89
    ssGobjSetDisableNever #89 0x0001
    ssNpcEnable #89
    ssNpcRun #89 0x0001
    ssNpcForcePath #89 0x0003
    ssNpcSetTarget #89 0x0008
    ssTimerSet #3 0x0000
    ssTimerSet #4 0x0000
    ssNpcSetVisibilityDistances 0x0FA0 0x0FA0
    ssBoxEnable #47
    end
  endevent
  event 8 0x0003
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x0117 #8
    else
      ssXARadio 0x00B2 #0
    endif
    end
  endevent
  event 8 0x0004
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x0047
    ssBoxDisable #71
    ssXARadio 0x00B2 #0
    end
  endevent
  event 3 0x0046
    ssBoxDisable #70
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x0049
    ssBoxDisable #73
    ssXARadio 0x00B2 #0
    end
  endevent
  event 3 0x0048
    ssBoxDisable #72
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x002F
    ssGobjSetActivationDist #89
    ssGobjSetDisableNever #89 0x0001
    ssNpcEnable #89
    end
  endevent
  event 4 0x002F
    ssGobjSetDisableNever #89 0x0000
    ssNpcDisable #89
    end
  endevent
  event 9 0x0059
    ssNpcCrouch #89 0x0001
    ssNpcSetTarget #89 0x0008
    ssNpcSetMissFire #89 0x0001
    ssNpcSetFireMode #89 0x0003
    ssTimerSet #0 0x04B0
    end
  endevent
  event 8 0x0000
    ssNpcSetMissFire #89 0x0000
    ssNpcSetHeadShot #89 0x0001
    ssNpcSetFireMode #89 0x0003
    end
  endevent
  event 40 0x0059
    ssVarSet 0x8009 #1
    ssCmd08 #4 0x0003
    ssBoxDisable #70
    ssBoxDisable #71
    ssBoxDisable #72
    ssBoxDisable #73
    ssBoxEnable #1
    ssBoxEnable #2
    ssBoxEnable #3
    ssBoxEnable #4
    ssNpcSetVisibilityDistances #0 0x0000
    ssBoxDisable #47
    ssGobjSetActivationDist #89
    ssGobjSetDisableNever #89 0x0000
    ssVarSet 0x8002 0x0058
    end
  endevent
  event 3 0x002D
    ssBoxDisable #45
    ssNpcSetTarget #89 0x003E
    end
  endevent
  event 3 0x002E
    ssBoxDisable #46
    ssNpcSetHeadShot #89 0x0000
    ssTimerSet #1 0x012C
    end
  endevent
  event 8 0x0001
    ssNpcSetMissFire #89 0x0000
    ssNpcSetHeadShot #89 0x0001
    ssNpcSetFireMode #89 0x0003
    end
  endevent
  tail 0x2DD9
  leftover 0x06D90001
endscript

script ELLISMOVEMENTB
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4556
  start event 2
  event 1 0x0000
    ssTimerSet #0 0x000A
    end
  endevent
  event 8 0x0000
    ssVarSet #0 0x0000
    ssVarSet 0x8001 #3
    ssVarSet 0x8002 #9
    end
  endevent
  event 16 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0009
    then
      ssVarSet 0x8002 0x0063
      ssScriptDisable #0
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0014
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0058
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssScriptDisable #17
      ssScriptEnable #16
      ssScriptDisable #18
    endif
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0014
    then
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0015
      ssNpcRun #8 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssScriptEnable #17
      ssNpcCrouch #8 0x0001
    endif
    end
  endevent
  tail 0x8002
  leftover 0x01000058
endscript

script ELLISMOVEMENTA
  flags 0x04050901
  data 0x007E 0x007F 0x0080 0x004B 0x004C 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 1 +137
  event 1 0x0000
    ssGobjHide 0x8300
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0004
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0002
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0006
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0003
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssScriptDisable #0
      ssNpcForcePath #8 0x000B
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0005
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssGobjSetDisableNever 0x8203 #1
      ssGobjSetActivationDist 0x8203
      ssNpcEnable 0x8203
      ssNpcSetAwareness 0x8203 #2
      ssNpcForcePath #8 0x000F
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0006
    then
      ssVarSet #7 0x0063
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0010
      ssNpcRun #8 0x0001
    endif
    if
      cond ssVarIsEqual 0x8002 0x0007
    then
      ssVarSet 0x8002 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcForcePath #8 0x0011
      ssNpcRun #8 0x0001
    endif
    if
      cond ssBoxIsInUse 0x0013
      cond ssNpcIsDead 0x8203 /and,all
      cond ssVarIsEqual 0x0005 0x0000 /and
      cond ssGabeIsNear 0x0008 0x0064 /and
    then
      ssBoxDisable #19
      ssVarSet #5 0x0063
      ssNpcCrouch #8 0x0000
      ssNpcRun #8 0x0001
      ssDo #0
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssGabeIsNear 0x0008 0x0064 /not,and
    then
      if
        cond ssNpcIsAlive 0x8203 /any
      then
        ssVarSet #7 0x0063
        ssGobjDamage #8 0x03E8
      endif
    endif
    if
      cond ssNpcIsDead 0x8203 /all
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0063
      ssNpcSetFireMode #8 0x0000
      ssNpcSetTargetNormal #8
    endif
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcCrouch #8 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcStop #8
      ssNpcSetFireMode #8 0x0000
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssVarSet #7 0x0001
      ssNpcSetFireMode #8 0x0003
      ssNpcSetTarget #8 0x0095
      ssBoxDisable #52
      ssNpcSetAwareness 0x8203 #2
      ssNpcSetTarget 0x8203 #8
      ssBoxDisable #52
    endif
    if
      cond ssDATAIsEqual 0x0010
    then
      ssNpcCrouch #8 0x0001
      ssNpcSetTarget #8 0x0002
      ssNpcChangeWeapon #8 0x0000
      ssNpcCASAction #8 0x0054
      ssNpcSetFireMode #8 0x0001
      ssTimerSet #0 0x003C
    endif
    if
      cond ssDATAIsEqual 0x0011
    then
      ssTimerSet #2 0x0032
      ssTimerSet #1 0x0035
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssGobjSetDisableNever 0x8203 #0
      ssGobjSetActivationDist 0x8203
      ssScriptDisable #0
      ssNpcSetFireMode #8 0x0000
      ssVarSet #6 0x0063
      ssVarSet 0x8002 #6
      if
        cond ssNpcIsAlive 0x0082
      then
        if
          cond ssGabeIsNear 0x0008 0x0050
        then
          ssXAPlayGobjLow 0x00EC #8
        else
          ssXARadio 0x00EC #0
        endif
      endif
    endif
    end
  endevent
  event 8 0x0000
    ssNpcCASAction #8 0x0094
    ssNpcCrouch #8 0x0000
    ssNpcChangeWeapon #8 0x0009
    ssNpcSetFireMode #8 0x0000
    ssNpcSetTargetNormal #8
    ssGobjShow #9
    ssNpcWalk #8 0x0000
    ssNpcRun #8 0x0001
    ssVarSet 0x8002 #7
    end
  endevent
  event 8 0x0002
    ssGobjShow 0x8300
    end
  endevent
  event 8 0x0001
    ssGobjHide #9
    ssGobjDamage 0x8300 0x03E8
    ssGobjDamage 0x8300 0x03E8
    end
  endevent
  tail 0x0001
  leftover 0x0005FE10
endscript

script UNDERTHEBRIDGE
  flags 0x01020301
  data 0x004D 0x004E 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start event 4 +3
  event 1 0x0000
    ssVarSetRandom #2 0x0001
    ssTimerSet #0 0x0006
    ssBoxDisable #82
    ssBoxDisable #83
    ssBoxDisable #84
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssNpcEnable #77
      ssBoxDisable #44
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssNpcEnable #78
      ssBoxDisable #43
    endif
    end
  endevent
  event 3 0x002B
    if
      cond ssNpcIsDown 0x004D /not
    then
      ssNpcSetAwareness #77 0x0002
      ssNpcSetFireMode #77 0x0003
      ssNpcEnable #77
    endif
    end
  endevent
  event 4 0x002B
    ssNpcDisable #77
    end
  endevent
  event 3 0x002C
    if
      cond ssNpcIsDown 0x004E /not
    then
      ssNpcSetAwareness #78 0x0002
      ssNpcSetFireMode #78 0x0003
      ssNpcEnable #78
    endif
    end
  endevent
  event 4 0x002C
    ssNpcDisable #78
    end
  endevent
  event 10 0x002E
    ssGobjMessage #0 0x0012
    ssGobjHide #90
    ssGobjHide #15
    ssVarSet 0x8008 #1
    ssCmd08 #4 0x0004
    end
  endevent
  event 13 0x000F
    if
      cond ssObjectiveIsCompleted 0x0004 /not
    then
      ssGobjDamage #90 0x03E8
      ssCmd08 #2 0x0004
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8200 /all
    then
      ssScriptDisable #20
    endif
    end
  endevent
  leftover 0xC30CFF00
endscript

script ACTIVATION
  flags 0x020F1101
  data 0x0043 0x0044 0x0045 0x0046 0x0047 0x0048 0x0049 0x004A 0x0044 0x0045 0x0046 0x0047 0x0048 0x004B 0x004C 0x0000 0x0000 0x0000
  timers 0 0
  start event 18 +5
  event 1 0x0000
    ssBoxDisable #78
    ssBoxDisable #47
    ssNpcSetTarget 0x8800 #62
    end
  endevent
  event 16 0x0000
    ssNpcSetTarget 0x8800 #62
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x830A /all
      cond ssVarIsEqual 0x000F 0x0000 /and
    then
      ssVarSet #15 0x0001
      ssNpcEnable 0x8208
      ssBoxEnable #78
    endif
    if
      cond ssNpcIsDown 0x003F
      cond ssNpcIsInViewCone 0x003F /not,and
      cond ssNpcIsActive 0x003F /and
    then
      ssNpcDisable #63
    endif
    if
      cond ssNpcIsDown 0x0040
      cond ssNpcIsInViewCone 0x0040 /not,and
      cond ssNpcIsActive 0x0040 /and
    then
      ssNpcDisable #64
    endif
    if
      cond ssNpcIsDown 0x0041
      cond ssNpcIsInViewCone 0x0041 /not,and
      cond ssNpcIsActive 0x0041 /and
    then
      ssNpcDisable #65
    endif
    if
      cond ssNpcIsDown 0x0042
      cond ssNpcIsInViewCone 0x0042 /not,and
      cond ssNpcIsActive 0x0042 /and
    then
      ssNpcDisable #66
    endif
    if
      cond ssNpcIsDown 0x0043
      cond ssNpcIsInViewCone 0x0043 /not,and
      cond ssNpcIsActive 0x0043 /and
    then
      ssNpcDisable #67
    endif
    if
      cond ssNpcIsDown 0x0044
      cond ssNpcIsInViewCone 0x0044 /not,and
      cond ssNpcIsActive 0x0044 /and
    then
      ssNpcDisable #68
    endif
    if
      cond ssNpcIsDown 0x0045
      cond ssNpcIsInViewCone 0x0045 /not,and
      cond ssNpcIsActive 0x0045 /and
    then
      ssNpcDisable #69
    endif
    if
      cond ssNpcIsDown 0x0046
      cond ssNpcIsInViewCone 0x0046 /not,and
      cond ssNpcIsActive 0x0046 /and
    then
      ssNpcDisable #70
    endif
    if
      cond ssNpcIsDown 0x0047
      cond ssNpcIsInViewCone 0x0047 /not,and
      cond ssNpcIsActive 0x0047 /and
    then
      ssNpcDisable #71
    endif
    if
      cond ssNpcIsDown 0x0048
      cond ssNpcIsInViewCone 0x0048 /not,and
      cond ssNpcIsActive 0x0048 /and
    then
      ssNpcDisable #72
    endif
    if
      cond ssNpcIsDown 0x0049
      cond ssNpcIsInViewCone 0x0049 /not,and
      cond ssNpcIsActive 0x0049 /and
    then
      ssNpcDisable #73
    endif
    if
      cond ssNpcIsDown 0x004A
      cond ssNpcIsInViewCone 0x004A /not,and
      cond ssNpcIsActive 0x004A /and
    then
      ssNpcDisable #74
    endif
    if
      cond ssNpcIsDown 0x004B
      cond ssNpcIsInViewCone 0x004B /not,and
      cond ssNpcIsActive 0x004B /and
    then
      ssVarInc #16
      ssNpcDisable #75
    endif
    if
      cond ssNpcIsDown 0x004C
      cond ssNpcIsInViewCone 0x004C /not,and
      cond ssNpcIsActive 0x004C /and
    then
      ssVarInc #16
      ssNpcDisable #76
    endif
    if
      cond ssVarIsEqual 0x0010 0x0002
    then
      ssVarSet #16 0x0000
      ssBoxDisable #53
    endif
    end
  endevent
  event 3 0x0023
    if
      cond ssNpcIsDown 0x0043 /not
    then
      ssNpcEnable #67
    endif
    end
  endevent
  event 3 0x0022
    ssNpcEnable #67
    end
  endevent
  event 3 0x0021
    ssBoxDisable #33
    ssNpcSetAwareness #67 0x0002
    end
  endevent
  event 3 0x0008
    ssNpcEnable 0x830A
    end
  endevent
  event 3 0x0007
    ssNpcDisable 0x830A
    end
  endevent
  event 3 0x0024
    ssBoxDisable #36
    ssNpcCrouch #70 0x0001
    ssNpcDestinationPoint #70 0x0003
    end
  endevent
  event 9 0x0046
    if
      cond ssDATAIsEqual 0x0003
    then
      ssTimerSet #0 0x0050
    endif
    if
      cond ssDATAIsEqual 0x0008
    then
      ssTimerSet #1 0x0050
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcCrouch #70 0x0000
      ssNpcMoveNormal #70
    endif
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #70 0x0008
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #70 0x000D
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssNpcRun #71 0x0001
    ssNpcDestinationPoint #71 0x0004
    end
  endevent
  event 9 0x0047
    ssNpcMoveNormal #71
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssNpcRun #72 0x0001
    ssNpcDestinationPoint #72 0x0003
    end
  endevent
  event 9 0x0048
    ssNpcMoveNormal #72
    end
  endevent
  event 3 0x004E
    ssNpcEnable 0x8208
    end
  endevent
  event 3 0x004D
    ssNpcDisable 0x8208
    end
  endevent
  event 3 0x0028
    if
      cond ssNpcIsDown 0x0049 /not
    then
      ssNpcEnable #73
      ssNpcCrouch #73 0x0001
    endif
    end
  endevent
  event 4 0x0028
    ssNpcDisable #73
    end
  endevent
  event 3 0x0027
    ssBoxDisable #39
    ssNpcRun #73 0x0001
    ssNpcSetAwareness #73 0x0002
    end
  endevent
  event 3 0x002A
    if
      cond ssNpcIsDown 0x004A /not
    then
      ssNpcEnable #74
    endif
    end
  endevent
  event 4 0x002A
    ssNpcDisable #74
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssNpcRun #74 0x0001
    ssNpcSetAwareness #74 0x0002
    ssNpcDestinationPoint #74 0x0008
    end
  endevent
  event 3 0x0035
    ssNpcEnable 0x820D
    end
  endevent
  event 4 0x0035
    ssNpcDisable 0x820D
    end
  endevent
  event 3 0x0034
    ssBoxDisable #52
    ssNpcSetAwareness 0x820D #2
    end
  endevent
  leftover 0x06000001
endscript

script OPENINGFRACAS
  flags 0x05030401
  data 0x003F 0x0041 0x0042 0x0000
  timers 0 0 0 0 0
  start event 4 +21
  event 1 0x0000
    ssGobjSetDisableNever 0x8300 #1
    ssGobjSetActivationDist 0x8300
    ssNpcEnable 0x8300
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetTarget 0x8300 #62
    ssNpcSetMissFire 0x8300 #1
    ssTimerSet #3 0x003C
    ssNpcRun 0x8300 #1
    ssNpcForcePath #63 0x0002
    ssNpcForcePath #65 0x0008
    ssNpcForcePath #66 0x0012
    end
  endevent
  event 8 0x0003
    ssNpcSetMissFire 0x8300 #0
    end
  endevent
  event 9 0x003F
    ssNpcCrouch #63 0x0001
    end
  endevent
  event 9 0x0041
    ssNpcCrouch #65 0x0001
    ssNpcMoveNormal #65
    end
  endevent
  event 9 0x0042
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcSetTarget #8 0x0042
      ssNpcSetAwareness #8 0x0002
      ssNpcSetFireMode #8 0x0000
      ssNpcRun #66 0x0001
      ssNpcStop #66
      ssTimerSet #0 0x003C
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcStop #66
      ssTimerSet #1 0x003C
    endif
    if
      cond ssDATAIsEqual 0x001B
    then
      ssNpcStop #66
      ssTimerSet #2 0x003C
    endif
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #66 0x0015
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #66 0x001B
    end
  endevent
  event 8 0x0002
    ssNpcSetTarget #66 0x0008
    ssNpcSetFireMode #66 0x0003
    ssNpcSetTargetHitProbability #66 0x0003
    ssXAPlayGobjLow 0x01F9 #8
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8300 /all
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssGobjSetDisableNever 0x8300 #0
      ssGobjSetActivationDist 0x8300
      ssVarSet #3 0x0001
      ssTimerSet #4 0x0050
      ssNpcCrouch #8 0x0000
      ssXAPlayGobjLow 0x0212 #8
      ssNpcSetFireMode #8 0x0001
      ssCheckpoint #0
      ssVarSet 0x8001 #1
    endif
    end
  endevent
  event 8 0x0004
    ssVarSet 0x8002 #2
    ssGeneratorEnable #18
    ssGeneratorEnable #31
    ssGeneratorEnable #32
    ssBoxDisable #25
    ssBoxDisable #24
    ssNpcSetTargetNormal #8
    ssScriptEnable #0
    ssScriptDisable #22
    end
  endevent
  event 3 0x0019
    ssBoxDisable #25
    if
      cond ssGabeIsNear 0x0008 0x003C
    then
      ssXAPlayGobjLow 0x0173 #8
    else
      ssXARadio 0x0173 #0
    endif
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssGobjDamage #119 0x03E8
    ssGobjDamage #119 0x03E8
    ssGobjDamage #8 0x03E8
    ssGobjDamage #8 0x03E8
    end
  endevent
  tail 0x8300
  leftover 0x000219BF
endscript

script OBJECTIVEBUSINESS
  flags 0x04060B01
  data 0x0081 0x0082 0x0083 0x0084 0x0085 0x0086 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 18 +1
  event 1 0x0000
    ssGobjHide 0x8300
    ssGobjHide 0x8303
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
      ssVarSet #6 0x0063
      ssBoxDisable #11
      ssBoxDisable #10
      ssBoxDisable #13
      ssBoxDisable #12
      ssCmd08 #4 0x0002
      ssScriptDisable #19
      ssScriptEnable #18
    endif
    end
  endevent
  event 13 0x0080
    ssVarSet 0x800B #1
    ssGobjHide #2
    ssVarInc #6
    end
  endevent
  event 13 0x0082
    ssVarSet 0x800A #1
    ssGobjHide #3
    ssVarInc #6
    end
  endevent
  event 10 0x0029
    ssOnScreenTimerStart #8
    ssVarSet #8 0x0001
    ssVarSet #9 0x0001
    ssGobjShow #35
    ssCmd4B #0
    ssBoxDisable #68
    ssBoxDisable #56
    end
  endevent
  event 10 0x002B
    ssOnScreenTimerStart #8
    ssVarSet #8 0x0001
    ssVarSet #9 0x0001
    ssGobjShow #36
    ssCmd4B #0
    ssBoxDisable #68
    ssBoxDisable #56
    end
  endevent
  event 27 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssGobjShow 0x8300
      ssTimerSet #1 0x0003
      ssVarSet #9 0x0000
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssGobjShow 0x8303
      ssTimerSet #2 0x0003
      ssVarSet #10 0x0000
    endif
    ssVarSet #8 0x0000
    ssOnScreenTimerStop #0
    end
  endevent
  event 8 0x0001
    ssGobjHide #35
    ssGobjHide #36
    ssGobjDamage 0x8300 0x03E8
    ssGobjDamage 0x8300 0x03E8
    end
  endevent
  event 10 0x002A
    ssNpcInvulnerable #125
    ssOnScreenTimerStart #8
    ssVarSet #8 0x0001
    ssVarSet #10 0x0001
    ssCmd4B #0
    end
  endevent
  event 8 0x0002
    ssGobjDamage 0x8303 0x03E8
    ssGobjDamage 0x8303 0x03E8
    ssGobjHide #4
    ssGobjHide #37
    ssTimerSet #3 0x0028
    ssCmd08 #4 0x0007
    end
  endevent
  event 8 0x0003
    ssGobjEnable #10
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssXARadio 0x013B #0
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x000D
    ssBoxDisable #13
    ssXARadio 0x013B #0
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssCmd08 #2 0x0002
    end
  endevent
  event 3 0x0002
    ssBoxDisable #2
    ssXARadio 0x00FB #0
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    ssCmd08 #2 0x0004
    end
  endevent
  event 3 0x0004
    ssBoxDisable #4
    ssXARadio 0x00FB #0
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssCmd08 #2 0x0004
    end
  endevent
  event 4 0x001C
    ssBoxDisable #28
    ssXARadio 0x0118 #0
    end
  endevent
  event 4 0x001A
    ssBoxDisable #26
    ssCmd08 #2 0x0005
    end
  endevent
  event 4 0x001B
    ssBoxDisable #27
    ssCmd08 #2 0x0005
    end
  endevent
  leftover 0x00004552
endscript

script KEEPELLISALIVE
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssGobjSetActivationDist #8
    ssGobjSetDisableNever #8 0x0001
    ssNpcEnable #8
    ssNpcTeleportToPoint #8 0x0000
    ssNpcStop #8
    end
  endevent
  event 31 0x0008
    ssTimerSet #0 0x0028
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsDown 0x0008 /not
    then
      ssNpcSetHitpoints #8 0x01F4
    endif
    end
  endevent
  tail 0xFF00
  leftover 0x0008DF05
endscript

script MISCSUPPORT
  flags 0x00FF0001
  start events +0
  event 3 0x0009
    ssBoxDisable #9
    ssCheckpoint #0
    end
  endevent
  event 3 0x0006
    ssScriptEnable #11
    end
  endevent
  event 3 0x0052
    ssScriptEnable #20
    end
  endevent
  event 3 0x0053
    ssScriptEnable #20
    end
  endevent
  event 3 0x0054
    ssScriptEnable #20
    end
  endevent
  event 3 0x004A
    ssVarSet 0x8000 #1
    end
  endevent
  event 4 0x004A
    ssVarSet 0x8000 #0
    end
  endevent
  event 13 0x0077
    ssXAStop #0
    end
  endevent
  event 13 0x0078
    ssXAStop #0
    end
  endevent
  event 13 0x0079
    ssXAStop #0
    end
  endevent
  event 13 0x007A
    ssXAStop #0
    end
  endevent
  event 13 0x007B
    ssXAStop #0
    end
  endevent
  event 13 0x007C
    ssXAStop #0
    end
  endevent
  event 13 0x007D
    ssXAStop #0
    end
  endevent
  event 40 0x0008
    ssXAStop #0
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x04030501
  data 0x003F 0x0041 0x0042 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start 0xE8
  event 1 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #3 0x0001
      ssGobjEnable #96
      ssCmd4C #58 0x0077
      ssScriptEnable #19
    endif
    end
  endevent
  event 33 0x0060
    ssTimerSet #3 0x07D0
    ssTimerSet #0 0x012C
    ssXAPlay #16
    end
  endevent
  event 8 0x0000
    ssVarSet #4 0x0001
    ssNpcSetFireMode 0x8300 #1
    ssScriptEnable #22
    end
  endevent
  event 34 0x0060
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssTimerSet #0 0x0000
      ssNpcEnable 0x8300
      ssNpcTeleportToPoint #63 0x0002
      ssNpcTeleportToPoint #65 0x0005
      ssNpcTeleportToPoint #66 0x0008
      ssNpcSetFireMode 0x8300 #1
      ssScriptEnable #22
    endif
    ssXAStop #0
    ssTimerSet #2 0x002D
    ssTimerSet #1 0x0014
    end
  endevent
  event 8 0x0001
    ssNpcRun #8 0x0001
    ssVarSet 0x8002 #1
    end
  endevent
  event 8 0x0002
    ssNpcSetFireMode 0x8300 #0
    ssScriptDisable #26
    end
  endevent
  leftover 0x00000000
endscript

script DEBUGENDING
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssScriptDisable #8
    ssScriptEnable #24
    ssScriptEnable #21
    ssScriptEnable #23
    ssScriptEnable #13
    ssScriptEnable #1
    ssScriptEnable #25
    ssGabeTeleport #7 0x0029
    ssNpcTeleportToPoint #8 0x0021
    ssTimerSet #0 0x001E
    end
  endevent
  event 8 0x0000
    ssNpcCrouch #8 0x0000
    ssNpcForcePath #8 0x0030
    ssNpcRun #8 0x0001
    ssScriptEnable #5
    end
  endevent
  tail 0x5688
  leftover 0x02800021
endscript

script LEVEL
  flags 0x00000D01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x1E8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssBoxDisable #69
    ssBoxDisable #58
    ssBoxDisable #29
    ssBoxDisable #31
    ssBoxDisable #32
    ssBoxDisable #30
    ssBoxDisable #11
    ssBoxDisable #10
    ssBoxDisable #13
    ssBoxDisable #12
    ssBoxDisable #70
    ssBoxDisable #71
    ssBoxDisable #72
    ssBoxDisable #73
    ssBoxDisable #1
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssBoxDisable #28
    ssBoxDisable #26
    ssBoxDisable #27
    ssBoxDisable #22
    ssBoxDisable #21
    ssBoxDisable #20
    ssBoxDisable #87
    ssBoxDisable #23
    ssScriptEnable #8
    ssScriptEnable #24
    ssScriptEnable #21
    ssScriptEnable #23
    ssScriptEnable #13
    ssScriptEnable #1
    ssScriptEnable #25
    ssGobjSetDisableNever #47 0x0001
    ssGobjSetDisableNever #51 0x0001
    ssGobjSetDisableNever #55 0x0001
    ssGobjHide #35
    ssGobjHide #36
    ssGobjHide #37
    ssGobjHide #9
    ssGobjHide #11
    ssGobjHide #13
    ssVarSet #6 0x0000
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssScriptEnable #26
      ssVarSet #12 0x0001
    endif
    end
  endevent
  leftover 0x494D5F47
endscript
