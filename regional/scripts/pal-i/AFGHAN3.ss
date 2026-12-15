; AFGHAN3.SS: 7 level scripts (format: docs/LEVEL_SCRIPTS.md)

script AVOIDDUDE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcSetTarget #0 0x0017
    ssNpcSetTarget #1 0x0017
    ssNpcSetTarget #2 0x0017
    end
  endevent
  event 16 0x0000
    ssNpcSetTarget #0 0x0017
    ssNpcSetTarget #1 0x0017
    ssNpcSetTarget #2 0x0017
    end
  endevent
  event 6 0x0000
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0001
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0002
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0003
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0004
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0005
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0006
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0007
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0008
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0009
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x000A
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x000B
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x000C
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x000D
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x000E
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x000F
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0010
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0011
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0012
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0013
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0014
    ssNpcSetTarget THIS #23
    end
  endevent
  event 6 0x0015
    ssNpcSetTarget THIS #23
    end
  endevent
  leftover 0x00000000
endscript

script COURTYARD
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorBegone #7
    ssGeneratorBegone #9
    ssGeneratorBegone #11
    ssGeneratorBegone #12
    ssGeneratorDisable #7
    ssGeneratorDisable #9
    ssGeneratorDisable #11
    ssGeneratorDisable #12
    ssGeneratorSetMaxActive #0 0x0003
    ssGeneratorSetMaxActive #1 0x0003
    ssGeneratorSetMaxActive #2 0x0003
    ssGeneratorSetMaxActive #3 0x0003
    ssGeneratorSetMaxActive #4 0x0002
    ssGeneratorSetMaxActive #5 0x0003
    ssGeneratorSetMaxActive #6 0x0003
    ssGeneratorSetMaxActive #7 0x0003
    ssGeneratorSetMaxActive #8 0x0003
    ssGeneratorSetMaxActive #9 0x0003
    ssGeneratorSetMaxActive #10 0x0003
    ssGeneratorSetMaxActive #11 0x0003
    ssGeneratorSetMaxActive #12 0x0003
    ssGeneratorSetMaxActive #13 0x0002
    ssGeneratorSetMaxActive #14 0x0003
    ssGeneratorSetMaxActive #15 0x0003
    ssGeneratorSetMaxActive #16 0x0002
    ssGeneratorSetMaxActive #17 0x0003
    ssGeneratorSetMaxActive #18 0x0003
    ssGeneratorSetMaxActive #19 0x0003
    ssGeneratorSetMaxActive #20 0x0002
    ssGeneratorSetMaxActive #21 0x0003
    ssGeneratorEnable #1
    ssGeneratorEnable #2
    ssGeneratorEnable #4
    ssGeneratorEnable #8
    ssGeneratorEnable #10
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    ssGeneratorEnable #17
    ssGeneratorEnable #18
    ssGeneratorEnable #19
    ssGeneratorEnable #20
    ssGeneratorEnable #21
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0000
      cond ssNpcIsInViewCone 0x0000 /not,and
      cond ssNpcIsActive 0x0000 /and
    then
      ssNpcDisable #0
    endif
    if
      cond ssNpcIsDown 0x0001
      cond ssNpcIsInViewCone 0x0001 /not,and
      cond ssNpcIsActive 0x0001 /and
    then
      ssNpcDisable #1
    endif
    if
      cond ssNpcIsDown 0x0002
      cond ssNpcIsInViewCone 0x0002 /not,and
      cond ssNpcIsActive 0x0002 /and
    then
      ssNpcDisable #2
    endif
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    ssNpcEnable #2
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssGeneratorBegone #7
    ssGeneratorBegone #9
    ssGeneratorBegone #11
    ssGeneratorBegone #12
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorEnable #7
    ssGeneratorEnable #9
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssGeneratorEnable #0
    ssGeneratorEnable #3
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    end
  endevent
  leftover 0x00000000
endscript

script MOVETANK
  flags 0x09000B01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 9 +1
  event 1 0x0000
    ssNpcInvulnerable #26
    ssNpcInvulnerable #8
    ssTimerSet #0 0x07D0
    end
  endevent
  event 16 0x0000
    ssNpcActivateImmediate #8
    ssGobjSetDisableNever #8 0x0001
    ssNpcInvulnerable #8
    ssNpcSetAwareness #8 0x0000
    ssNpcStop #8
    ssNpcSetTarget #8 0x0017
    ssGobjSetDisableNever #37 0x0001
    ssGobjSetActivationDist #37
    ssGobjSetDisableNever #26 0x0001
    ssGobjSetActivationDist #26
    ssNpcInvulnerable #26
    ssTankOp #0
    end
  endevent
  event 10 0x0015
    ssXAPlayLow 0x0103
    ssCmd4B #0
    ssGobjHide #45
    ssGobjShow #46
    ssBoxDisable #14
    ssGabeAddAmmo #33 0x0005
    ssGabeAddAmmo #34 0x0001
    ssNpcSetHitpoints #37 0x0001
    ssCmd08 #1 0x0001
    ssTimerSet #0 0x0005
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssTimerSet #0 0x000A
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #8 0x0063
      ssVarSet #2 0x0001
      ssBoxDisable #14
      ssGobjEnable #26
      ssTimerSet #2 0x0388
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssGabeIsNear 0x001A 0x00C8 /and
      cond ssTankIsReady 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssDo #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x000A
    then
      ssVarSet #5 0x0063
      ssTimerSet #3 0x0005
    endif
    if
      cond ssVarIsEqual 0x0000 0x0063
      cond ssGabeIsNear 0x001A 0x0014 /and
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #6 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0063
      cond ssGabeIsNear 0x001A 0x0014 /not,and
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #6 0x0000
      ssNpcSetTarget #8 0x0017
    endif
    if
      cond ssNpcIsDead 0x001A
      cond ssNpcIsDead 0x0008 /and
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #7 0x0063
      ssTimerSet #6 0x003C
    endif
    end
  endevent
  event 8 0x0006
    ssGobjEnable #10
    end
  endevent
  event 11 0x0000
    if
      cond ssTankIsReady 0x0000
      cond ssGabeIsNear 0x001A 0x001C /not,and
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssNpcIsAlive 0x0008 /and
    then
      ssTankOp #2
      if
        cond ssVarIsEqual 0x0004 0x0001
      then
        ssVarInc #5
      endif
    else
    endif
    ssTimerSet #1 0x003C
    end
  endevent
  event 8 0x0001
    ssDo #0
    end
  endevent
  event 8 0x0002
    ssCmd4D #36
    ssCmd4C #37 0x001A
    ssGobjSetState #26 0x0007
    ssTimerSet #3 0x02D0
    ssVarSet #4 0x0001
    end
  endevent
  event 8 0x0003
    ssVarSet #9 0x0001
    ssVarSet #4 0x0000
    ssVarSet #1 0x0063
    ssNpcSetTarget #8 0x0014
    ssTimerSet #8 0x0050
    end
  endevent
  event 8 0x0008
    ssNpcSetTarget #8 0x0025
    ssCmd4D #37
    ssCmd4C #36 0x001A
    ssGobjClearState #26 0x0007
    ssXAPlayLow 0x00DA
    end
  endevent
  event 21 0x001A
    ssVarSet #10 0x0001
    ssNpcSetTarget #8 0x0025
    ssTimerSet #4 0x003C
    end
  endevent
  event 8 0x0004
    if
      cond ssTankIsReady 0x0000
    then
      ssTankOp #2
      ssTimerSet #7 0x001E
    else
    endif
    ssTimerSet #4 0x003C
    end
  endevent
  event 8 0x0007
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssGobjDamage #37 0x03E8
      ssGobjDamage #37 0x03E8
    endif
    end
  endevent
  event 42 0x0022
    if
      cond ssNpcIsAlive 0x001A
    then
      ssNpcSetHitpoints #8 0x00C8
      ssNpcSetHitpoints #26 0x00C8
    endif
    ssTimerSet #5 0x000A
    end
  endevent
  event 13 0x001A
    end
  endevent
  event 8 0x0005
    if
      cond ssNpcIsAlive 0x0008 /not
    then
      ssNpcInvulnerable #8
    endif
    if
      cond ssNpcIsDead 0x001A /not
    then
      ssNpcInvulnerable #26
    endif
    end
  endevent
  leftover 0x45524547
endscript

script SOUNDSCRIPT
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +4
  event 1 0x0000
    ssCmd4C #36 0x001A
    end
  endevent
  event 16 0x0000
    ssCmd4C #36 0x001A
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x001C 0x0050
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssNpcIsDead 0x001A /not,and
    then
      ssVarSet #0 0x0001
      ssCmd4C #47 0x001C
    endif
    if
      cond ssGabeIsNear 0x001C 0x0050 /not
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssVarSet #0 0x0001
      ssCmd4D #47
    endif
    end
  endevent
  tail 0x0001
  leftover 0x001C4CAF
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #24
    end
  endevent
  event 33 0x0018
    ssXARadio #83 0x0001
    end
  endevent
  event 34 0x0018
    ssXAStop #0
    ssScriptEnable #2
    ssScriptEnable #0
    ssNpcSetHitpoints #37 0x03E8
    ssScriptDisable #5
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssGobjSetDisableNever #8 0x0001
    ssGobjSetDisableNever #37 0x0001
    ssGobjSetActivationDist #37
    ssGobjSetDisableNever #26 0x0001
    ssGobjSetActivationDist #26
    ssNpcMakeCop #8
    ssNpcInvulnerable #8
    ssNpcInvulnerable #26
    ssNpcSetAwareness #8 0x0000
    ssNpcStop #8
    ssNpcSetTarget #8 0x0017
    ssScriptEnable #4
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssNpcEnable #8
    ssGobjHide #46
    ssGobjHide #20
    ssGobjSetActivationDist #20
    ssGobjSetDisableNever #20 0x0001
    end
  endevent
  event 16 0x0000
    ssGobjHide #20
    ssGobjSetActivationDist #20
    ssGobjSetDisableNever #20 0x0001
    ssNpcMakeCop #8
    end
  endevent
  event 28 0x0000
    ssNpcActivateImmediate #8
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssScriptEnable #5
      ssTankOp #0
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 3 0x0001
    ssBoxDisable #1
    end
  endevent
  event 3 0x0002
    ssBoxDisable #2
    ssXARadio #8 0x0000
    end
  endevent
  event 5 0x0008
    ssNpcEnable #0
    ssNpcEnable #1
    ssScriptEnable #1
    ssCmd08 #0 0x0001
    ssCheckpoint #0
    ssScriptEnable #3
    end
  endevent
  event 3 0x0004
    ssBoxDisable #4
    ssCmd08 #2 0x0000
    end
  endevent
  event 13 0x0025
    ssCmd4D #37
    ssCmd4D #36
    ssCmd4D #47
    ssCmd08 #2 0x0000
    end
  endevent
  leftover 0x00000000
endscript
