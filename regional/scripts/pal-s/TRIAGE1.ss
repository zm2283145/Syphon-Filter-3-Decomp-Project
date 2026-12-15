; TRIAGE1.SS: 18 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCFACETEXTURES
  flags 0x00000401
  data 0x0000 0x0000 0x0000 0x0000
  start event 3 +43
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssVarSet #1 0x0005
    ssNpcSetTexture #101 0x0000
    ssNpcSetTexture #102 0x0001
    ssNpcSetTexture #103 0x0002
    end
  endevent
  event 6 0x0004
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSetTexture THIS #0
      ssVarInc #0
    endif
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
      ssVarSet #0 0x0000
    endif
    end
  endevent
  event 6 0x0003
    if
      cond ssVarIsEqual 0x0001 0x0005
    then
      ssNpcSetTexture THIS #5
      ssVarSet #1 0x0007
    endif
    if
      cond ssVarIsEqual 0x0001 0x0007
    then
      ssNpcSetTexture THIS #7
      ssVarSet #1 0x0005
    endif
    end
  endevent
  event 6 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssNpcSetTexture THIS #0
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssNpcSetTexture THIS #1
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0002
    then
      ssNpcSetTexture THIS #2
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0003
    then
      ssNpcSetTexture THIS #3
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0004
    then
      ssNpcSetTexture THIS #4
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0005
    then
      ssNpcSetTexture THIS #5
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0006
    then
      ssNpcSetTexture THIS #6
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0007
    then
      ssNpcSetTexture THIS #7
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0008
    then
      ssNpcSetTexture THIS #8
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0009
    then
      ssNpcSetTexture THIS #9
      ssVarInc #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x000A
    then
      ssNpcSetTexture THIS #10
      ssVarSet #3 0x0000
    endif
    end
  endevent
  tail 0x0003
  leftover 0x09430003
endscript

script SOUNDSCRIPT
  flags 0x00FF0001
  start events +0
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0013
    then
      ssCmd4C #5 0x005D
    endif
    if
      cond ssBoxIsInUse 0x0014
    then
      ssCmd4C #5 0x005E
    endif
    if
      cond ssBoxIsInUse 0x0015
    then
      ssCmd4C #5 0x005F
    endif
    if
      cond ssBoxIsInUse 0x0016
    then
      ssCmd4C #5 0x0060
    endif
    if
      cond ssBoxIsInUse 0x0017
    then
      ssCmd4C #5 0x0061
    endif
    if
      cond ssBoxIsInUse 0x0018
    then
      ssCmd4C #5 0x0062
    endif
    if
      cond ssBoxIsInUse 0x0019
    then
      ssCmd4C #5 0x0063
    endif
    if
      cond ssBoxIsInUse 0x001A
    then
      ssCmd4C #5 0x0064
    endif
    end
  endevent
  event 3 0x0013
    ssCmd4C #5 0x005D
    end
  endevent
  event 4 0x0013
    ssCmd4D #5
    end
  endevent
  event 3 0x0014
    ssCmd4C #5 0x005E
    end
  endevent
  event 4 0x0014
    ssCmd4D #5
    end
  endevent
  event 3 0x0015
    ssCmd4C #5 0x005F
    end
  endevent
  event 4 0x0015
    ssCmd4D #5
    end
  endevent
  event 3 0x0016
    ssCmd4C #5 0x0060
    end
  endevent
  event 4 0x0016
    ssCmd4D #5
    end
  endevent
  event 3 0x0017
    ssCmd4C #5 0x0061
    end
  endevent
  event 4 0x0017
    ssCmd4D #5
    end
  endevent
  event 3 0x0018
    ssCmd4C #5 0x0062
    end
  endevent
  event 4 0x0018
    ssCmd4D #5
    end
  endevent
  event 3 0x0019
    ssCmd4C #5 0x0063
    end
  endevent
  event 4 0x0019
    ssCmd4D #5
    end
  endevent
  event 3 0x001A
    ssCmd4C #5 0x0064
    end
  endevent
  event 4 0x001A
    ssCmd4D #5
    end
  endevent
  event 3 0x0012
    ssCmd4C #37 0x005B
    ssCmd4C #38 0x005C
    end
  endevent
  event 4 0x0012
    ssCmd4D #37
    ssCmd4D #38
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPS
  flags 0x020C1501
  data 0x004A 0x004B 0x004C 0x004D 0x004E 0x004F 0x0050 0x0051 0x001A 0x0065 0x0066 0x0067 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x2FC
  event 25 0x8C00
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000F 0x0000
    then
      ssVarSetRandom #12 0x000A
      ssVarInc #12
      ssDo #1
      ssVarSet #15 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssXAPlayLow 0x015B
    endif
    if
      cond ssVarIsEqual 0x000C 0x0002
    then
      ssXAPlayLow 0x016D
    endif
    if
      cond ssVarIsEqual 0x000C 0x0003
    then
      ssXAPlayLow 0x0134
    endif
    if
      cond ssVarIsEqual 0x000C 0x0004
    then
      ssXAPlayLow 0x016E
    endif
    if
      cond ssVarIsEqual 0x000C 0x0005
    then
      ssXAPlayLow 0x020C
    endif
    if
      cond ssVarIsEqual 0x000C 0x0006
    then
      ssXAPlayLow 0x014C
    endif
    if
      cond ssVarIsEqual 0x000C 0x0007
    then
      ssXAPlayLow 0x01F6
    endif
    if
      cond ssVarIsEqual 0x000C 0x0008
    then
      ssXAPlayLow 0x0196
    endif
    if
      cond ssVarIsEqual 0x000C 0x0009
    then
      ssXAPlayLow 0x0220
    endif
    if
      cond ssVarIsEqual 0x000C 0x000A
    then
      ssXAPlayLow 0x01B1
    endif
    end
  endevent
  event 40 0x8C00
    ssXAStop #0
    end
  endevent
  event 8 0x0000
    ssVarSet #15 0x0000
    end
  endevent
  event 6 0x0004
    ssVarSet #16 THIS
    end
  endevent
  event 6 0x0003
    ssVarSet #17 THIS
    end
  endevent
  event 6 0x0002
    ssVarSet #18 THIS
    end
  endevent
  event 6 0x0001
    ssVarSet #19 THIS
    end
  endevent
  event 6 0x0000
    ssVarSet #20 THIS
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
  event 40 0x2010
    ssXAStop #0
    end
  endevent
  event 40 0x2011
    ssXAStop #0
    end
  endevent
  event 40 0x2012
    ssXAStop #0
    end
  endevent
  event 40 0x2013
    ssXAStop #0
    end
  endevent
  event 40 0x2014
    ssXAStop #0
    end
  endevent
  leftover 0x00000000
endscript

script XAVALVE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    end
  endevent
  event 5 0x0040
    ssXAPlay #119
    end
  endevent
  event 5 0x0077
    ssXAPlay 0x00DF
    end
  endevent
  event 5 0x00DF
    ssXAPlay #1
    end
  endevent
  event 5 0x0001
    ssXAPlay 0x0082
    end
  endevent
  event 5 0x0082
    ssXAPlay #20
    end
  endevent
  event 5 0x0014
    ssXAPlay 0x01B0
    end
  endevent
  event 5 0x01B0
    ssXAPlay 0x0195
    end
  endevent
  event 5 0x0195
    ssXAPlay #38
    end
  endevent
  event 5 0x0026
    ssXAPlay 0x015B
    end
  endevent
  event 5 0x015B
    ssXAPlay 0x016D
    end
  endevent
  event 5 0x016D
    ssXAPlay 0x0134
    end
  endevent
  event 5 0x0134
    ssXAPlay 0x016E
    end
  endevent
  event 5 0x016E
    ssXAPlay 0x020C
    end
  endevent
  event 5 0x020C
    ssXAPlay 0x014C
    end
  endevent
  event 5 0x014C
    ssXAPlay 0x014D
    end
  endevent
  event 5 0x014D
    ssXAPlay 0x0196
    end
  endevent
  event 5 0x0196
    ssXAPlay 0x0220
    end
  endevent
  event 5 0x0220
    ssXAPlay 0x01B1
    end
  endevent
  event 5 0x01B1
    ssXAPlay 0x00D6
    end
  endevent
  event 5 0x00D6
    ssXAPlay #64
    end
  endevent
  tail 0x4158
  leftover 0x5F34315F
endscript

script ELSAACT3
  flags 0x04020A01
  data 0x0050 0x0051 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start event 6 +3
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x0010
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssTimerSet #2 0x0028
      ssVarSet #8 0x0002
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssGabeIsNear 0x0020 0x003C /and
    then
      ssNpcForcePath #32 0x000B
      ssVarSet #4 0x0002
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssGabeIsNear 0x0020 0x003C /and
    then
      ssNpcForcePath #32 0x000F
      ssVarSet #5 0x0002
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssGabeIsNear 0x0020 0x003C /and
    then
      ssNpcForcePath #32 0x0026
      ssVarSet #6 0x0002
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssGabeIsNear 0x0020 0x003C /and
    then
      ssVarSet #7 0x0002
      ssXAPlayGobj 0x0195 #32
      ssNpcFollowGabe #32 0x002A
    endif
    if
      cond ssGabeIsNear 0x0020 0x003C /not
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssXAPlayGobjLow 0x01B0 #32
      ssTimerSet #3 0x00C8
      ssVarSet #9 0x0001
    endif
    if
      cond ssGeneratorIsDead 0x0000
    then
      ssBoxEnable #16
    endif
    end
  endevent
  event 1 0x0000
    ssBoxEnable #17
    ssNpcMoveNormal #32
    ssNpcSetTargetNormal #32
    ssNpcForcePath #32 0x0005
    ssNpcSetAwareness #32 0x0002
    ssXAPlayGobjLow 0x01B0 #32
    ssTimerSet #0 0x0014
    ssBoxEnable #27
    ssBoxDisable #33
    ssBoxDisable #34
    end
  endevent
  event 16 0x0000
    ssNpcEnable #32
    ssNpcSetTargetNormal #32
    ssNpcForcePath #32 0x0005
    ssNpcSetAwareness #32 0x0002
    end
  endevent
  event 8 0x0003
    ssVarSet #9 0x0000
    end
  endevent
  event 8 0x0002
    ssCmd08 #4 0x0003
    ssCmd4D #37
    ssCmd4D #38
    ssGobjEnable #35
    end
  endevent
  event 9 0x0020
    if
      cond ssDATAIsEqual 0x0005
    then
      ssVarSet #4 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssVarSet #5 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssVarSet #6 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0026
    then
      ssVarSet #7 0x0001
    endif
    if
      cond ssDATAIsEqual 0x002A
    then
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssNpcEnable 0x8200
    ssNpcSetAwareness 0x8200 #2
    end
  endevent
  event 4 0x0011
    ssTimerSet #1 0x0064
    ssXAPlayGobjLow 0x01B0 #32
    end
  endevent
  event 3 0x001B
    ssGeneratorEnable #0
    end
  endevent
  event 3 0x0011
    ssTimerSet #1 0x0000
    end
  endevent
  event 8 0x0001
    ssCmd08 #2 0x0003
    end
  endevent
  leftover 0x00000000
endscript

script ELSAACT2
  flags 0x03030401
  data 0x004D 0x004E 0x004F 0x0000
  timers 0 0 0
  start event 5 +3
  event 1 0x0000
    ssBoxEnable #30
    ssNpcDisable #30
    ssVarSet 0x8002 #1
    ssBoxEnable #14
    ssBoxDisable #11
    ssBoxDisable #12
    ssTimerSet #2 0x0960
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x004D
      cond ssNpcIsDown 0x004E /and
      cond ssNpcIsDown 0x004F /and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssTimerSet #1 0x001E
      ssBoxDisable #13
      ssVarSet #3 0x0001
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssBoxIsInUse 0x001D /not
    then
      ssXARadio 0x0082 #1
    endif
    end
  endevent
  event 8 0x0001
    ssGobjEnable #87
    ssTimerSet #2 0x0000
    ssNpcDisable #30
    ssNpcEnable #32
    ssNpcStop #32
    ssNpcDisable 0x8300
    ssNpcDisable #31
    ssGobjEnable #87
    end
  endevent
  event 33 0x0057
    ssGabeTeleport #84 0x0014
    ssXAPlay #20
    end
  endevent
  event 34 0x0057
    ssXAStop #0
    ssScriptDisable #5
    ssCheckpoint #0
    ssScriptEnable #4
    end
  endevent
  event 3 0x000E
    ssNpcEnable #31
    ssNpcSetAwareness #31 0x0002
    ssNpcSetTarget #77 0x001F
    ssNpcSetTarget #78 0x001F
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetFireMode 0x8300 #0
    ssNpcSetFireMode #31 0x0000
    ssBoxEnable #13
    ssNpcEnable 0x8300
    ssNpcForcePath #77 0x0002
    ssNpcCrouch #77 0x0001
    ssNpcForcePath #78 0x0002
    ssNpcStop #79
    ssBoxDisable #14
    ssBoxDisable #32
    ssBoxDisable #33
    ssBoxDisable #34
    ssBoxDisable #35
    ssBoxDisable #36
    ssBoxDisable #37
    ssGeneratorBegone #1
    ssGeneratorBegone #2
    ssGeneratorBegone #3
    ssGeneratorBegone #4
    end
  endevent
  event 4 0x000D
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0000
    ssNpcDeath #31 0x0059
    end
  endevent
  event 7 0x004D
    ssNpcMoveNormal #79
    ssNpcForcePath #79 0x0004
    end
  endevent
  event 3 0x001E
    ssNpcSetTarget #77 0x001F
    ssNpcSetTargetHitProbability #77 0x0003
    ssNpcSetTarget #78 0x001F
    ssNpcSetTargetHitProbability #78 0x0003
    ssNpcSetTarget #79 0x0053
    ssNpcSetTargetHitProbability #79 0x0003
    end
  endevent
  tail 0x0003
  leftover 0x02810000
endscript

script GROUP1
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +3
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssScriptEnable #5
      ssVarInc #0
      ssScriptDisable #6
    endif
    end
  endevent
  event 1 0x0000
    ssCmd08 #0 0x0004
    ssCmd08 #0 0x000A
    ssCmd08 #0 0x0008
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjRadarBlink #3 0x0001
      ssGobjRadarBlink #7 0x0001
      ssGobjRadarBlink #9 0x0001
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssHARD 0x0000 /not
    then
      if
        cond ssObjectiveIsCompleted 0x0004 /not
      then
        ssGobjRadarBlink #3 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0008 /not
      then
        ssGobjRadarBlink #7 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x000A /not
      then
        ssGobjRadarBlink #9 0x0001
      endif
    endif
    end
  endevent
  event 10 0x0003
    ssCmd08 #4 0x0004
    ssGobjRadarBlink #3 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0009
    ssCmd08 #4 0x000A
    ssGobjRadarBlink #9 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0007
    ssCmd08 #4 0x0008
    ssGobjRadarBlink #7 0x0000
    ssVarInc #0
    end
  endevent
  leftover 0x08840009
endscript

script GROUP2
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +3
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssScriptEnable #5
      ssVarInc #0
      ssScriptDisable #7
    endif
    end
  endevent
  event 1 0x0000
    ssCmd08 #0 0x0005
    ssCmd08 #0 0x0007
    ssCmd08 #0 0x0009
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjRadarBlink #4 0x0001
      ssGobjRadarBlink #6 0x0001
      ssGobjRadarBlink #8 0x0001
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssHARD 0x0000 /not
    then
      if
        cond ssObjectiveIsCompleted 0x0005 /not
      then
        ssGobjRadarBlink #4 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0007 /not
      then
        ssGobjRadarBlink #6 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0009 /not
      then
        ssGobjRadarBlink #8 0x0001
      endif
    endif
    end
  endevent
  event 10 0x0004
    ssCmd08 #4 0x0005
    ssGobjRadarBlink #4 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0006
    ssCmd08 #4 0x0007
    ssGobjRadarBlink #6 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0008
    ssCmd08 #4 0x0009
    ssGobjRadarBlink #8 0x0000
    ssVarInc #0
    end
  endevent
  leftover 0x08840006
endscript

script GROUP3
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +3
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssScriptEnable #5
      ssVarInc #0
      ssScriptDisable #8
    endif
    end
  endevent
  event 1 0x0000
    ssCmd08 #0 0x0006
    ssCmd08 #0 0x0008
    ssCmd08 #0 0x0004
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjRadarBlink #3 0x0001
      ssGobjRadarBlink #5 0x0001
      ssGobjRadarBlink #7 0x0001
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssHARD 0x0000 /not
    then
      if
        cond ssObjectiveIsCompleted 0x0004 /not
      then
        ssGobjRadarBlink #3 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0006 /not
      then
        ssGobjRadarBlink #5 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0008 /not
      then
        ssGobjRadarBlink #7 0x0001
      endif
    endif
    end
  endevent
  event 10 0x0005
    ssCmd08 #4 0x0006
    ssGobjRadarBlink #5 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0007
    ssCmd08 #4 0x0008
    ssGobjRadarBlink #7 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0003
    ssCmd08 #4 0x0004
    ssGobjRadarBlink #3 0x0000
    ssVarInc #0
    end
  endevent
  leftover 0x08840007
endscript

script GROUP4
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +3
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssScriptEnable #5
      ssVarInc #0
      ssScriptDisable #9
    endif
    end
  endevent
  event 1 0x0000
    ssCmd08 #0 0x000A
    ssCmd08 #0 0x0008
    ssCmd08 #0 0x0005
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjRadarBlink #4 0x0001
      ssGobjRadarBlink #7 0x0001
      ssGobjRadarBlink #9 0x0001
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssHARD 0x0000 /not
    then
      if
        cond ssObjectiveIsCompleted 0x0005 /not
      then
        ssGobjRadarBlink #4 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0008 /not
      then
        ssGobjRadarBlink #7 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x000A /not
      then
        ssGobjRadarBlink #9 0x0001
      endif
    endif
    end
  endevent
  event 10 0x0009
    ssCmd08 #4 0x000A
    ssGobjRadarBlink #9 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0007
    ssCmd08 #4 0x0008
    ssGobjRadarBlink #7 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0004
    ssCmd08 #4 0x0005
    ssGobjRadarBlink #4 0x0000
    ssVarInc #0
    end
  endevent
  leftover 0x08840007
endscript

script GROUP5
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +3
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssScriptEnable #5
      ssVarInc #0
      ssScriptDisable #10
    endif
    end
  endevent
  event 1 0x0000
    ssCmd08 #0 0x0006
    ssCmd08 #0 0x0007
    ssCmd08 #0 0x0009
    if
      cond ssHARD 0x0000 /not
    then
      ssGobjRadarBlink #5 0x0001
      ssGobjRadarBlink #6 0x0001
      ssGobjRadarBlink #8 0x0001
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssHARD 0x0000 /not
    then
      if
        cond ssObjectiveIsCompleted 0x0006 /not
      then
        ssGobjRadarBlink #5 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0007 /not
      then
        ssGobjRadarBlink #6 0x0001
      endif
      if
        cond ssObjectiveIsCompleted 0x0009 /not
      then
        ssGobjRadarBlink #8 0x0001
      endif
    endif
    end
  endevent
  event 10 0x0005
    ssCmd08 #4 0x0006
    ssGobjRadarBlink #5 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0006
    ssCmd08 #4 0x0007
    ssGobjRadarBlink #6 0x0000
    ssVarInc #0
    end
  endevent
  event 10 0x0008
    ssCmd08 #4 0x0009
    ssGobjRadarBlink #8 0x0000
    ssVarInc #0
    end
  endevent
  leftover 0x08840006
endscript

script FINDTHEANTIDOTES
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssVarSetRandom 0x8000 #4
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssBoxEnable #1
      ssBoxEnable #7
      ssBoxEnable #5
      ssScriptEnable #6
      ssScriptDisable #11
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssBoxEnable #2
      ssBoxEnable #4
      ssBoxEnable #6
      ssScriptEnable #7
      ssScriptDisable #11
    endif
    if
      cond ssVarIsEqual 0x8000 0x0002
    then
      ssBoxEnable #3
      ssBoxEnable #5
      ssBoxEnable #1
      ssScriptEnable #8
      ssScriptDisable #11
    endif
    if
      cond ssVarIsEqual 0x8000 0x0003
    then
      ssBoxEnable #7
      ssBoxEnable #5
      ssBoxEnable #2
      ssScriptEnable #9
      ssScriptDisable #11
    endif
    if
      cond ssVarIsEqual 0x8000 0x0004
    then
      ssBoxEnable #3
      ssBoxEnable #4
      ssBoxEnable #6
      ssScriptEnable #10
      ssScriptDisable #11
    endif
    end
  endevent
  leftover 0x00000000
endscript

script ELSAACT01
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4C45
  start event 1
  event 0 0x0000
    if
      cond ssGabeIsNear 0x001E 0x0008
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssGobjEnable #33
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 33 0x0021
    ssGabeTeleport #85 0x0014
    ssNpcSetHeadAimingTarget #30 0x0053
    ssNpcSetFireMode #30 0x0001
    ssXAPlay #1
    end
  endevent
  event 8 0x0000
    end
  endevent
  event 34 0x0021
    ssXAStop #0
    ssCheckpoint #0
    ssScriptEnable #11
    ssScriptDisable #12
    end
  endevent
  tail 0x0008
  leftover 0x001E8D00
endscript

script ZONE4
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable #33
    end
  endevent
  event 3 0x0021
    ssGeneratorEnable #1
    end
  endevent
  event 4 0x0021
    ssGeneratorDisable #1
    end
  endevent
  leftover 0x00000000
endscript

script ZONE7
  flags 0x02000201
  data 0x0000 0x0000
  timers 0 0
  start event 1 +24
  event 1 0x0000
    ssVarSet #1 0x0000
    ssBoxEnable #34
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x001A 0x005A
      cond ssNpcIsActive 0x001A /not,and
    then
      ssNpcEnable #26
    endif
    if
      cond ssGabeIsNear 0x001A 0x005A /not
      cond ssNpcIsActive 0x001A /and
    then
      ssNpcDisable #26
    endif
    if
      cond ssVarIsEqual 0x8003 0x0002
    then
      ssGeneratorBegone #2
      ssBoxDisable #34
      ssScriptDisable #14
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #1 0x0063
      ssNpcForcePath #26 0x000D
      ssGeneratorEnable #2
    endif
    end
  endevent
  event 3 0x0022
    ssVarSet #0 0x0001
    end
  endevent
  event 4 0x0022
    ssVarSet #1 0x0000
    ssGeneratorDisable #2
    end
  endevent
  event 14 0x001A
    ssNpcMoveNormal #26
    end
  endevent
  event 9 0x001A
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcStop #26
      ssNpcCrouch #26 0x0001
      ssTimerSet #0 0x0028
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcStop #26
      ssNpcCrouch #26 0x0001
      ssTimerSet #1 0x0028
    endif
    end
  endevent
  event 8 0x0000
    ssDo #0
    end
  endevent
  event 8 0x0001
    ssDo #1
    end
  endevent
  event 11 0x0000
    ssNpcCrouch #26 0x0000
    ssNpcForcePath #26 0x000D
    end
  endevent
  event 11 0x0001
    ssNpcCrouch #26 0x0000
    ssNpcForcePath #26 0x0002
    end
  endevent
  tail 0x6942
  leftover 0x7544206F
endscript

script ACTIVATION
  flags 0x00041501
  data 0x0067 0x004A 0x004B 0x004C 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 18
  event 1 0x0000
    ssGobjHide #82
    ssGeneratorEnable #4
    ssGeneratorSetMaxActive #4 0x0003
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0065 0x005A
      cond ssNpcIsActive 0x0065 /not,and
    then
      ssNpcEnable #101
    endif
    if
      cond ssGabeIsNear 0x0065 0x005A /not
      cond ssNpcIsActive 0x0065 /and
    then
      ssNpcDisable #101
    endif
    if
      cond ssGabeIsNear 0x0066 0x005A
      cond ssNpcIsActive 0x0066 /not,and
    then
      ssNpcEnable #102
    endif
    if
      cond ssGabeIsNear 0x0066 0x005A /not
      cond ssNpcIsActive 0x0066 /and
    then
      ssNpcDisable #102
    endif
    if
      cond ssGabeIsNear 0x0067 0x0050
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsActive 0x0067 /not,and
    then
      ssNpcEnable #103
    endif
    if
      cond ssGabeIsNear 0x0067 0x0050 /not
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsActive 0x0067 /and
    then
      ssNpcDisable #103
    endif
    if
      cond ssNpcIsInViewCone 0x0065 /not
      cond ssNpcIsDown 0x0065 /and
      cond ssNpcIsActive 0x0065 /and
    then
      ssNpcDisable #101
    endif
    if
      cond ssNpcIsInViewCone 0x0066 /not
      cond ssNpcIsDown 0x0066 /and
      cond ssNpcIsActive 0x0066 /and
    then
      ssNpcDisable #102
    endif
    if
      cond ssNpcIsInViewCone 0x0067 /not
      cond ssNpcIsDown 0x0067 /and
      cond ssNpcIsActive 0x0067 /and
    then
      ssNpcDisable #103
    endif
    if
      cond ssGabeIsNear 0x0067 0x003C
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0013 0x0000 /and
    then
      ssNpcSetHeadShot #103 0x0001
      ssVarSet #19 0x0001
    endif
    if
      cond ssGabeIsNear 0x0067 0x003C /not
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssVarIsEqual 0x0013 0x0001 /and
    then
      ssNpcSetHeadShot #103 0x0000
      ssVarSet #19 0x0000
    endif
    if
      cond ssGabeIsNear 0x004A 0x005A
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsActive 0x004A /not,and
    then
      ssNpcEnable #74
    endif
    if
      cond ssGabeIsNear 0x004A 0x005A /not
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsActive 0x004A /and
    then
      ssNpcDisable #74
    endif
    if
      cond ssGabeIsNear 0x004B 0x005A
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsActive 0x004B /not,and
    then
      ssNpcEnable #75
    endif
    if
      cond ssGabeIsNear 0x004B 0x005A /not
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsActive 0x004B /and
    then
      ssNpcDisable #75
    endif
    if
      cond ssNpcIsDown 0x004A
      cond ssNpcIsDown 0x004B /and
      cond ssNpcIsDown 0x004C /and
      cond ssNpcIsDown 0x0067 /and
      cond ssVarIsEqual 0x000E 0x0000 /and
    then
      ssVarSet #14 0x0001
      ssVarInc #15
    endif
    if
      cond ssVarIsEqual 0x000F 0x0003
    then
      ssVarSet #16 0x0001
      ssVarSet #15 0x0064
      ssCmd1E #1 0x0001
      ssBoxDisable #31
    endif
    if
      cond ssVarIsEqual 0x0010 0x0000
      cond ssBoxIsInUse 0x000F /and
    then
      ssCmd1E #2 0x0001
      ssVarSet #16 0x0064
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssVarIsEqual 0x0010 0x0001 /and
    then
      ssScriptEnable #12
      ssVarSet #5 0x0001
    endif
    if
      cond ssVarIsEqual 0x0014 0x0001
    then
      ssVarSet #20 0x0000
      ssScriptEnable #13
      ssScriptEnable #14
    endif
    end
  endevent
  event 25 0x8400
    ssNpcSetAwareness 0x8400 #2
    ssNpcSetTarget 0x8400 0x0053
    end
  endevent
  event 3 0x0025
    ssGeneratorEnable #4
    ssGeneratorSetMaxActive #4 0x0003
    end
  endevent
  event 4 0x0025
    ssGeneratorDisable #4
    end
  endevent
  event 3 0x001D
    if
      cond ssObjectiveIsEnabled 0x0002 /not
    then
      ssXARadio #119 0x0002
    endif
    ssBoxDisable #29
    end
  endevent
  event 5 0x0077
    ssCmd08 #0 0x0002
    end
  endevent
  event 3 0x0023
    ssGeneratorEnable #3
    end
  endevent
  event 4 0x0023
    ssGeneratorDisable #3
    end
  endevent
  event 3 0x0009
    if
      cond ssObjectiveIsCompleted 0x0000 /not
    then
      ssGobjShow #82
    endif
    end
  endevent
  event 4 0x0009
    ssGobjHide #82
    end
  endevent
  event 3 0x0020
    ssNpcEnable #76
    ssGeneratorBegone #3
    end
  endevent
  event 4 0x0020
    ssNpcDisable #76
    end
  endevent
  event 3 0x001F
    if
      cond ssVarIsEqual 0x0012 0x0000
    then
      ssXAPlay 0x00DF
      ssVarSet #18 0x0001
    endif
    end
  endevent
  event 3 0x000B
    ssNpcEnable #30
    ssNpcStop #30
    ssBoxDisable #11
    ssBoxEnable #12
    ssVarSet #17 0x0001
    ssVarSet 0x8003 #2
    end
  endevent
  event 3 0x000C
    ssNpcDisable #30
    ssBoxDisable #12
    ssBoxEnable #11
    ssVarSet #17 0x0000
    ssVarSet #20 0x0001
    end
  endevent
  event 10 0x001D
    ssCmd08 #4 0x0000
    ssGobjHide #82
    ssBoxDisable #8
    ssVarInc #15
    end
  endevent
  event 10 0x0000
    ssCmd08 #4 0x0001
    ssVarInc #15
    ssBoxDisable #26
    end
  endevent
  event 3 0x0008
    ssGobjShow #82
    end
  endevent
  event 4 0x0008
    ssGobjHide #82
    end
  endevent
  event 13 0x001C
    ssGobjDamage #36 0x03E8
    if
      cond ssGabeIsNear 0x001C 0x000F
    then
      ssGobjDamage #83 0x03E8
    endif
    end
  endevent
  tail 0x8D80
  leftover 0x005A0065
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssScriptEnable #0
    ssGobjEnable #86
    ssBoxDisable #1
    ssBoxDisable #2
    ssBoxDisable #3
    ssBoxDisable #4
    ssBoxDisable #5
    ssBoxDisable #6
    ssBoxDisable #7
    ssGabeAddAmmo #35 0x0001
    end
  endevent
  event 33 0x0056
    ssXARadio #64 0x0001
    end
  endevent
  event 34 0x0056
    ssXAStop #0
    ssScriptEnable #15
    ssScriptEnable #2
    ssScriptEnable #1
    ssScriptEnable #13
    ssScriptEnable #14
    ssScriptDisable #16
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
    ssNpcCASAction #30 0x005A
    ssNpcCASAction #31 0x005A
    ssNpcCASAction #32 0x005A
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssScriptEnable #16
      ssVarSet #4 0x0001
    endif
    end
  endevent
  event 16 0x0000
    ssNpcCASAction #30 0x005A
    ssNpcCASAction #31 0x005A
    ssNpcCASAction #32 0x005A
    end
  endevent
  leftover 0x43415F47
endscript
