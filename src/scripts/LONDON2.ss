; LONDON2.SS: 22 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 1 +59
  event 1 0x0000
    ssModelOp #0 0x0002
    ssModelOp #1 0x00B9
    ssModelOp #1 0x00A9
    ssVarSet #0 0x0001
    ssVarSet #1 0x0000
    ssVarSet #2 0x0000
    ssVarSet #3 0x0000
    ssVarSet #4 0x0000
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
    then
      ssVarSet 0x8000 #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0001 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet 0x8000 #2
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0001 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet 0x8000 #3
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0001 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet 0x8000 #4
    endif
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssVarSet 0x8000 #5
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssModelOp #3 0x007B
      ssModelOp #3 0x00A9
      ssModelOp #3 0x00B9
      ssModelOp #1 0x00B9
      ssModelOp #1 0x00A9
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0002
    then
      ssModelOp #3 0x007B
      ssModelOp #3 0x00A9
      ssModelOp #3 0x00B9
      ssModelOp #1 0x007B
      ssModelOp #1 0x00A9
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0003
    then
      ssModelOp #3 0x007B
      ssModelOp #3 0x00A9
      ssModelOp #3 0x00B9
      ssModelOp #1 0x007B
      ssModelOp #1 0x00B9
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0001
      ssVarSet #3 0x0000
      ssVarSet #4 0x0000
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0004
    then
      ssModelOp #3 0x007B
      ssModelOp #3 0x00A9
      ssModelOp #3 0x00B9
      ssModelOp #1 0x00A9
      ssModelOp #1 0x00B9
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0001
      ssVarSet #4 0x0000
      ssVarSet 0x8000 #0
    endif
    if
      cond ssVarIsEqual 0x8000 0x0005
    then
      ssModelOp #3 0x007B
      ssModelOp #3 0x00A9
      ssModelOp #3 0x00B9
      ssModelOp #1 0x007B
      ssModelOp #1 0x00B9
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
      ssVarSet #4 0x0001
      ssVarSet 0x8000 #0
    endif
    end
  endevent
  event 32 0x00B9
    end
  endevent
  event 32 0x00A9
    end
  endevent
  event 32 0x007B
    end
  endevent
  tail 0x007B
  leftover 0x00B97981
endscript

script FINALTRUCKFIASCO
  flags 0x01FF0001
  timers 0
  start events +0
  event 13 0x00CF
    if
      cond ssVarIsEqual 0x8007 0x0000
    then
      ssCmd00 #6
      ssXAPlay 0x0235
    endif
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0000
    ssCmd4D #12
    ssCmd4D #58
    ssCmd4D #36
    ssCmd4D #12
    ssGobjEnable 0x0089
    end
  endevent
  tail 0x0086
  leftover 0x02351700
endscript

script FINALACTIVATIONSETS
  flags 0x00000101
  data 0x0000 0x0000
  start event 3 +2
  event 1 0x0000
    ssDo #0
    end
  endevent
  event 3 0x0049
    ssDo #1
    end
  endevent
  event 3 0x004A
    ssDo #0
    end
  endevent
  event 11 0x0001
    ssGeneratorDisable #17
    ssGeneratorDisable #18
    ssNpcDisable #124
    ssNpcDisable #125
    ssNpcDisable 0x00BB
    ssGeneratorEnable #8
    ssGeneratorEnable #9
    ssGeneratorEnable #10
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    end
  endevent
  event 11 0x0000
    ssGeneratorDisable #8
    ssGeneratorDisable #9
    ssGeneratorDisable #10
    ssGeneratorDisable #11
    ssGeneratorDisable #12
    ssGeneratorDisable #13
    ssGeneratorDisable #14
    ssGeneratorDisable #15
    ssGeneratorDisable #16
    ssGeneratorEnable #17
    ssGeneratorEnable #18
    if
      cond ssNpcIsDown 0x007C /not
    then
      ssNpcEnable #124
    endif
    if
      cond ssNpcIsDown 0x007D /not
    then
      ssNpcEnable #125
    endif
    if
      cond ssNpcIsDown 0x00BB /not
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssNpcEnable 0x00BB
      ssNpcDestinationPoint 0x00BB #4
    endif
    if
      cond ssNpcIsDown 0x00BB /not
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssNpcEnable 0x00BB
    endif
    end
  endevent
  event 9 0x00BB
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcForcePath 0x00BB #0
    endif
    if
      cond ssDATAIsEqual 0x0000
    then
      ssNpcDisable 0x00BB
    endif
    end
  endevent
  leftover 0x00BBC90F
endscript

script EOLBIZ
  flags 0x00FF0001
  start events +0
  event 3 0x0015
    ssBoxDisable #21
    ssScriptEnable #2
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssXARadio 0x00E7 #0
    endif
    if
      cond ssVarIsEqual 0x8004 0x0002
    then
      ssXARadio 0x00E7 #0
    endif
    end
  endevent
  event 3 0x0014
    ssBoxDisable #20
    if
      cond ssVarIsLessThan 0x8004 0x0003
    then
      ssXAPlayLow 0x0152
      ssCmd08 #2 0x0000
    endif
    end
  endevent
  event 3 0x0013
    ssBoxDisable #19
    ssScriptEnable #1
    ssScriptDisable #3
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATIONA
  flags 0x00FF0001
  start events +0
  event 0 0x0000
    if
      cond ssNpcIsDown 0x00A2
      cond ssNpcIsInViewCone 0x00A2 /not,and
      cond ssNpcIsActive 0x00A2 /and
    then
      ssNpcDisable 0x00A2
    endif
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
    if
      cond ssNpcIsDown 0x0003
      cond ssNpcIsInViewCone 0x0003 /not,and
      cond ssNpcIsActive 0x0003 /and
    then
      ssNpcDisable #3
    endif
    if
      cond ssNpcIsDown 0x0004
      cond ssNpcIsInViewCone 0x0004 /not,and
      cond ssNpcIsActive 0x0004 /and
    then
      ssNpcDisable #4
    endif
    if
      cond ssNpcIsDown 0x0005
      cond ssNpcIsInViewCone 0x0005 /not,and
      cond ssNpcIsActive 0x0005 /and
    then
      ssNpcDisable #5
    endif
    end
  endevent
  event 3 0x000F
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjEnable 0x0086
    endif
    end
  endevent
  event 4 0x000E
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjDisable 0x0086
    endif
    end
  endevent
  event 3 0x000D
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjEnable 0x0087
    endif
    end
  endevent
  event 4 0x000D
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssGobjDisable 0x0087
    endif
    end
  endevent
  leftover 0x00000000
endscript

script ENDGENS
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssBoxDisable #17
    ssBoxDisable #18
    ssGeneratorSetMaxActive #8 0x0004
    ssGeneratorSetMaxActive #10 0x0004
    ssGeneratorSetMaxActive #12 0x0004
    ssGeneratorSetMaxActive #14 0x0002
    ssGeneratorSetMaxActive #15 0x0002
    ssGeneratorSetMaxActive #16 0x0002
    ssGeneratorEnable #8
    ssGeneratorEnable #9
    ssGeneratorEnable #10
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    ssScriptEnable #3
    end
  endevent
  event 3 0x0010
    ssBoxDisable #16
    ssDo #0
    ssBoxEnable #18
    ssBoxEnable #17
    end
  endevent
  event 3 0x0011
    ssDo #1
    end
  endevent
  event 3 0x0012
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssGeneratorDisable #0
    ssGeneratorDisable #1
    ssGeneratorDisable #2
    ssGeneratorDisable #3
    ssGeneratorEnable #8
    ssGeneratorEnable #9
    ssGeneratorEnable #10
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    end
  endevent
  event 11 0x0001
    ssGeneratorDisable #8
    ssGeneratorDisable #9
    ssGeneratorDisable #10
    ssGeneratorDisable #11
    ssGeneratorDisable #12
    ssGeneratorDisable #13
    ssGeneratorDisable #14
    ssGeneratorDisable #15
    ssGeneratorDisable #16
    end
  endevent
  tail 0x118F
  leftover 0xFF001190
endscript

script SECTIONTHREE
  flags 0x00FF0001
  start events +0
  event 3 0x0001
    ssBoxDisable #1
    ssGeneratorEnable #0
    ssGeneratorEnable #1
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    end
  endevent
  event 13 0x0039
    ssGobjHide 0x00DF
    ssScriptEnable #5
    ssScriptDisable #6
    end
  endevent
  leftover 0x00000000
endscript

script SAFEOPEN
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssGobjMessage 0x00C1 #18
    ssCmd4C #43 0x00C1
    ssGobjEnable #11
    end
  endevent
  event 33 0x000B
    ssGabeTeleport #13 0x000E
    ssLevelDisableGenerators #0
    ssXAPlay 0x00CC
    ssNpcCrouch #110 0x0000
    ssNpcCASAction #110 0x0094
    ssNpcForcePath #110 0x0016
    ssTimerSet #0 0x004E
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #110 0x001B
    end
  endevent
  event 34 0x000B
    ssXAStop #0
    ssGobjSetDisableNever #110 0x0000
    ssNpcEnable #0
    ssNpcEnable #1
    ssNpcDisable #110
    ssScriptEnable #6
    ssCmd1E #1 0x0001
    ssCmd1E #0 0x0000
    ssCmd08 #4 0x0002
    end
  endevent
  event 9 0x006E
    if
      cond ssDATAIsEqual 0x0016
    then
      ssNpcStop #110
      ssNpcSetTargetNormal #110
    endif
    end
  endevent
  tail 0x0001
  leftover 0x00001E80
endscript

script BANKROBBERY
  flags 0x02030501
  data 0x0002 0x0004 0x0005 0x0000 0x0000 0x0000
  timers 0 0
  start event 7 +5
  event 1 0x0000
    ssNpcForcePath #110 0x000D
    end
  endevent
  event 3 0x000A
    ssBoxEnable #22
    ssBoxDisable #10
    ssGeneratorDisable #4
    ssGeneratorDisable #5
    ssGeneratorDisable #6
    ssGeneratorBegone #4
    ssGeneratorBegone #5
    ssGeneratorBegone #6
    end
  endevent
  event 4 0x0016
    ssBoxDisable #22
    ssGobjDamage #110 0x03E8
    end
  endevent
  event 3 0x0008
    ssBoxDisable #8
    ssNpcForcePath #110 0x0013
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssNpcForcePath #110 0x0015
    end
  endevent
  event 9 0x006E
    if
      cond ssDATAIsEqual 0x000D
    then
      ssNpcStop #110
      ssXAPlayGobjLow 0x01CE 0x006E
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssNpcStop #110
      ssXAPlayGobjLow 0x00F3 0x006E
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcSetTarget #110 0x00C1
      ssNpcCrouch #110 0x0001
      ssNpcCASAction #110 0x0054
      ssGobjEnable #6
    endif
    end
  endevent
  event 33 0x0006
    ssGabeTeleport #10 0x000E
    ssTimerSet #0 0x01F4
    ssXAPlay 0x0110
    end
  endevent
  event 34 0x0006
    ssXAStop #0
    ssNpcEnable 0x8300
    ssBoxEnable #5
    ssCheckpoint #0
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssGobjDamage #110 0x03E8
    end
  endevent
  event 3 0x0006
    ssBoxDisable #6
    ssGobjDamage #110 0x03E8
    end
  endevent
  event 3 0x0002
    ssVarSet #4 0x0001
    end
  endevent
  event 4 0x0002
    ssVarSet #4 0x0000
    end
  endevent
  event 8 0x0000
    ssVarSet #3 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x0004 0x0001 /and
      cond ssNpcIsDead 0x8300 /and,all
    then
      ssVarSet #3 0x0063
      ssBoxDisable #5
      ssBoxDisable #6
      ssScriptEnable #7
      ssScriptDisable #8
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsDead 0x8300 /and,all
    then
      ssTimerSet #1 0x0050
      ssVarSet #3 0x0063
    endif
    if
      cond ssVarIsEqual 0x0003 0x0063
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssVarSet #3 0x0058
      ssTimerSet #1 0x0001
    endif
    end
  endevent
  event 8 0x0001
    ssScriptEnable #7
    ssBoxDisable #5
    ssBoxDisable #6
    ssScriptDisable #8
    end
  endevent
  tail 0x7700
  leftover 0x006E01CE
endscript

script GUARDBRANAN
  flags 0x02000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start events +96
  event 1 0x0000
    ssGobjSetDisableNever #110 0x0001
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssNpcEnable #110
    ssNpcForcePath #110 0x0008
    ssNpcRun #110 0x0001
    end
  endevent
  event 9 0x006E
    if
      cond ssDATAIsEqual 0x0008
    then
      ssTimerSet #1 0x00C8
      ssVarSet #5 0x0001
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssBoxIsInUse 0x0003 /and
    then
      ssTimerSet #1 0x0000
      ssVarSet #5 0x0058
      ssNpcSetTarget #110 0x0081
      ssNpcCrouch #110 0x0001
      ssNpcCASAction #110 0x0054
      ssTimerSet #0 0x0258
      ssXAPlayGobjLow 0x013F 0x006E
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssBoxIsInUse 0x0007 /and
    then
      ssVarSet #4 0x0063
      ssGeneratorDisable #4
      ssGeneratorDisable #5
      ssGeneratorDisable #6
      ssScriptEnable #8
      ssBoxDisable #4
      ssScriptDisable #9
    endif
    end
  endevent
  event 8 0x0001
    ssGobjDamage #110 0x03E8
    end
  endevent
  event 4 0x0004
    if
      cond ssVarIsEqual 0x0005 0x0058
    then
      ssGobjDamage #110 0x03E8
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #4 0x0001
    ssGobjMessage 0x0081 #18
    ssCmd4C #0 0x0081
    ssNpcSetTargetNormal #110
    ssNpcCrouch #110 0x0000
    ssNpcCASAction #110 0x0094
    ssXAPlayGobjLow 0x0104 0x006E
    end
  endevent
  event 10 0x0081
    ssGobjHide 0x0081
    ssGobjShow 0x0084
    end
  endevent
  event 6 0x0004
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0008
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    end
  endevent
  event 6 0x0005
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0008
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    end
  endevent
  event 6 0x0006
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #16
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #6
    endif
    if
      cond ssVarIsEqual 0x0000 0x0008
    then
      ssVarInc #0
      ssNpcSetTarget THIS 0x006E
      ssNpcChangeWeapon THIS #1
    endif
    end
  endevent
  leftover 0x84000005
endscript

script MEETBRANAN
  flags 0x02020401
  data 0x00A3 0x00A4 0x0000 0x0000
  timers 0 0
  start event 4 +3
  event 1 0x0000
    ssGobjHide 0x0080
    ssGobjHide 0x0085
    ssGobjHide 0x0082
    ssGobjShow 0x0083
    ssVarSet 0x8003 #1
    ssNpcCrouch 0x00AB #0
    ssNpcStop 0x00AB
    ssNpcStop #110
    end
  endevent
  event 3 0x0037
    ssBoxDisable #55
    ssGobjEnable #112
    end
  endevent
  event 33 0x0070
    ssGeneratorDisable #7
    ssGeneratorBegone #7
    ssVarSet 0x8000 #4
    ssGabeTeleport #114 0x0008
    ssNpcEnable 0x00BA
    ssNpcStop 0x00BA
    ssNpcRun 0x00BA #1
    ssNpcForcePath 0x00BA #1
    end
  endevent
  event 34 0x0070
    ssXAStop #0
    ssVarSet #3 0x0001
    ssNpcEnable 0x8200
    ssNpcRun 0x8200 #1
    ssNpcRun 0x00BA #1
    ssNpcSetTarget 0x00BA 0x00F2
    ssNpcSetTargetHitProbability 0x00BA #3
    ssNpcForcePath 0x00BA #4
    end
  endevent
  event 3 0x0000
    ssGobjSetDisableNever #110 0x0001
    ssNpcEnable 0x00AB
    ssNpcEnable #110
    end
  endevent
  event 4 0x0000
    ssGobjSetDisableNever #110 0x0000
    ssNpcDisable 0x00AB
    ssNpcDisable #110
    end
  endevent
  event 3 0x002A
    ssBoxDisable #42
    ssNpcForcePath #110 0x0001
    end
  endevent
  event 3 0x0026
    ssBoxDisable #38
    ssGobjEnable 0x00AC
    end
  endevent
  event 33 0x00AC
    ssNpcSetAwareness 0x00AB #0
    ssNpcSetAwareness #110 0x0000
    ssGobjLookAt 0x00BA 0x00AB
    ssGabeTeleport 0x00AE #1
    ssXAPlay #42
    ssNpcForcePath 0x00AB #1
    ssTimerSet #0 0x0032
    ssTimerSet #1 0x00D2
    end
  endevent
  event 8 0x0000
    ssGobjMessage 0x0082 #18
    ssCmd4C #0 0x0082
    ssNpcSetTargetNormal #110
    ssNpcCrouch #110 0x0000
    ssNpcForcePath #110 0x0003
    end
  endevent
  event 8 0x0001
    ssNpcRun 0x00AB #1
    ssNpcRun 0x00BA #1
    ssNpcForcePath 0x00AB #3
    ssNpcForcePath 0x00BA #21
    end
  endevent
  event 34 0x00AC
    ssXAStop #0
    ssGobjSetDisableNever #110 0x0000
    ssGobjHide 0x0082
    ssGobjHide 0x0085
    ssNpcDisable 0x8200
    ssNpcDisable 0x00AB
    ssNpcDisable 0x00BA
    ssNpcDisable #110
    ssBoxDisable #0
    ssNpcCrouch #110 0x0000
    ssLevelDisableGenerators #0
    ssVarSet 0x8000 #5
    ssCmd08 #0 0x0002
    ssCmd1E #0 0x0001
    ssCmd1E #1 0x0000
    ssXAPlayGobjLow 0x021D 0x006E
    ssCheckpoint #0
    ssScriptEnable #9
    ssScriptDisable #10
    end
  endevent
  event 9 0x00BA
    if
      cond ssDATAIsEqual 0x0001
    then
      if
        cond ssVarIsEqual 0x0003 0x0000
      then
        ssXAPlay #109
        ssNpcStop 0x00BA
      endif
    endif
    if
      cond ssDATAIsEqual 0x0004
      cond ssNpcIsAlive 0x8200 /and,any
    then
      ssNpcStop 0x00BA
      ssXAPlayGobjLow 0x0117 0x00BA
      ssNpcSetTarget 0x00BA 0x00F2
    endif
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcStop 0x00BA
      ssNpcSetAwareness 0x00BA #0
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssNpcDisable 0x00BA
    endif
    end
  endevent
  event 40 0x00BA
    if
      cond ssXAIsPlaying 0x0117
    then
      ssXAStop #0
    endif
    end
  endevent
  event 9 0x00AB
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop 0x00AB
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcDisable 0x00AB
    endif
    end
  endevent
  event 9 0x006E
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcCrouch #110 0x0001
      ssGobjLookAt #110 0x0080
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop #110
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #2 0x0001
      ssNpcCrouch 0x00BA #1
    endif
    end
  endevent
  tail 0x00BA
  leftover 0x0004FE0C
endscript

script SECONDLEG
  flags 0x02FF0301
  data 0x009F 0x00A1 0x00A0 0x0000
  timers 0 0
  start events +48
  event 1 0x0000
    ssNpcInvulnerable 0x00AA
    ssNpcDisable 0x8300
    ssTimerSet #0 0x001E
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsDown 0x00AA /not
    then
      ssGobjEnable #126
    endif
    end
  endevent
  event 33 0x007E
    ssNpcCrouch 0x00AA #0
    ssXAPlay 0x0096
    ssTimerSet #1 0x0032
    end
  endevent
  event 8 0x0001
    ssNpcForcePath 0x00AA #17
    end
  endevent
  event 34 0x007E
    ssNpcDisable 0x00AA
    ssVarSet 0x8000 #3
    ssCmd08 #4 0x0001
    end
  endevent
  event 3 0x0036
    ssBoxDisable #54
    ssGeneratorEnable #7
    ssGeneratorEnable #20
    ssGeneratorEnable #23
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssVarSet 0x8001 #0
      ssScriptEnable #10
      ssScriptDisable #11
    endif
    end
  endevent
  leftover 0x00000000
endscript

script ISGABERUNNING
  flags 0x03FF0001
  timers 0 0 0
  start events +0
  event 1 0x0000
    ssNpcFakeSetFireMode 0x0086 #3
    ssNpcFakeSetTarget 0x0086 0x00C0
    ssNpcFakeSetMissFire 0x0086 #1
    ssTimerSet #1 0x0028
    ssTimerSet #0 0x0014
    ssTimerSet #2 0x0064
    end
  endevent
  event 3 0x0027
    ssNpcFakeSetFireMode 0x0086 #1
    end
  endevent
  event 4 0x0027
    ssNpcFakeSetFireMode 0x0086 #3
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssVarSet 0x8002 #0
      ssTimerSet #1 0x0028
      ssTimerSet #0 0x0014
      ssTimerSet #2 0x0064
    endif
    if
      cond ssVarIsEqual 0x8002 0x0002
    then
      ssTimerSet #1 0x0000
      ssTimerSet #0 0x0000
      ssTimerSet #2 0x0000
      ssVarSet 0x8002 #0
    endif
    if
      cond ssVarIsEqual 0x8002 0x0003
    then
      ssVarSet 0x8002 #0
      ssTimerSet #1 0x0028
      ssTimerSet #0 0x0014
      ssTimerSet #2 0x0064
    endif
    end
  endevent
  event 8 0x0000
    ssNpcFakeSetMissFire 0x0086 #0
    end
  endevent
  event 8 0x0001
    end
  endevent
  event 8 0x0002
    end
  endevent
  leftover 0x01400001
endscript

script FIRSTPART
  flags 0x0A030A01
  data 0x009F 0x00A1 0x00A0 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0
  start event 12 +36
  event 1 0x0000
    ssNpcSetHitpoints 0x00AA 0x0258
    ssNpcDisable 0x00A5
    ssGobjHide 0x00DD
    ssGobjHide 0x00DE
    ssGeneratorEnable #19
    ssGeneratorEnable #22
    ssNpcCrouch 0x00AA #1
    ssNpcStop 0x00AA
    ssGobjLookAt 0x00AA 0x00C0
    if
      cond ssHARD 0x0000
    then
      ssGeneratorEnable #21
    endif
    end
  endevent
  event 16 0x0000
    ssNpcInvulnerable 0x8300
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssGobjLookAt 0x00AA 0x00C0
    endif
    end
  endevent
  event 6 0x0013
    ssNpcForcePath THIS #5
    ssNpcSetTarget THIS 0x00C0
    end
  endevent
  event 3 0x0023
    ssNpcEnable 0x00AA
    end
  endevent
  event 3 0x0021
    ssNpcDisable 0x00AA
    end
  endevent
  event 3 0x0024
    ssNpcEnable 0x00AA
    end
  endevent
  event 3 0x0022
    ssNpcDisable 0x00AA
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssGobjEnable 0x00BD
    end
  endevent
  event 33 0x00BD
    ssFogTerrain 0x09C4 #3
    ssGabeTeleport 0x00BF #11
    ssXAPlay #100
    end
  endevent
  event 34 0x00BD
    ssXAStop #0
    ssFogTerrain 0x076C #3
    ssNpcCrouch 0x00AA #0
    ssNpcRun 0x00AA #1
    ssNpcSetFireMode 0x00AA #3
    ssTimerSet #7 0x000A
    ssVarSet #8 0x0001
    ssNpcSetTargetNormal 0x00AA
    ssNpcSetTarget 0x00AA 0x0088
    ssCheckpoint #0
    end
  endevent
  event 8 0x0007
    ssNpcDestinationPoint 0x00AA #18
    end
  endevent
  event 3 0x0025
    ssBoxDisable #37
    ssScriptEnable #12
    ssXAPlayGobjLow 0x0177 0x00AA
    ssGobjEnable 0x0086
    ssNpcCrouch 0x00AA #0
    ssNpcDestinationPoint 0x00AA #1
    end
  endevent
  event 9 0x00AA
    if
      cond ssDATAIsEqual 0x0012
    then
      ssNpcCrouch 0x00AA #1
    endif
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcForcePath 0x00AA #3
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcSetHitpoints 0x00AA 0x01F4
      ssNpcForcePath 0x00AA #5
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcSetHitpoints 0x00AA 0x01F4
      ssVarSet #4 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssGobjMessage 0x00E1 #18
      ssCmd4B #45
      ssTimerSet #9 0x0005
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcCrouch 0x00AA #1
      ssNpcSetTargetNormal 0x00AA
      ssNpcSetFireMode 0x00AA #1
      ssNpcSetHitpoints 0x00AA 0x01F4
      ssVarSet #5 0x0001
    endif
    if
      cond ssDATAIsEqual 0x000C
    then
      ssNpcCrouch 0x00AA #1
      ssNpcSetFireMode 0x00AA #0
    endif
    end
  endevent
  event 8 0x0009
    ssNpcForcePath 0x00AA #6
    end
  endevent
  event 10 0x00E1
    ssCmd4D #45
    ssGobjHide 0x00E1
    end
  endevent
  event 3 0x0019
    ssVarSet #3 0x0001
    end
  endevent
  event 4 0x0019
    ssVarSet #3 0x0000
    end
  endevent
  event 11 0x0000
    ssNpcCrouch 0x00AA #1
    ssScriptDisable #12
    ssNpcSetFireMode 0x00AA #3
    ssNpcSetTarget 0x00AA 0x0086
    ssTimerSet #3 0x01F4
    ssTimerSet #4 0x0258
    ssNpcFakeSetFireMode 0x0086 #0
    ssNpcFakeSetTarget 0x0086 0x00AA
    end
  endevent
  event 8 0x0003
    ssXAPlayGobjLow 0x0123 0x00AA
    end
  endevent
  event 8 0x0004
    ssNpcSetHitpoints 0x00AA #10
    ssXAPlayGobjLow 0x01EA 0x00AA
    ssNpcSetFireMode 0x00AA #1
    ssTimerSet #5 0x0064
    ssNpcFakeSetFireMode 0x0086 #3
    end
  endevent
  event 8 0x0005
    ssNpcFakeSetMissFire 0x0086 #0
    ssTimerSet #6 0x003C
    end
  endevent
  event 8 0x0006
    end
  endevent
  event 11 0x0001
    ssXAPlayGobjLow 0x00DC 0x00AA
    ssVarSet #7 0x0001
    ssTimerSet #8 0x001E
    ssScriptEnable #12
    ssTimerSet #3 0x0000
    ssTimerSet #4 0x0000
    ssTimerSet #5 0x0000
    ssTimerSet #6 0x0000
    end
  endevent
  event 3 0x003A
    ssBoxDisable #58
    ssNpcCrouch 0x00AA #0
    ssNpcSetTargetNormal 0x00AA
    ssNpcForcePath 0x00AA #22
    ssNpcFakeSetFireMode 0x0086 #0
    ssNpcFakeSetTarget 0x0086 0x00C0
    end
  endevent
  event 8 0x0008
    ssNpcEnable 0x00A5
    ssNpcForcePath 0x00A5 #1
    ssNpcRun 0x00A5 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0002
    then
      ssVarSet 0x8001 #0
      ssBoxEnable #58
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssVarIsEqual 0x0003 0x0001 /and
    then
      ssVarSet #4 0x0063
      ssDo #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssVarIsEqual 0x0006 0x0000 /and
    then
      ssVarSet #5 0x0002
      ssXAPlayGobjLow 0x022C 0x00AA
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssVarIsEqual 0x0006 0x0001 /and
      cond ssVarIsEqual 0x0007 0x0001 /and
      cond ssNpcIsDown 0x00AA /not,and
    then
      ssVarSet #5 0x0003
      ssGobjEnable 0x00A6
      ssGobjShow 0x00DD
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssVarIsEqual 0x0006 0x0001 /and
    then
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
      cond ssVarIsEqual 0x0006 0x0001 /and
    then
      ssVarSet #5 0x0003
      ssGobjShow 0x00DD
      ssGobjEnable 0x00A6
    endif
    end
  endevent
  event 9 0x00A5
    ssNpcCrouch 0x00A5 #1
    end
  endevent
  event 33 0x00A6
    ssGobjForceSorting 0x00DD #4
    ssGobjForceSorting 0x00C0 #5
    ssNpcDisable 0x00A5
    ssXAPlay 0x0201
    ssGabeTeleport 0x00A8 #25
    ssGobjMessage 0x00DD #18
    ssCmd4B #45
    end
  endevent
  event 10 0x00DD
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssCmd4D #45
      ssCmd4B #46
    endif
    end
  endevent
  event 18 0x00A6
    ssVarSet #9 0x0001
    end
  endevent
  event 34 0x00A6
    ssCmd4D #45
    ssCmd4D #46
    ssGobjDisable 0x0086
    ssGobjForceSorting 0x00C0 #0
    ssGobjHide 0x00DD
    ssGobjShow 0x00DE
    ssCheckpoint #0
    ssDo #2
    end
  endevent
  event 3 0x0017
    ssVarSet #6 0x0000
    end
  endevent
  event 3 0x0018
    ssVarSet #6 0x0001
    end
  endevent
  event 11 0x0002
    ssNpcForcePath 0x00AA #12
    ssNpcSetTargetNormal 0x00AA
    ssNpcSetFireMode 0x00AA #0
    ssNpcCrouch 0x00AA #0
    ssNpcRun 0x00AA #1
    if
      cond ssNpcIsDead 0x0030
    then
      ssDo #4
    endif
    if
      cond ssNpcIsDead 0x0030 /not
    then
      ssDo #3
    endif
    end
  endevent
  event 11 0x0003
    ssXAPlayGobjLow 0x010F 0x00AA
    ssLevelDisableGenerators #0
    ssNpcInvulnerable 0x8300
    ssNpcEnable 0x8300
    ssNpcEnable 0x00A2
    ssNpcStop 0x00A2
    ssTimerSet #0 0x000E
    ssTimerSet #2 0x000A
    ssTimerSet #1 0x0008
    ssCmd08 #0 0x0001
    end
  endevent
  event 24 0x009F
    ssTimerSet #0 0x000E
    end
  endevent
  event 8 0x0000
    ssNpcThrowGrenade 0x009F #1
    end
  endevent
  event 24 0x00A0
    ssTimerSet #2 0x000A
    end
  endevent
  event 8 0x0002
    ssNpcThrowGrenade 0x009F #1
    end
  endevent
  event 24 0x00A1
    ssTimerSet #1 0x0008
    end
  endevent
  event 8 0x0001
    ssNpcThrowGrenade 0x00A1 #1
    end
  endevent
  event 3 0x001F
    ssNpcForcePath 0x00A2 #2
    end
  endevent
  event 9 0x00A2
    ssNpcMoveNormal 0x00A2
    end
  endevent
  event 11 0x0004
    ssGobjSetDisableNever 0x00AA #0
    if
      cond ssNpcIsDown 0x00AA /not
    then
      ssXAPlayGobjLow 0x0096 0x00AA
    endif
    end
  endevent
  event 13 0x0030
    if
      cond ssVarIsEqual 0x8006 0x0000
    then
      ssGobjDamage 0x00AA 0x03E8
      ssGobjDamage 0x00AA 0x03E8
      ssCmd1E #2 0x0000
    endif
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      ssGobjHide 0x00E0
      ssDo #5
    endif
    end
  endevent
  event 11 0x0005
    ssNpcDisable 0x009F
    ssNpcDisable 0x00A0
    ssNpcDisable 0x00A1
    ssScriptEnable #4
    ssScriptEnable #11
    ssScriptDisable #12
    ssScriptDisable #13
    end
  endevent
  tail 0xC803
  leftover 0xFF000006
endscript

script SABOTAGETRUCKS
  flags 0x02040B01
  data 0x00CC 0x00CD 0x00CE 0x00CF 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 18 +4
  event 1 0x0000
    ssNpcInvulnerable 0x00CC
    ssNpcInvulnerable 0x00CD
    ssNpcInvulnerable 0x00CE
    ssNpcInvulnerable 0x00CF
    ssGobjSetDisableNever 0x00CC #1
    ssGobjSetDisableNever 0x00CD #1
    ssGobjSetDisableNever 0x00CE #1
    ssGobjSetDisableNever 0x00CF #1
    ssGobjSetActivationDist 0x00CC
    ssGobjSetActivationDist 0x00CD
    ssGobjSetActivationDist 0x00CE
    ssGobjSetActivationDist 0x00CF
    ssGobjHide 0x00D0
    ssGobjHide 0x00D1
    ssGobjHide 0x00D2
    ssGobjHide 0x00D3
    ssGobjHide #115
    ssGobjHide #116
    ssGobjHide #117
    ssGobjHide #118
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssOnScreenTimerStart #10
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
    then
      ssOnScreenTimerStart #10
    endif
    if
      cond ssVarIsEqual 0x000A 0x0003
    then
      ssOnScreenTimerStart #10
    endif
    if
      cond ssVarIsEqual 0x000A 0x0004
    then
      ssOnScreenTimerStart #10
    endif
    if
      cond ssNpcIsDead 0x00CC /not
    then
      ssNpcInvulnerable 0x00CC
    endif
    if
      cond ssNpcIsDead 0x00CD /not
    then
      ssNpcInvulnerable 0x00CD
    endif
    if
      cond ssNpcIsDead 0x00CE /not
    then
      ssNpcInvulnerable 0x00CE
    endif
    if
      cond ssNpcIsDead 0x00CF /not
    then
      ssNpcInvulnerable 0x00CF
    endif
    end
  endevent
  event 3 0x003D
    ssGobjShow 0x00D0
    end
  endevent
  event 4 0x003D
    ssGobjHide 0x00D0
    end
  endevent
  event 3 0x003E
    ssGobjShow 0x00D1
    end
  endevent
  event 4 0x003E
    ssGobjHide 0x00D1
    end
  endevent
  event 3 0x003F
    ssGobjShow 0x00D2
    end
  endevent
  event 4 0x003F
    ssGobjHide 0x00D2
    end
  endevent
  event 3 0x0040
    ssGobjShow 0x00D3
    end
  endevent
  event 4 0x0040
    ssGobjHide 0x00D3
    end
  endevent
  event 3 0x0038
    ssVarSet #5 0x0001
    end
  endevent
  event 4 0x0038
    ssVarSet #5 0x0000
    end
  endevent
  event 3 0x0039
    ssVarSet #6 0x0001
    end
  endevent
  event 4 0x0039
    ssVarSet #6 0x0000
    end
  endevent
  event 3 0x003B
    ssVarSet #7 0x0001
    end
  endevent
  event 4 0x003B
    ssVarSet #7 0x0000
    end
  endevent
  event 3 0x003C
    ssVarSet #8 0x0001
    end
  endevent
  event 4 0x003C
    ssVarSet #8 0x0000
    end
  endevent
  event 10 0x009A
    ssVarSet 0x8001 #1
    ssVarSet #5 0x029A
    ssGobjHide 0x00D0
    ssBoxDisable #56
    ssBoxDisable #61
    ssVarInc 0x8004
    ssVarSet #10 0x0001
    ssGobjShow #115
    ssOnScreenTimerStart #10
    ssCheckpoint #0
    end
  endevent
  event 10 0x009B
    ssVarSet 0x8006 #1
    ssVarSet 0x8001 #2
    ssVarSet #6 0x029A
    ssGobjHide 0x00D1
    ssBoxDisable #57
    ssBoxDisable #62
    ssVarInc 0x8004
    ssVarSet #10 0x0002
    ssGobjShow #116
    ssOnScreenTimerStart #10
    ssCheckpoint #0
    end
  endevent
  event 10 0x009C
    ssVarSet 0x8001 #3
    ssVarSet #7 0x029A
    ssGobjHide 0x00D2
    ssBoxDisable #59
    ssBoxDisable #63
    ssVarInc 0x8004
    ssVarSet #10 0x0003
    ssGobjShow #117
    ssOnScreenTimerStart #10
    ssCheckpoint #0
    end
  endevent
  event 10 0x009D
    ssVarSet 0x8001 #4
    ssVarSet #8 0x029A
    ssGobjHide 0x00D3
    ssBoxDisable #60
    ssBoxDisable #64
    ssVarSet #10 0x0004
    ssGobjShow #118
    ssOnScreenTimerStart #10
    ssCheckpoint #0
    end
  endevent
  event 27 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssNpcSetHitpoints 0x00CC 0x0064
      ssOnScreenTimerStop #0
      ssGobjDamage 0x00CC 0x03E8
      ssGobjHide #115
      ssVarSet #10 0x0000
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
    then
      ssNpcSetHitpoints 0x00CD 0x0064
      ssOnScreenTimerStop #0
      ssGobjDamage 0x00CD 0x03E8
      ssGobjHide #116
      ssVarSet #10 0x0000
    endif
    if
      cond ssVarIsEqual 0x000A 0x0003
    then
      ssNpcSetHitpoints 0x00CE 0x0064
      ssOnScreenTimerStop #0
      ssGobjDamage 0x00CE 0x03E8
      ssGobjHide #117
      ssVarSet #10 0x0000
    endif
    if
      cond ssVarIsEqual 0x000A 0x0004
    then
      ssNpcSetHitpoints 0x00CF 0x0064
      ssOnScreenTimerStop #0
      ssGobjDamage 0x00CF 0x03E8
      ssGobjHide #118
      ssVarSet #10 0x0000
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsAlive 0x00CC
    then
      ssNpcInvulnerable 0x00CC
    endif
    if
      cond ssNpcIsAlive 0x00CD
    then
      ssNpcInvulnerable 0x00CD
    endif
    if
      cond ssNpcIsAlive 0x00CE
    then
      ssNpcInvulnerable 0x00CE
    endif
    if
      cond ssNpcIsAlive 0x00CF
    then
      ssNpcInvulnerable 0x00CF
    endif
    end
  endevent
  event 13 0x00CC
    ssGobjSetActivationDist 0x00CC
    ssGobjSetDisableNever 0x00CC #0
    end
  endevent
  event 13 0x00CD
    ssGobjSetActivationDist 0x00CD
    ssGobjSetDisableNever 0x00CD #0
    end
  endevent
  event 13 0x00CE
    ssGobjSetActivationDist 0x00CE
    ssGobjSetDisableNever 0x00CE #0
    end
  endevent
  event 13 0x00CF
    ssGobjSetActivationDist 0x00CF
    ssGobjSetDisableNever 0x00CF #0
    end
  endevent
  tail 0x0001
  leftover 0xC405FF00
endscript

script MOTIONSENSOR
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 0 +46
  event 0 0x0000
    if
      cond ssGabeIsRunning 0x0000 /not
      cond ssGabeIsWalking 0x0000 /not,and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet #0 0x0000
      ssVarSet #1 0x0000
      ssVarSet #2 0x0001
      ssVarSet 0x8002 #1
    endif
    if
      cond ssGabeIsRunning 0x0000
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
      ssVarSet #2 0x0000
      ssVarSet 0x8002 #2
    endif
    if
      cond ssGabeIsWalking 0x0000
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
      ssVarSet #2 0x0000
      ssVarSet 0x8002 #3
    endif
    end
  endevent
  tail 0x0009
  leftover 0x00009980
endscript

script FACESWAPPING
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
    ssNpcSetTexture #0 0x0002
    ssNpcSetTexture #1 0x0002
    ssNpcSetTexture #2 0x0002
    ssNpcSetTexture #3 0x0002
    ssNpcSetTexture #4 0x0002
    ssNpcSetTexture #5 0x0002
    ssNpcSetTexture #123 0x0002
    ssNpcSetTexture #124 0x0002
    ssNpcSetTexture #125 0x0002
    ssNpcSetTexture 0x009E #0
    ssNpcSetTexture 0x009F #0
    ssNpcSetTexture 0x00A1 #0
    ssNpcSetTexture 0x00A2 #0
    ssNpcSetTexture 0x00A3 #0
    ssNpcSetTexture 0x00A4 #0
    ssNpcSetTexture 0x00A5 #0
    ssNpcSetTexture 0x00A9 #1
    ssNpcSetTexture 0x00AA #1
    ssNpcSetTexture 0x00AB #1
    ssNpcSetTexture 0x00C5 #1
    ssNpcSetTexture #110 0x0007
    ssNpcSetTexture 0x00B9 #3
    ssNpcSetTexture 0x00BA #4
    ssNpcSetTexture 0x00BB #5
    ssNpcSetTexture 0x00C6 #6
    end
  endevent
  event 6 0x0004
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0005
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0006
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0007
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0008
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0011
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0012
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0009
    ssNpcMakeRobber THIS
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0015
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0016
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000E
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0017
    ssNpcSetTexture THIS #3
    end
  endevent
  leftover 0x00000000
endscript

script SOUNDSTUFF
  flags 0x05000101
  data 0x0000 0x0000
  timers 0 0 0 0 0
  timerpad 0x444E
  start event 1 +8
  event 1 0x0000
    ssCmd4B #12
    ssTimerSet #1 0x01F4
    end
  endevent
  event 16 0x0000
    ssCmd4B #12
    if
      cond ssBoxIsInUse 0x0045
    then
      ssCmd4C #58 0x00CC
    endif
    if
      cond ssBoxIsInUse 0x0046
    then
      ssCmd4C #58 0x00CD
    endif
    if
      cond ssBoxIsInUse 0x0047
    then
      ssCmd4C #58 0x00CE
    endif
    if
      cond ssBoxIsInUse 0x0048
    then
      ssCmd4C #58 0x00CF
    endif
    if
      cond ssBoxIsInUse 0x000C
    then
      ssCmd4B #36
    endif
    end
  endevent
  event 8 0x0001
    ssCmd4B #37
    ssTimerSet #3 0x0050
    end
  endevent
  event 8 0x0003
    ssCmd4D #37
    ssTimerSet #2 0x03E8
    end
  endevent
  event 8 0x0002
    ssCmd4B #38
    ssTimerSet #4 0x0050
    end
  endevent
  event 8 0x0004
    ssCmd4D #38
    ssTimerSet #1 0x03E8
    end
  endevent
  event 3 0x000C
    ssCmd4B #36
    end
  endevent
  event 4 0x000C
    ssCmd4D #36
    end
  endevent
  event 3 0x0045
    if
      cond ssNpcIsDead 0x00CC /not
    then
      ssCmd4C #58 0x00CC
    endif
    end
  endevent
  event 4 0x0045
    ssCmd4D #58
    end
  endevent
  event 3 0x0046
    if
      cond ssNpcIsDead 0x00CD /not
      cond ssBoxIsInUse 0x0047 /not,and
    then
      ssCmd4C #58 0x00CD
    endif
    end
  endevent
  event 4 0x0046
    if
      cond ssBoxIsInUse 0x0047 /not
    then
      ssCmd4D #58
    endif
    end
  endevent
  event 3 0x0047
    if
      cond ssNpcIsDead 0x00CE /not
    then
      ssCmd4C #58 0x00CE
    endif
    end
  endevent
  event 4 0x0047
    ssCmd4D #58
    end
  endevent
  event 3 0x0048
    if
      cond ssNpcIsDead 0x00CF /not
    then
      ssCmd4C #58 0x00CF
    endif
    end
  endevent
  event 4 0x0048
    ssCmd4D #58
    end
  endevent
  event 13 0x00CC
    ssCmd4D #58
    ssTimerSet #0 0x0005
    end
  endevent
  event 13 0x00CD
    ssCmd4D #58
    ssTimerSet #0 0x0005
    end
  endevent
  event 13 0x00CE
    ssCmd4D #58
    ssTimerSet #0 0x0005
    end
  endevent
  event 13 0x00CF
    ssCmd4D #58
    ssTimerSet #0 0x0005
    end
  endevent
  event 8 0x0000
    if
      cond ssBoxIsInUse 0x0045
      cond ssNpcIsAlive 0x00CC /and
    then
      ssCmd4C #58 0x00CC
    endif
    if
      cond ssBoxIsInUse 0x0046
      cond ssNpcIsAlive 0x00CD /and
    then
      ssCmd4C #58 0x00CD
    endif
    if
      cond ssBoxIsInUse 0x0047
      cond ssNpcIsAlive 0x00CE /and
    then
      ssCmd4C #58 0x00CE
    endif
    if
      cond ssBoxIsInUse 0x0048
      cond ssNpcIsAlive 0x00CF /and
    then
      ssCmd4C #58 0x00CF
    endif
    end
  endevent
  event 13 0x0098
    ssCmd4B #13
    end
  endevent
  event 13 0x0099
    ssCmd4B #13
    end
  endevent
  tail 0x4DBA
  leftover 0xC309FF00
endscript

script MISCSTUFF
  flags 0x00FF0001
  start events +0
  event 40 0x00A9
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00AA
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00AB
    ssCmd1E #2 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script TIMERSCRIPT
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x383F
    ssNpcInvulnerable 0x0086
    ssNpcInvulnerable 0x0087
    end
  endevent
  event 16 0x0000
    ssNpcInvulnerable 0x0086
    ssNpcInvulnerable 0x0087
    end
  endevent
  event 8 0x0000
    ssVarSet 0x8007 0x0063
    end
  endevent
  tail 0x0087
  leftover 0xD007FF00
endscript

script TRUELEVELSTART
  flags 0x03FF0201
  data 0x00C5 0x00C6
  timers 0 0 0
  start event 3
  event 1 0x0000
    ssNpcRun 0x00C5 #1
    ssNpcRun 0x00C6 #1
    ssNpcSetVisibilityDistances #1 0x0001
    ssGobjEnable 0x00C3
    ssNpcEnable 0x8200
    ssNpcSetAwareness 0x8200 #0
    end
  endevent
  event 33 0x00C3
    ssXAPlay #10
    ssTimerSet #2 0x01D6
    ssTimerSet #0 0x006E
    end
  endevent
  event 8 0x0000
    ssNpcRadio 0x00C5 #1
    ssTimerSet #1 0x0078
    end
  endevent
  event 8 0x0001
    ssNpcRadio 0x00C5 #0
    end
  endevent
  event 8 0x0002
    ssNpcRun 0x00C5 #1
    ssNpcRun 0x00C6 #1
    ssNpcDestinationPoint 0x00C5 #2
    ssNpcDestinationPoint 0x00C6 #2
    end
  endevent
  event 34 0x00C3
    ssXAStop #0
    ssNpcDisable 0x8200
    ssNpcSetVisibilityDistances #0 0x0000
    ssVarSet 0x8000 #2
    ssScriptEnable #13
    ssScriptEnable #14
    ssScriptEnable #15
    ssScriptEnable #19
    ssScriptDisable #20
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x00000901
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x160
  event 1 0x0000
    ssVarSet #5 0x0062
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #0
    ssScriptEnable #16
    ssScriptEnable #17
    ssScriptEnable #18
    ssGobjHide 0x0082
    ssGobjHide 0x0083
    ssGobjHide 0x0084
    ssBoxDisable #58
    ssBoxDisable #5
    ssBoxDisable #22
    ssNpcSetHitpoints 0x0086 0x03E8
    ssNpcSetHitpoints 0x0087 0x03E8
    ssNpcCASAction 0x00A9 0x005A
    ssNpcCASAction 0x00AA 0x005A
    ssNpcCASAction 0x00AB 0x005A
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssScriptEnable #20
      ssVarSet #8 0x0001
    endif
    end
  endevent
  event 16 0x0000
    ssNpcCASAction 0x00A9 0x005A
    ssNpcCASAction 0x00AA 0x005A
    ssNpcCASAction 0x00AB 0x005A
    end
  endevent
  leftover 0x00000000
endscript
