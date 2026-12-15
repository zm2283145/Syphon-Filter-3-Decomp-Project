; LONDON1.SS: 21 level scripts (format: docs/LEVEL_SCRIPTS.md)

script SOUNDSCRIPT
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssCmd4B #36
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0011
    then
      ssCmd4B #37
    endif
    if
      cond ssBoxIsInUse 0x0011 /not
    then
      ssCmd4B #36
    endif
    if
      cond ssBoxIsInUse 0x003D
    then
      ssCmd4C #39 0x0115
    endif
    end
  endevent
  event 3 0x003D
    ssCmd4C #39 0x0115
    end
  endevent
  event 4 0x003D
    ssCmd4D #39
    end
  endevent
  event 3 0x0011
    ssCmd4D #36
    ssCmd4B #37
    end
  endevent
  event 4 0x0011
    ssCmd4D #37
    ssCmd4B #36
    end
  endevent
  leftover 0x00000000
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
    ssNpcSetTexture 0x00F0 #1
    ssNpcSetTexture #9 0x0002
    ssNpcSetTexture #10 0x0002
    ssNpcSetTexture #11 0x0003
    ssNpcSetTexture #12 0x0003
    ssNpcSetTexture #35 0x0000
    ssNpcSetTexture #104 0x0006
    ssNpcSetTexture #105 0x0007
    ssNpcSetTexture #106 0x0006
    ssNpcSetTexture #107 0x0007
    ssNpcSetTexture #108 0x0006
    ssNpcSetTexture #109 0x0007
    ssNpcSetTexture #110 0x0006
    ssNpcSetTexture #13 0x0006
    ssNpcSetTexture #14 0x0007
    ssNpcSetTexture #15 0x0006
    ssNpcSetTexture #16 0x0007
    ssNpcSetTexture #17 0x0006
    ssNpcSetTexture #18 0x0007
    ssNpcSetTexture 0x00FC #7
    ssNpcSetTexture 0x0140 #0
    ssNpcSetTexture 0x0141 #5
    ssNpcSetTexture 0x0142 #8
    ssNpcSetTexture 0x0143 #9
    ssNpcSetTexture 0x0144 #10
    ssNpcSetTexture 0x0145 #11
    ssNpcSetTexture 0x0148 #0
    ssNpcSetTexture 0x0149 #5
    ssNpcSetTexture 0x014A #8
    ssNpcSetTexture 0x014B #9
    ssNpcSetTexture 0x014C #10
    ssNpcSetTexture 0x014D #11
    ssNpcSetTexture 0x014E #0
    ssNpcSetTexture 0x014F #5
    ssNpcSetTexture 0x010A #7
    ssNpcSetTexture 0x010B #11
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
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0005
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0009
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x000E
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0012
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0015
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0016
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0017
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0018
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0019
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x001A
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x001B
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x001C
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x001D
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x001E
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x001F
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0020
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0021
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0022
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0023
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0024
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0025
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0026
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0027
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0028
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0029
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x002A
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x002B
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x002C
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x002D
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x002E
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x002F
    ssNpcSetTexture THIS #7
    end
  endevent
  leftover 0x00000000
endscript

script NPCSWAP
  flags 0x00000401
  data 0x0000 0x0000 0x0000 0x0000
  start event 1 +47
  event 1 0x0000
    ssModelOp #0 0x0001
    ssModelOp #1 0x0140
    ssVarSet #1 0x0000
    ssVarSet #0 0x0000
    ssVarSet #2 0x0001
    ssVarSet #3 0x0000
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet 0x8001 #1
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet 0x8001 #2
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
    then
      ssVarSet 0x8001 #3
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x0000 0x0000 /and
      cond ssVarIsEqual 0x0001 0x0000 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSet 0x8001 #4
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssVarSet 0x8001 #0
      ssModelOp #3 0x0140
      ssModelOp #3 0x000C
      ssModelOp #3 0x000A
      ssModelOp #3 0x00F0
      ssModelOp #1 0x000C
      ssVarSet #1 0x0000
      ssVarSet #0 0x0001
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
    endif
    if
      cond ssVarIsEqual 0x8001 0x0002
    then
      ssVarSet 0x8001 #0
      ssModelOp #3 0x0140
      ssModelOp #3 0x000C
      ssModelOp #3 0x000A
      ssModelOp #3 0x00F0
      ssModelOp #1 0x000A
      ssVarSet #1 0x0001
      ssVarSet #0 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0000
    endif
    if
      cond ssVarIsEqual 0x8001 0x0003
    then
      ssVarSet 0x8001 #0
      ssModelOp #3 0x0140
      ssModelOp #3 0x000C
      ssModelOp #3 0x000A
      ssModelOp #3 0x00F0
      ssModelOp #1 0x0140
      ssVarSet #1 0x0000
      ssVarSet #0 0x0000
      ssVarSet #2 0x0001
      ssVarSet #3 0x0000
    endif
    if
      cond ssVarIsEqual 0x8001 0x0004
    then
      ssVarSet 0x8001 #0
      ssModelOp #3 0x0140
      ssModelOp #3 0x000C
      ssModelOp #3 0x000A
      ssModelOp #3 0x00F0
      ssModelOp #1 0x00F0
      ssVarSet #1 0x0000
      ssVarSet #0 0x0000
      ssVarSet #2 0x0000
      ssVarSet #3 0x0001
    endif
    end
  endevent
  leftover 0x00F07983
endscript

script CRANEEPISODE
  flags 0x0F060A01
  data 0x000D 0x000E 0x000F 0x0010 0x0011 0x0012 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start events +160
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssGobjEnable 0x00F1
    ssGobjSetActivationDist 0x00F0
    end
  endevent
  event 16 0x0000
    ssFogTerrain 0x0AF0 #3
    ssNpcTeleportToPoint 0x00F0 #6
    ssNpcCrouch 0x00F0 #1
    ssDo #0
    ssNpcChangeWeapon 0x00F0 #0
    end
  endevent
  event 33 0x00F1
    ssGeneratorBegone #1
    ssGeneratorBegone #2
    ssGeneratorBegone #3
    ssGeneratorBegone #4
    ssGeneratorBegone #5
    ssGeneratorBegone #6
    ssGeneratorBegone #7
    ssGeneratorBegone #8
    ssGeneratorBegone #9
    ssGeneratorBegone #10
    ssGeneratorBegone #11
    ssGeneratorBegone #12
    ssGeneratorBegone #13
    ssGeneratorBegone #14
    ssGeneratorBegone #15
    ssGabeTeleport 0x00F7 #43
    ssNpcEnable 0x00F0
    ssNpcRun 0x00F0 #1
    ssNpcForcePath 0x00F0 #4
    ssXAPlay #122
    ssTimerSet #6 0x0078
    end
  endevent
  event 5 0x007A
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssVarSet #9 0x0001
      ssXAPlay 0x00A0
    endif
    end
  endevent
  event 8 0x0006
    ssNpcCrouch 0x00F0 #0
    ssNpcRun 0x00F0 #1
    ssNpcForcePath 0x00F0 #5
    end
  endevent
  event 34 0x00F1
    ssVarSet #9 0x0001
    ssXAStop #0
    ssNpcTeleportToPoint 0x00F0 #6
    ssNpcCrouch 0x00F0 #1
    ssDo #0
    ssNpcChangeWeapon 0x00F0 #0
    ssNpcSetHitpoints 0x00F0 0x00FA
    ssGabeTeleport 0x00F8 #44
    ssNpcRun 0x8600 #1
    ssNpcSetTarget 0x8600 0x00F0
    ssGobjSetDisableNever 0x8600 #1
    ssGobjSetActivationDist 0x8600
    ssNpcEnable #13
    ssNpcEnable #18
    ssNpcForcePath #13 0x0002
    ssNpcForcePath #18 0x0002
    ssBoxEnable #23
    ssBoxEnable #71
    ssTimerSet #14 0x02EE
    ssFogTerrain 0x0AF0 #3
    ssCmd08 #4 0x0008
    ssCmd08 #0 0x0009
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8600 /all
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0063
      ssTimerSet #14 0x0000
      ssTimerSet #7 0x001E
    endif
    end
  endevent
  event 8 0x000E
    if
      cond ssNpcIsDead 0x8600 /all
    then
      ssTimerSet #7 0x001E
    endif
    if
      cond ssNpcIsDead 0x8600 /not,all
      cond ssNpcIsActive 0x8600 /not,and,any
    then
      ssTimerSet #7 0x001E
    endif
    if
      cond ssNpcIsDead 0x8600 /not,all
      cond ssNpcIsActive 0x8600 /and,any
    then
      ssGobjDamage 0x00F0 0x03E8
      ssGobjDamage 0x00F0 0x03E8
    endif
    end
  endevent
  event 3 0x0047
    ssBoxDisable #71
    ssXAPlay 0x0118
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssCmd08 #2 0x0009
    end
  endevent
  event 9 0x00F0
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcStop 0x00F0
      ssNpcCrouch 0x00F0 #1
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcForcePath 0x00F0 #6
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcCrouch 0x00F0 #1
      ssDo #0
      ssNpcChangeWeapon 0x00F0 #0
    endif
    end
  endevent
  event 11 0x0000
    ssNpcCrouch 0x00F0 #1
    ssGobjForceSorting 0x00F0 #4
    end
  endevent
  event 40 0x00F0
    ssCmd08 #2 0x0009
    ssXAStop #0
    ssScriptDisable #3
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0006
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssVarSet #7 0x0063
      ssTimerSet #7 0x0021
    endif
    end
  endevent
  event 8 0x0007
    ssNpcInvulnerable 0x00F0
    ssXAPlay 0x01C7
    end
  endevent
  event 5 0x01C7
    ssGobjEnable #43
    end
  endevent
  event 13 0x000D
    ssVarInc #6
    ssNpcEnable #15
    ssNpcForcePath #15 0x0002
    ssTimerSet #8 0x0032
    end
  endevent
  event 13 0x000E
    ssVarInc #6
    ssTimerSet #9 0x0050
    end
  endevent
  event 13 0x000F
    ssVarInc #6
    ssNpcEnable #14
    ssNpcForcePath #14 0x0002
    ssTimerSet #10 0x0032
    end
  endevent
  event 13 0x0010
    ssVarInc #6
    ssNpcEnable #17
    ssNpcForcePath #17 0x0002
    ssTimerSet #11 0x0032
    end
  endevent
  event 13 0x0011
    ssVarInc #6
    ssTimerSet #12 0x0050
    end
  endevent
  event 13 0x0012
    ssVarInc #6
    ssNpcEnable #16
    ssNpcForcePath #16 0x0002
    ssTimerSet #13 0x0032
    end
  endevent
  event 8 0x0008
    ssNpcDisable #13
    end
  endevent
  event 8 0x0009
    ssNpcDisable #14
    end
  endevent
  event 8 0x000A
    ssNpcDisable #15
    end
  endevent
  event 8 0x000B
    ssNpcDisable #16
    end
  endevent
  event 8 0x000C
    ssNpcDisable #17
    end
  endevent
  event 8 0x000D
    ssNpcDisable #18
    end
  endevent
  event 9 0x000D
    ssNpcSetFireMode #13 0x0003
    ssTimerSet #0 0x0078
    end
  endevent
  event 9 0x000E
    ssNpcSetFireMode #14 0x0003
    ssTimerSet #1 0x0078
    end
  endevent
  event 9 0x000F
    ssNpcSetFireMode #15 0x0003
    ssNpcCrouch #15 0x0001
    ssTimerSet #2 0x0078
    end
  endevent
  event 9 0x0010
    ssNpcSetFireMode #16 0x0003
    ssTimerSet #3 0x0078
    end
  endevent
  event 9 0x0011
    ssNpcSetFireMode #17 0x0003
    ssTimerSet #4 0x0078
    end
  endevent
  event 9 0x0012
    ssNpcSetFireMode #18 0x0003
    ssNpcCrouch #18 0x0001
    ssTimerSet #5 0x0078
    end
  endevent
  event 8 0x0000
    if
      cond ssNpcIsDown 0x000D /not
    then
      ssGobjDamage 0x00F0 #50
    endif
    end
  endevent
  event 8 0x0001
    if
      cond ssNpcIsDown 0x000E /not
    then
      ssGobjDamage 0x00F0 #50
    endif
    end
  endevent
  event 8 0x0002
    if
      cond ssNpcIsDown 0x000F /not
    then
      ssGobjDamage 0x00F0 #50
    endif
    end
  endevent
  event 8 0x0003
    if
      cond ssNpcIsDown 0x0010 /not
    then
      ssGobjDamage 0x00F0 #50
    endif
    end
  endevent
  event 8 0x0004
    if
      cond ssNpcIsDown 0x0011 /not
    then
      ssGobjDamage 0x00F0 #50
    endif
    end
  endevent
  event 8 0x0005
    if
      cond ssNpcIsDown 0x0012 /not
    then
      ssGobjDamage 0x00F0 #50
    endif
    end
  endevent
  leftover 0x40430000
endscript

script DEBUGMAGGIE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssVarSet 0x8001 #4
    end
  endevent
  event 32 0x00F0
    ssScriptEnable #3
    ssScriptDisable #4
    end
  endevent
  leftover 0xE00EFF00
endscript

script BOTTOMFLOORACTIVATION
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssGeneratorEnable #7
    ssGeneratorEnable #8
    ssGeneratorEnable #9
    ssGeneratorEnable #10
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    end
  endevent
  event 3 0x0003
    ssGeneratorEnable #23
    ssGeneratorEnable #24
    end
  endevent
  event 4 0x0003
    ssGeneratorDisable #23
    ssGeneratorDisable #24
    end
  endevent
  event 3 0x0001
    ssGeneratorDisable #1
    ssGeneratorDisable #2
    ssGeneratorDisable #3
    ssGeneratorDisable #4
    ssGeneratorDisable #5
    ssGeneratorDisable #6
    ssGeneratorDisable #7
    ssGeneratorDisable #8
    ssGeneratorDisable #9
    ssGeneratorDisable #10
    ssGeneratorDisable #11
    ssGeneratorDisable #12
    ssGeneratorDisable #13
    ssGeneratorDisable #14
    ssGeneratorDisable #15
    end
  endevent
  event 4 0x0001
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssGeneratorEnable #7
    ssGeneratorEnable #8
    ssGeneratorEnable #9
    ssGeneratorEnable #10
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    end
  endevent
  event 3 0x0002
    ssGeneratorDisable #1
    ssGeneratorDisable #2
    ssGeneratorDisable #3
    ssGeneratorDisable #4
    ssGeneratorDisable #5
    ssGeneratorDisable #6
    ssGeneratorDisable #7
    ssGeneratorDisable #8
    ssGeneratorDisable #9
    ssGeneratorDisable #10
    ssGeneratorDisable #11
    ssGeneratorDisable #12
    ssGeneratorDisable #13
    ssGeneratorDisable #14
    ssGeneratorDisable #15
    end
  endevent
  event 4 0x0002
    ssGeneratorEnable #2
    ssGeneratorEnable #3
    ssGeneratorEnable #4
    ssGeneratorEnable #5
    ssGeneratorEnable #6
    ssGeneratorEnable #7
    ssGeneratorEnable #8
    ssGeneratorEnable #9
    ssGeneratorEnable #10
    ssGeneratorEnable #11
    ssGeneratorEnable #12
    ssGeneratorEnable #13
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    end
  endevent
  leftover 0x00000000
endscript

script BOTTOMFLOORLASTMISC
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssScriptEnable #5
    end
  endevent
  event 3 0x0043
    ssScriptEnable #4
    ssBoxDisable #67
    end
  endevent
  leftover 0x00000000
endscript

script TOPFLOORBATTLE
  flags 0x00FF0001
  start events +0
  event 3 0x0041
    ssGeneratorEnable #45
    ssGeneratorEnable #46
    end
  endevent
  event 4 0x0041
    ssGeneratorDisable #45
    ssGeneratorDisable #46
    end
  endevent
  event 3 0x0042
    ssGeneratorEnable #47
    end
  endevent
  event 4 0x0042
    ssGeneratorDisable #47
    end
  endevent
  event 3 0x0021
    ssGeneratorEnable #29
    ssGeneratorEnable #30
    ssGeneratorEnable #31
    ssGeneratorEnable #32
    ssGeneratorEnable #33
    ssGeneratorEnable #34
    ssGeneratorEnable #35
    ssGeneratorEnable #36
    ssGeneratorEnable #37
    ssGeneratorEnable #38
    ssGeneratorEnable #39
    ssGeneratorEnable #40
    ssGeneratorEnable #41
    ssGeneratorEnable #42
    ssGeneratorEnable #43
    ssGeneratorEnable #44
    end
  endevent
  leftover 0x00000000
endscript

script GALLEYBATTLE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable #33
    ssScriptEnable #7
    end
  endevent
  event 3 0x001C
    ssGeneratorEnable #27
    ssGeneratorEnable #28
    end
  endevent
  event 3 0x001A
    ssGeneratorDisable #27
    ssGeneratorDisable #28
    end
  endevent
  event 3 0x001D
    ssGeneratorEnable #27
    ssGeneratorEnable #28
    end
  endevent
  event 3 0x001B
    ssGeneratorDisable #27
    ssGeneratorDisable #28
    end
  endevent
  event 3 0x0026
    ssNpcEnable #109
    end
  endevent
  event 3 0x0024
    ssNpcDisable #109
    end
  endevent
  event 3 0x0025
    ssNpcDisable #109
    end
  endevent
  leftover 0x00000000
endscript

script MEETINGFLOORRAMPAGE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjHide #21
    ssGobjShow #25
    ssGobjHide #22
    ssGobjShow #23
    ssGobjShow #24
    ssGobjHide 0x00FA
    ssGobjShow 0x00FB
    end
  endevent
  event 3 0x003B
    ssNpcEnable #107
    ssNpcEnable #108
    end
  endevent
  event 4 0x003B
    ssNpcDisable #107
    ssNpcDisable #108
    end
  endevent
  event 3 0x0038
    ssGeneratorEnable #16
    ssGeneratorEnable #17
    ssGeneratorEnable #18
    ssGeneratorEnable #19
    ssGeneratorEnable #20
    ssGeneratorEnable #21
    ssGeneratorEnable #22
    end
  endevent
  event 3 0x0036
    ssGeneratorDisable #16
    ssGeneratorDisable #17
    ssGeneratorDisable #18
    ssGeneratorDisable #19
    ssGeneratorDisable #20
    ssGeneratorDisable #21
    ssGeneratorDisable #22
    end
  endevent
  event 3 0x0039
    ssGeneratorEnable #16
    ssGeneratorEnable #17
    ssGeneratorEnable #18
    ssGeneratorEnable #19
    ssGeneratorEnable #20
    ssGeneratorEnable #21
    ssGeneratorEnable #22
    end
  endevent
  event 3 0x0037
    ssGeneratorDisable #16
    ssGeneratorDisable #17
    ssGeneratorDisable #18
    ssGeneratorDisable #19
    ssGeneratorDisable #20
    ssGeneratorDisable #21
    ssGeneratorDisable #22
    end
  endevent
  leftover 0x00000000
endscript

script CAPTAINSQUARTERS
  flags 0x01000101
  data 0x0000 0x0000
  timers 0
  timerpad 0x4542
  start event 0 +14
  event 1 0x0000
    ssCmd08 #0 0x0004
    ssCmd08 #4 0x0005
    ssGobjSetDisableNever #10 0x0001
    ssGobjSetActivationDist #10
    ssNpcEnable #10
    ssNpcForcePath #10 0x0009
    ssNpcWalk #10 0x0001
    ssGobjSetDisableNever #106 0x0001
    ssGobjSetActivationDist #106
    ssNpcEnable #106
    ssNpcCrouch #110 0x0001
    if
      cond ssNpcIsDown 0x000B /not
    then
      ssCmd00 #13
      ssXAPlay 0x0233
    endif
    end
  endevent
  event 3 0x0030
    ssGobjSetDisableNever #10 0x0000
    ssGobjSetActivationDist #106
    ssNpcDisable #10
    ssGobjSetDisableNever #106 0x0000
    ssNpcDisable #106
    end
  endevent
  event 3 0x0012
    ssNpcEnable #10
    ssNpcEnable #106
    end
  endevent
  event 9 0x000A
    if
      cond ssDATAIsEqual 0x0009
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssNpcMoveNormal #10
      ssNpcWalk #10 0x0000
      ssNpcDestinationPoint #10 0x000A
    endif
    if
      cond ssDATAIsEqual 0x0009
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssNpcMoveNormal #10
      ssNpcWalk #10 0x0000
      ssNpcDestinationPoint #10 0x000B
    endif
    if
      cond ssDATAIsEqual 0x0009
      cond ssVarIsEqual 0x0000 0x0002 /and
    then
      ssNpcMoveNormal #10
      ssNpcWalk #10 0x0000
      ssNpcDestinationPoint #10 0x000A
    endif
    if
      cond ssDATAIsEqual 0x0009
      cond ssVarIsEqual 0x0000 0x0003 /and
    then
      ssNpcMoveNormal #10
      ssNpcWalk #10 0x0000
      ssNpcDestinationPoint #10 0x000C
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssNpcMoveNormal #10
      ssTimerSet #0 0x00C8
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcMoveNormal #10
      ssTimerSet #0 0x00C8
    endif
    if
      cond ssDATAIsEqual 0x000C
    then
      ssNpcMoveNormal #10
      ssTimerSet #0 0x00C8
    endif
    end
  endevent
  event 25 0x000A
    ssXAPlayGobjLow 0x020C #10
    ssNpcSetAwareness #106 0x0002
    ssNpcDestinationPoint #106 0x0008
    end
  endevent
  event 9 0x006A
    if
      cond ssNpcIsDown 0x006A /not
    then
      ssXAPlayGobjLow 0x01C5 0x006A
    endif
    ssNpcMoveNormal #106
    end
  endevent
  event 40 0x006A
    if
      cond ssXAIsPlaying 0x01C5
    then
      ssXAStop #0
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetTargetHitProbability #10 0x0003
    end
  endevent
  event 3 0x0007
    ssVarSet #0 0x0001
    end
  endevent
  event 3 0x0006
    ssVarSet #0 0x0002
    end
  endevent
  event 3 0x0008
    ssVarSet #0 0x0003
    end
  endevent
  event 3 0x0015
    ssBoxDisable #21
    ssXARadio 0x013D #0
    end
  endevent
  event 3 0x0016
    ssBoxDisable #21
    ssBoxDisable #22
    ssVarSet 0x8000 #5
    end
  endevent
  event 40 0x000A
    if
      cond ssXAIsPlaying 0x020C
    then
      ssXAStop #0
    endif
    ssBoxDisable #21
    ssBoxDisable #22
    ssVarSet 0x8000 #4
    end
  endevent
  event 3 0x0028
    if
      cond ssNpcIsDown 0x006E /not
    then
      ssNpcEnable #110
    endif
    end
  endevent
  event 4 0x0028
    ssNpcDisable #110
    end
  endevent
  event 3 0x0027
    ssBoxDisable #39
    ssNpcSetHeadShot #110 0x0001
    ssNpcSetTargetModifier #110 0x0007
    end
  endevent
  tail 0x000A
  leftover 0x0004FE05
endscript

script DUMBWAITER
  flags 0x02000101
  data 0x0000 0x0000
  timers 0 0
  start events +16
  event 1 0x0000
    ssGobjHide #26
    end
  endevent
  event 10 0x0022
    ssGobjEnable #27
    end
  endevent
  event 33 0x001B
    ssGabeTeleport #32 0x000C
    ssGobjShow #26
    ssTimerSet #0 0x0016
    end
  endevent
  event 8 0x0000
    end
  endevent
  event 34 0x001B
    ssGobjEnable #28
    end
  endevent
  event 8 0x0001
    ssGobjMessage #26 0x0021
    ssCmd4B #47
    end
  endevent
  event 21 0x001A
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssCmd4D #47
      ssCmd4B #48
      ssGobjEnable #28
      ssVarSet #0 0x0001
    endif
    end
  endevent
  event 33 0x001C
    ssVarSet 0x8004 #1
    ssGobjMessage 0x0114 #45
    ssGabeTeleport #33 0x0044
    ssGobjHide #26
    ssXARadio 0x0087 #1
    end
  endevent
  event 34 0x001C
    ssXAStop #0
    ssVarSet 0x8001 #2
    ssScriptEnable #10
    ssScriptDisable #11
    end
  endevent
  tail 0xFF00
  leftover 0x0000C803
endscript

script ENGINEERWITNESS
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 3 +1
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      if
        cond ssNpcIsActive 0x0023
        cond ssNpcIsDown 0x0023 /not,and
      then
        ssNpcSurrender #35 0x0001
      endif
    endif
    end
  endevent
  event 14 0x0023
    if
      cond ssVarIsEqual 0x0001 0x0000
      cond ssNpcIsDown 0x0023 /not,and
    then
      ssXAPlayGobjLow 0x0231 #35
      ssNpcDestinationPoint #35 0x0009
      ssVarSet #1 0x0001
      ssNpcRun #35 0x0001
    endif
    end
  endevent
  event 9 0x0023
    ssVarSet #2 0x0001
    ssNpcCrouch #35 0x0001
    ssNpcSurrender #35 0x0001
    ssVarSet #1 0x0002
    end
  endevent
  event 40 0x0023
    ssXAStop #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssGabeIsNear 0x0023 0x0010 /and
      cond ssNpcIsDown 0x0023 /not,and
    then
      ssVarSet #1 0x0063
      ssXAPlayGobjLow 0x020A #35
    endif
    end
  endevent
  event 3 0x000F
    if
      cond ssNpcIsDown 0x0023 /not
      cond ssNpcIsActive 0x0023 /not,and
    then
      ssNpcEnable #35
    endif
    end
  endevent
  event 3 0x000D
    if
      cond ssNpcIsActive 0x0023
    then
      ssNpcDisable #35
    endif
    if
      cond ssNpcIsDown 0x0023
    then
      ssNpcDisable #35
      ssScriptDisable #12
    endif
    end
  endevent
  event 3 0x0010
    if
      cond ssNpcIsDown 0x0023 /not
      cond ssNpcIsActive 0x0023 /not,and
    then
      ssNpcEnable #35
    endif
    end
  endevent
  event 3 0x000E
    if
      cond ssNpcIsActive 0x0023
    then
      ssNpcDisable #35
    endif
    if
      cond ssNpcIsDown 0x0023
    then
      ssNpcDisable #35
      ssScriptDisable #12
    endif
    end
  endevent
  tail 0x000F
  leftover 0x0006FE07
endscript

script GALLEYFLOOR
  flags 0x01000501
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x5241
  start event 4 +23
  event 1 0x0000
    ssScriptDisable #12
    ssGobjEnable #66
    end
  endevent
  event 33 0x0042
    ssVarSet 0x8001 #1
    ssVarSet 0x8002 #8
    ssGabeTeleport #68 0x0034
    ssNpcEnable #104
    ssNpcEnable #11
    ssNpcStop #104
    ssNpcStop #11
    ssNpcWalk #11 0x0001
    ssNpcWalk #104 0x0001
    ssGobjShow #41
    ssGobjHide #42
    ssNpcForcePath #11 0x0001
    ssNpcForcePath #104 0x0001
    ssTimerSet #0 0x001E
    end
  endevent
  event 8 0x0000
    ssXAPlay #110
    end
  endevent
  event 34 0x0042
    ssCheckpoint #0
    ssTimerSet #0 0x0000
    ssXAStop #0
    ssGabeTeleport #67 0x000F
    ssNpcWalk #104 0x0000
    ssNpcForcePath #11 0x000F
    ssNpcTeleportToPoint #104 0x000A
    ssNpcDisable #104
    ssNpcEnable #105
    ssBoxEnable #32
    ssScriptEnable #11
    ssVarSet 0x8000 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssGabeIsNear 0x000B 0x0008 /and
      cond ssVarIsEqual 0x0003 0x0000 /and
      cond ssNpcIsDown 0x000B /not,and
    then
      ssVarSet #1 0x0063
      ssVarSet #3 0x0001
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssGabeIsNear 0x0068 0x000A /and
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssNpcIsDown 0x0068 /not,and
    then
      ssVarSet #2 0x0063
      ssVarSet #4 0x0001
    endif
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssVarSet 0x8004 0x0063
      ssNpcDisable #11
      ssNpcDisable #104
      ssNpcDisable #105
      ssLevelDisableGenerators #0
      ssLevelDisableNPCs #0
      ssBoxDisable #5
      ssScriptDisable #13
    endif
    end
  endevent
  event 25 0x000B
    ssNpcSetTarget #11 0x0114
    ssXAPlayGobjLow 0x020B #11
    ssNpcSurrender #11 0x0001
    ssVarSet #1 0x0001
    end
  endevent
  event 40 0x000B
    ssXAStop #0
    end
  endevent
  event 9 0x000B
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop #11
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssNpcMoveNormal #11
      ssNpcStop #11
    endif
    end
  endevent
  event 9 0x0068
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcStop #104
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssNpcMoveNormal #104
      ssNpcStop #104
    endif
    end
  endevent
  event 25 0x0068
    ssVarSet #2 0x0001
    end
  endevent
  event 40 0x0068
    ssXAStop #0
    end
  endevent
  event 3 0x0020
    if
      cond ssNpcIsActive 0x000B /not
      cond ssNpcIsDown 0x000B /not,and
    then
      ssNpcEnable #11
    endif
    if
      cond ssNpcIsActive 0x0069 /not
      cond ssNpcIsDown 0x0069 /not,and
    then
      ssNpcEnable #105
    endif
    end
  endevent
  event 3 0x001F
    ssNpcDisable #11
    ssNpcDisable #105
    end
  endevent
  event 3 0x0023
    if
      cond ssNpcIsActive 0x0068 /not
      cond ssNpcIsDown 0x0068 /not,and
    then
      ssNpcEnable #104
    endif
    end
  endevent
  event 3 0x0022
    ssNpcDisable #104
    end
  endevent
  event 3 0x0005
    end
  endevent
  tail 0x4720
  leftover 0x656C6C61
endscript

script INITIALWORKERS
  flags 0x00000201
  data 0x0000 0x0000
  start event 2 +3
  event 1 0x0000
    ssBoxDisable 0x008A
    ssBoxDisable 0x008B
    ssGobjLookAt 0x0145 0x014E
    ssNpcEnable 0x0143
    ssNpcEnable 0x014D
    ssNpcCrouch 0x0143 #1
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8002 0x0008
    then
      ssVarSet 0x8002 #0
      ssScriptDisable #14
    endif
    end
  endevent
  event 3 0x0054
    if
      cond ssNpcIsDown 0x0141 /not
    then
      ssNpcEnable 0x0141
    endif
    end
  endevent
  event 3 0x0053
    ssNpcDisable 0x0141
    end
  endevent
  event 3 0x0057
    if
      cond ssNpcIsDown 0x0142 /not
    then
      ssNpcEnable 0x0142
    endif
    end
  endevent
  event 3 0x0055
    ssNpcDisable 0x0142
    end
  endevent
  event 3 0x0056
    ssNpcDisable 0x0142
    end
  endevent
  event 3 0x005A
    if
      cond ssNpcIsDown 0x0143 /not
    then
      ssNpcEnable 0x0143
    endif
    end
  endevent
  event 3 0x0058
    ssNpcDisable 0x0143
    end
  endevent
  event 3 0x0059
    ssNpcDisable 0x0143
    end
  endevent
  event 3 0x005D
    if
      cond ssNpcIsDown 0x0144 /not
    then
      ssNpcEnable 0x0144
    endif
    end
  endevent
  event 3 0x005B
    ssNpcDisable 0x0144
    end
  endevent
  event 3 0x005C
    ssNpcDisable 0x0144
    end
  endevent
  event 3 0x0061
    if
      cond ssNpcIsDown 0x0145 /not
    then
      ssNpcEnable 0x0145
    endif
    end
  endevent
  event 3 0x0062
    if
      cond ssNpcIsDown 0x0145 /not
    then
      ssNpcEnable 0x0145
    endif
    end
  endevent
  event 3 0x005F
    ssNpcDisable 0x0145
    end
  endevent
  event 3 0x0060
    ssNpcDisable 0x0145
    end
  endevent
  event 25 0x0145
    ssVarSet #0 0x0001
    ssNpcEnable 0x014E
    ssNpcDestinationPoint 0x014E #1
    ssBoxEnable 0x008A
    ssBoxEnable 0x008B
    ssGobjLookAt 0x0145 0x0114
    end
  endevent
  event 3 0x0065
    if
      cond ssNpcIsDown 0x0148 /not
    then
      ssNpcEnable 0x0148
    endif
    end
  endevent
  event 3 0x0066
    if
      cond ssNpcIsDown 0x0148 /not
    then
      ssNpcEnable 0x0148
    endif
    end
  endevent
  event 3 0x0063
    ssNpcDisable 0x0148
    end
  endevent
  event 3 0x0064
    ssNpcDisable 0x0148
    end
  endevent
  event 3 0x0069
    if
      cond ssNpcIsDown 0x0149 /not
    then
      ssNpcEnable 0x0149
    endif
    end
  endevent
  event 3 0x006A
    if
      cond ssNpcIsDown 0x0149 /not
    then
      ssNpcEnable 0x0149
    endif
    end
  endevent
  event 3 0x0067
    ssNpcDisable 0x0149
    end
  endevent
  event 3 0x0068
    ssNpcDisable 0x0149
    end
  endevent
  event 3 0x006F
    if
      cond ssNpcIsDown 0x014A /not
    then
      ssNpcEnable 0x014A
    endif
    end
  endevent
  event 3 0x0070
    if
      cond ssNpcIsDown 0x014A /not
    then
      ssNpcEnable 0x014A
    endif
    end
  endevent
  event 3 0x0071
    if
      cond ssNpcIsDown 0x014A /not
    then
      ssNpcEnable 0x014A
    endif
    end
  endevent
  event 3 0x006B
    ssNpcDisable 0x014A
    end
  endevent
  event 3 0x006C
    ssNpcDisable 0x014A
    end
  endevent
  event 3 0x006D
    ssNpcDisable 0x014A
    end
  endevent
  event 3 0x006E
    ssNpcDisable 0x014A
    end
  endevent
  event 3 0x0075
    if
      cond ssNpcIsDown 0x014B /not
    then
      ssNpcEnable 0x014B
    endif
    end
  endevent
  event 3 0x0076
    if
      cond ssNpcIsDown 0x014B /not
    then
      ssNpcEnable 0x014B
    endif
    end
  endevent
  event 3 0x0077
    if
      cond ssNpcIsDown 0x014B /not
    then
      ssNpcEnable 0x014B
    endif
    end
  endevent
  event 3 0x0072
    ssNpcDisable 0x014B
    end
  endevent
  event 3 0x0073
    ssNpcDisable 0x014B
    end
  endevent
  event 3 0x0074
    ssNpcDisable 0x014B
    end
  endevent
  event 3 0x007B
    if
      cond ssNpcIsDown 0x014C /not
    then
      ssNpcEnable 0x014C
    endif
    end
  endevent
  event 3 0x007C
    if
      cond ssNpcIsDown 0x014C /not
    then
      ssNpcEnable 0x014C
    endif
    end
  endevent
  event 3 0x007D
    if
      cond ssNpcIsDown 0x014C /not
    then
      ssNpcEnable 0x014C
    endif
    end
  endevent
  event 3 0x0078
    ssNpcDisable 0x014C
    end
  endevent
  event 3 0x0079
    ssNpcDisable 0x014C
    end
  endevent
  event 3 0x007A
    ssNpcDisable 0x014C
    end
  endevent
  event 3 0x0082
    if
      cond ssNpcIsDown 0x014D /not
    then
      ssNpcEnable 0x014D
    endif
    end
  endevent
  event 3 0x0083
    if
      cond ssNpcIsDown 0x014D /not
    then
      ssNpcEnable 0x014D
    endif
    end
  endevent
  event 3 0x0084
    if
      cond ssNpcIsDown 0x014D /not
    then
      ssNpcEnable 0x014D
    endif
    end
  endevent
  event 3 0x0085
    if
      cond ssNpcIsDown 0x014D /not
    then
      ssNpcEnable 0x014D
    endif
    end
  endevent
  event 3 0x007E
    ssNpcDisable 0x014D
    end
  endevent
  event 3 0x007F
    ssNpcDisable 0x014D
    end
  endevent
  event 3 0x0080
    ssNpcDisable 0x014D
    end
  endevent
  event 3 0x0081
    ssNpcDisable 0x014D
    end
  endevent
  event 3 0x0086
    ssNpcDisable 0x014D
    end
  endevent
  event 4 0x0086
    if
      cond ssNpcIsDown 0x014D /not
    then
      ssNpcEnable 0x014D
    endif
    end
  endevent
  event 3 0x0087
    ssNpcDisable 0x014D
    end
  endevent
  event 4 0x0087
    if
      cond ssNpcIsDown 0x014D /not
    then
      ssNpcEnable 0x014D
    endif
    end
  endevent
  event 3 0x008A
    if
      cond ssNpcIsDown 0x014E /not
    then
      ssNpcEnable 0x014E
    endif
    end
  endevent
  event 3 0x008B
    if
      cond ssNpcIsDown 0x014E /not
    then
      ssNpcEnable 0x014E
    endif
    end
  endevent
  event 3 0x0088
    ssNpcDisable 0x014E
    end
  endevent
  event 3 0x0089
    ssNpcDisable 0x014E
    end
  endevent
  event 3 0x008F
    if
      cond ssNpcIsDown 0x014F /not
    then
      ssNpcEnable 0x014F
    endif
    end
  endevent
  event 3 0x008D
    ssNpcDisable 0x014F
    end
  endevent
  event 3 0x008E
    ssNpcDisable 0x014F
    end
  endevent
  event 25 0x014F
    ssVarSet #1 0x0001
    end
  endevent
  event 3 0x008C
    ssBoxDisable 0x008C
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssGobjEnable 0x0100
      ssNpcDisable 0x0144
      ssNpcDisable 0x014F
      ssNpcEnable 0x010C
      ssNpcEnable 0x010D
    endif
    end
  endevent
  event 33 0x0100
    ssXAPlay #54
    end
  endevent
  event 34 0x0100
    ssXAStop #0
    ssNpcDisable 0x010C
    ssNpcDisable 0x010D
    ssNpcEnable 0x0144
    ssNpcEnable 0x014F
    ssNpcMoveNormal 0x0144
    ssNpcMoveNormal 0x014F
    end
  endevent
  event 3 0x005E
    ssBoxDisable #94
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssNpcIsDown 0x0145 /not,and
    then
      ssGobjEnable 0x0146
    endif
    end
  endevent
  event 33 0x0146
    ssNpcSetHeadAimingTarget 0x0145 0x014E
    ssXAPlay 0x00A8
    end
  endevent
  event 34 0x0146
    ssNpcSetTargetNormal 0x0145
    ssXAStop #0
    end
  endevent
  tail 0x0144
  leftover 0x014F1C00
endscript

script CRANEGUY
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssNpcCrouch 0x0141 #1
    ssGobjForceSorting 0x0141 #5
    ssNpcEnable 0x0141
    end
  endevent
  event 16 0x0000
    if
      cond ssNpcIsDown 0x0141 /not
    then
      ssNpcCrouch 0x0141 #1
      ssGobjForceSorting 0x0141 #5
    endif
    end
  endevent
  event 25 0x0141
    ssNpcSetTarget 0x0141 0x0114
    ssNpcSetTargetModifier 0x0141 #5
    end
  endevent
  event 40 0x0141
    ssXAStop #0
    ssTimerSet #0 0x000A
    end
  endevent
  event 8 0x0000
    ssNpcDisable 0x0141
    ssScriptDisable #15
    end
  endevent
  tail 0x6445
  leftover 0xFF000141
endscript

script MISC
  flags 0x00FF0501
  data 0x0116 0x0117 0x0118 0x0119 0x011A 0x0000
  start 0xD8
  event 1 0x0000
    ssGobjHide 0x8500
    end
  endevent
  event 3 0x0090
    ssBoxDisable 0x0090
    ssXAPlayLow 0x0172
    end
  endevent
  event 3 0x0019
    ssBoxDisable #25
    ssScriptEnable #13
    end
  endevent
  event 3 0x003A
    ssBoxDisable #58
    ssScriptEnable #9
    end
  endevent
  event 3 0x001E
    ssBoxDisable #30
    ssScriptEnable #8
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    ssScriptEnable #6
    end
  endevent
  event 3 0x0033
    ssCmd4C #41 0x007C
    ssGobjMessage #124 0x0021
    end
  endevent
  event 10 0x007D
    ssCmd4C #41 0x007C
    ssGobjMessage #124 0x0021
    end
  endevent
  event 10 0x007E
    ssGobjMessage #124 0x0021
    ssCmd4C #41 0x007C
    end
  endevent
  event 21 0x007C
    ssCmd4D #41
    ssCmd4C #42 0x007C
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x00000101
  data 0x0000 0x0000
  start events +16
  event 1 0x0000
    ssGobjEnable 0x00FF
    end
  endevent
  event 33 0x00FF
    ssCmd4B #36
    ssNpcEnable 0x010B
    ssNpcEnable 0x010A
    ssXAPlay 0x0092
    end
  endevent
  event 5 0x0092
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssXAPlay #40
    endif
    ssNpcDisable 0x010B
    ssNpcDisable 0x010A
    end
  endevent
  event 18 0x00FF
    ssVarSet #0 0x0001
    ssXAStop #0
    end
  endevent
  event 34 0x00FF
    ssXAStop #0
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcDisable 0x010B
    ssNpcDisable 0x010A
    ssScriptEnable #0
    ssScriptEnable #15
    ssScriptEnable #14
    ssScriptDisable #17
    end
  endevent
  tail 0xFF00
  leftover 0x00FFE20E
endscript

script DECOYDUDE
  flags 0x00000101
  data 0x0000 0x0000
  start event 2 +1
  event 1 0x0000
    ssGobjHide #19
    ssGobjShow #42
    ssGeneratorEnable #0
    end
  endevent
  event 6 0x0000
    ssVarSet #0 THIS
    ssNpcForcePath 0x2000 #5
    end
  endevent
  event 9 0x2000
    ssNpcSetTarget 0x2000 0x0114
    ssNpcMoveNormal 0x2000
    end
  endevent
  leftover 0x0000C607
endscript

script OBJECTIVEBUSINESS
  flags 0x00040901
  data 0x0144 0x014F 0x0143 0x0141 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start event 6 +109
  event 1 0x0000
    end
  endevent
  event 3 0x0035
    ssBoxDisable #53
    ssXARadio 0x00E6 #0
    end
  endevent
  event 3 0x0034
    ssBoxDisable #52
    ssCmd08 #2 0x0003
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssBoxEnable #70
    ssBoxEnable #69
    end
  endevent
  event 3 0x0046
    ssBoxDisable #70
    ssXARadio 0x00C5 #0
    end
  endevent
  event 3 0x0045
    ssBoxDisable #69
    ssCmd08 #2 0x0006
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssVarSet 0x8000 #0
      ssCmd08 #0 0x0005
    endif
    if
      cond ssVarIsEqual 0x8000 0x0004
    then
      ssVarSet 0x8000 #0
      ssCmd08 #4 0x0004
    endif
    if
      cond ssVarIsEqual 0x8000 0x0005
    then
      ssVarSet 0x8000 #0
      ssCmd08 #2 0x0004
    endif
    if
      cond ssObjectiveIsCompleted 0x0000
      cond ssObjectiveIsCompleted 0x0001 /and
      cond ssObjectiveIsCompleted 0x0002 /and
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      ssVarSet #4 0x0001
      ssBoxDisable #20
      ssBoxDisable #19
      ssScriptEnable #12
      ssCmd1E #1 0x0002
      ssCmd08 #0 0x0007
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssVarSet #5 0x0063
      ssBoxDisable #12
      ssBoxDisable #5
      ssXARadio #77 0x0000
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #7 0x0000
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #7 0x0000
    endif
    if
      cond ssVarIsEqual 0x0006 0x0003
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #7 0x0000
    endif
    if
      cond ssVarIsEqual 0x0006 0x0004
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #7 0x0000
    endif
    if
      cond ssObjectiveIsCompleted 0x0003
      cond ssObjectiveIsCompleted 0x0004 /and
      cond ssObjectiveIsCompleted 0x0006 /and
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0063
      ssBoxEnable #24
      ssXARadio 0x00E7 #0
      ssCmd08 #0 0x0008
    endif
    end
  endevent
  event 5 0x00E7
    ssXAPlay 0x0235
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssCheckpoint #0
    end
  endevent
  event 3 0x0044
    ssBoxDisable #68
    ssCheckpoint #0
    end
  endevent
  event 3 0x0029
    ssBoxDisable #41
    ssCheckpoint #0
    end
  endevent
  event 10 0x0072
    ssBoxDisable #70
    ssBoxDisable #69
    ssCmd08 #4 0x0006
    end
  endevent
  event 10 0x0073
    ssGobjHide 0x00F9
    ssBoxDisable #53
    ssBoxDisable #52
    ssCmd08 #4 0x0003
    end
  endevent
  event 10 0x0074
    ssGobjShow #20
    ssCmd08 #4 0x0007
    ssBoxDisable #60
    ssScriptEnable #18
    end
  endevent
  event 3 0x003C
    if
      cond ssObjectiveIsCompleted 0x0007 /not
      cond ssVarIsEqual 0x8003 0x0000 /and
    then
      ssCmd08 #2 0x0007
    endif
    end
  endevent
  event 3 0x0014
    ssBoxDisable #20
    ssXARadio 0x009F #0
    end
  endevent
  event 3 0x0013
    if
      cond ssVarIsEqual 0x8003 0x0000
    then
      ssBoxDisable #19
      ssCmd1E #2 0x0002
    endif
    end
  endevent
  event 3 0x000C
    ssVarSet #5 0x0001
    end
  endevent
  event 4 0x000C
    ssVarSet #5 0x0000
    end
  endevent
  event 10 0x006F
    ssGobjShow #6
    ssVarInc #6
    ssVarSet #7 0x0001
    end
  endevent
  event 10 0x0070
    ssGobjShow #7
    ssVarInc #6
    ssVarSet #7 0x0001
    end
  endevent
  event 10 0x0071
    ssGobjShow #8
    ssVarInc #6
    ssVarSet #7 0x0001
    end
  endevent
  tail 0xFE0A
  leftover 0x84000008
endscript

script LEVEL
  flags 0x00000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0xF8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #1
    ssScriptEnable #19
    ssScriptEnable #16
    ssScriptEnable #2
    ssBoxDisable #32
    ssBoxDisable #33
    ssBoxDisable #71
    ssBoxDisable #23
    ssBoxDisable #24
    ssBoxDisable #70
    ssBoxDisable #69
    ssGobjHide #42
    ssGobjHide #41
    ssGobjHide 0x00FB
    ssGobjHide #23
    ssGobjHide #24
    ssGobjHide #25
    ssGobjHide #6
    ssGobjHide #7
    ssGobjHide #8
    ssGobjHide #20
    if
      cond ssBLUE 0x0000
    then
      ssVarSet #3 0x0000
    else
      ssVarSet #3 0x0001
    endif
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssScriptEnable #17
      ssVarSet #5 0x0001
    endif
    end
  endevent
  leftover 0x42454447
endscript
