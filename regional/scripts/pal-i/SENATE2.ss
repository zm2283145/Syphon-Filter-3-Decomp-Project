; SENATE2.SS: 14 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000201
  data 0x0000 0x0000
  start event 1 +21
  event 1 0x0000
    ssModelOp #0 0x0001
    ssModelOp #1 0x0083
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
      ssModelOp #3 0x0084
      ssModelOp #1 0x0083
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x8004 0x0002
    then
      ssVarSet 0x8004 #0
      ssModelOp #3 0x0083
      ssModelOp #1 0x0084
      ssVarSet #0 0x0000
      ssVarSet #1 0x0001
    endif
    end
  endevent
  leftover 0x0005FE0F
endscript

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
    ssNpcSetTexture 0x00CB #0
    ssNpcSetTexture 0x00CC #0
    ssNpcSetTexture 0x0083 #1
    ssNpcSetTexture 0x0084 #5
    ssNpcSetTexture 0x0085 #7
    ssNpcSetTexture 0x0086 #3
    end
  endevent
  leftover 0x00000000
endscript

script DOORSOUNDS
  flags 0x1BFF0001
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start events +0
  event 3 0x001D
    ssCmd4B #37
    ssBoxDisable #29
    ssTimerSet #0 0x000F
    end
  endevent
  event 8 0x0000
    ssGobjHide #9
    ssGobjHide #41
    end
  endevent
  event 3 0x001E
    ssCmd4B #37
    ssBoxDisable #30
    ssTimerSet #1 0x000F
    end
  endevent
  event 8 0x0001
    ssGobjHide #10
    ssGobjHide #42
    end
  endevent
  event 3 0x001F
    ssCmd4B #37
    ssBoxDisable #31
    ssTimerSet #2 0x000F
    end
  endevent
  event 8 0x0002
    ssGobjHide #11
    ssGobjHide #43
    end
  endevent
  event 3 0x0020
    ssCmd4B #37
    ssBoxDisable #32
    ssTimerSet #3 0x000F
    end
  endevent
  event 8 0x0003
    ssGobjHide #12
    ssGobjHide #44
    end
  endevent
  event 3 0x0021
    ssCmd4B #37
    ssBoxDisable #33
    ssTimerSet #4 0x000F
    end
  endevent
  event 8 0x0004
    ssGobjHide #13
    ssGobjHide #45
    end
  endevent
  event 3 0x0022
    ssCmd4B #37
    ssBoxDisable #34
    ssTimerSet #5 0x000F
    end
  endevent
  event 8 0x0005
    ssGobjHide #14
    ssGobjHide #46
    end
  endevent
  event 3 0x0023
    ssCmd4B #37
    ssBoxDisable #35
    ssTimerSet #6 0x000F
    end
  endevent
  event 8 0x0006
    ssGobjHide #15
    ssGobjHide #47
    end
  endevent
  event 3 0x0024
    ssCmd4B #37
    ssBoxDisable #36
    ssTimerSet #7 0x000F
    end
  endevent
  event 8 0x0007
    ssGobjHide #16
    ssGobjHide #48
    end
  endevent
  event 3 0x0025
    ssCmd4B #37
    ssBoxDisable #37
    ssTimerSet #8 0x000F
    end
  endevent
  event 8 0x0008
    ssGobjHide #17
    ssGobjHide #49
    end
  endevent
  event 3 0x0026
    ssCmd4B #37
    ssBoxDisable #38
    ssTimerSet #9 0x000F
    end
  endevent
  event 8 0x0009
    ssGobjHide #18
    ssGobjHide #50
    end
  endevent
  event 3 0x0027
    ssCmd4B #37
    ssBoxDisable #39
    ssTimerSet #10 0x000F
    end
  endevent
  event 8 0x000A
    ssGobjHide #19
    ssGobjHide #51
    end
  endevent
  event 3 0x0028
    ssCmd4B #37
    ssBoxDisable #40
    ssTimerSet #11 0x000F
    end
  endevent
  event 8 0x000B
    ssGobjHide #20
    ssGobjHide #52
    end
  endevent
  event 3 0x0029
    ssCmd4B #37
    ssBoxDisable #41
    ssTimerSet #12 0x000F
    end
  endevent
  event 8 0x000C
    ssGobjHide #21
    ssGobjHide #53
    end
  endevent
  event 3 0x002A
    ssCmd4B #37
    ssBoxDisable #42
    ssTimerSet #13 0x000F
    end
  endevent
  event 8 0x000D
    ssGobjHide #22
    ssGobjHide #54
    end
  endevent
  event 3 0x002B
    ssCmd4B #37
    ssBoxDisable #43
    ssTimerSet #14 0x000F
    end
  endevent
  event 8 0x000E
    ssGobjHide #23
    ssGobjHide #55
    end
  endevent
  event 3 0x002C
    ssCmd4B #37
    ssBoxDisable #44
    ssTimerSet #15 0x000F
    end
  endevent
  event 8 0x000F
    ssGobjHide #26
    ssGobjHide #58
    end
  endevent
  event 3 0x002D
    ssCmd4B #37
    ssBoxDisable #45
    ssTimerSet #16 0x000F
    end
  endevent
  event 8 0x0010
    ssGobjHide #27
    ssGobjHide #59
    end
  endevent
  event 3 0x002E
    ssCmd4B #37
    ssBoxDisable #46
    ssTimerSet #17 0x000F
    end
  endevent
  event 8 0x0011
    ssGobjHide #28
    ssGobjHide #60
    end
  endevent
  event 3 0x002F
    ssCmd4B #37
    ssBoxDisable #47
    ssTimerSet #18 0x000F
    end
  endevent
  event 8 0x0012
    ssGobjHide #29
    ssGobjHide #61
    end
  endevent
  event 3 0x0030
    ssCmd4B #37
    ssBoxDisable #48
    ssTimerSet #19 0x000F
    end
  endevent
  event 8 0x0013
    ssGobjHide #30
    ssGobjHide #62
    end
  endevent
  event 3 0x0031
    ssCmd4B #37
    ssBoxDisable #49
    ssTimerSet #20 0x000F
    end
  endevent
  event 8 0x0014
    ssGobjHide #31
    ssGobjHide #63
    end
  endevent
  event 3 0x0032
    ssCmd4B #37
    ssBoxDisable #50
    ssTimerSet #21 0x000F
    end
  endevent
  event 8 0x0015
    ssGobjHide #32
    ssGobjHide #64
    end
  endevent
  event 3 0x0033
    ssCmd4B #37
    ssBoxDisable #51
    ssTimerSet #22 0x000F
    end
  endevent
  event 8 0x0016
    ssGobjHide #33
    ssGobjHide #65
    end
  endevent
  event 3 0x0034
    ssCmd4B #37
    ssBoxDisable #52
    ssTimerSet #23 0x000F
    end
  endevent
  event 8 0x0017
    ssGobjHide #34
    ssGobjHide #66
    end
  endevent
  event 3 0x0035
    ssCmd4B #37
    ssBoxDisable #53
    ssTimerSet #24 0x000F
    end
  endevent
  event 8 0x0018
    ssGobjHide #35
    ssGobjHide #67
    end
  endevent
  event 3 0x0036
    ssCmd4B #37
    ssBoxDisable #54
    ssTimerSet #25 0x000F
    end
  endevent
  event 8 0x0019
    ssGobjHide #36
    ssGobjHide #68
    end
  endevent
  event 3 0x0037
    ssCmd4B #37
    ssBoxDisable #55
    ssTimerSet #26 0x000F
    end
  endevent
  event 8 0x001A
    ssGobjHide #37
    ssGobjHide #69
    end
  endevent
  leftover 0x00000000
endscript

script XAQUIPS
  flags 0x02161D01
  data 0x0048 0x0049 0x004A 0x004B 0x004C 0x004D 0x004E 0x004F 0x0052 0x0053 0x0054 0x0055 0x0056 0x0057 0x005A 0x005B 0x005C 0x005D 0x005E 0x005F 0x0062 0x0063 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x40C
  event 14 0x8C00
    ssDo #0
    end
  endevent
  event 14 0x8A0C
    ssDo #0
    end
  endevent
  event 40 0x8C00
    ssXAStop #0
    end
  endevent
  event 40 0x8A0C
    ssXAStop #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0019 0x0000
    then
      ssVarSetRandom #22 0x0008
      ssVarInc #22
      ssDo #1
      ssVarSet #25 0x0063
      ssTimerSet #0 0x0190
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0016 0x0001
    then
      ssXAPlayLow 0x01E6
    endif
    if
      cond ssVarIsEqual 0x0016 0x0002
    then
      ssXAPlayLow 0x01AD
    endif
    if
      cond ssVarIsEqual 0x0016 0x0003
    then
      ssXAPlayLow 0x01AE
    endif
    if
      cond ssVarIsEqual 0x0016 0x0004
    then
      ssXAPlayLow 0x0157
    endif
    if
      cond ssVarIsEqual 0x0016 0x0005
    then
      ssXAPlayLow 0x0153
    endif
    if
      cond ssVarIsEqual 0x0016 0x0006
    then
      ssXAPlayLow 0x0154
    endif
    if
      cond ssVarIsEqual 0x0016 0x0007
    then
      ssXAPlayLow 0x01E5
    endif
    if
      cond ssVarIsEqual 0x0016 0x0008
    then
      ssXAPlayLow 0x0184
    endif
    end
  endevent
  event 8 0x0000
    ssVarSet #25 0x0000
    end
  endevent
  leftover 0x00000000
endscript

script MARAQUIPS
  flags 0x02000401
  data 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 5 +12
  event 1 0x0000
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0001
    if
      cond ssGabeIsNear 0x00CC 0x0050
    then
      ssXAPlayGobjLow 0x0131 0x0086
    else
      ssDo #0
    endif
    end
  endevent
  event 5 0x0131
    ssDo #0
    end
  endevent
  event 8 0x0000
    ssVarSet #3 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
      cond ssGabeIsNear 0x00CC 0x0050 /and
    then
      ssVarSetRandom #0 0x0006
      ssVarInc #0
      ssDo #1
      ssVarSet #3 0x0063
      ssTimerSet #0 0x00C8
    else
      ssTimerSet #0 0x0032
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlayGobjLow 0x0158 0x00CC
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      if
        cond ssBoxIsInUse 0x0042
      then
        ssXAPlayGobjLow 0x010A 0x00CC
      else
        ssXAPlayLow 0x010A
      endif
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
    then
      if
        cond ssBoxIsInUse 0x0042
      then
        ssXAPlayGobjLow 0x010B 0x00CC
      else
        ssXAPlayLow 0x010B
      endif
    endif
    if
      cond ssVarIsEqual 0x0000 0x0004
    then
      if
        cond ssBoxIsInUse 0x0042
      then
        ssXAPlayGobjLow 0x01AF 0x00CC
      else
        if
          cond ssHARD 0x0000
        then
          ssXAPlayGobjLow 0x0159 0x00CC
        endif
      endif
    endif
    if
      cond ssVarIsEqual 0x0000 0x0005
    then
      if
        cond ssBoxIsInUse 0x0042
      then
        ssXAPlayGobjLow 0x00BC 0x00CC
      else
        ssXAPlayLow 0x00BC
      endif
    endif
    if
      cond ssVarIsEqual 0x0000 0x0006
    then
      if
        cond ssBoxIsInUse 0x0042
      then
        ssXAPlayGobjLow 0x015A 0x00CC
      else
        ssXAPlayLow 0x00D1
      endif
    endif
    end
  endevent
  leftover 0x0280FD03
endscript

script DENUMONT
  flags 0x060C1201
  data 0x006D 0x006F 0x0070 0x0071 0x00CC 0x0086 0x00F6 0x00F7 0x00F8 0x00F9 0x0178 0x0179 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start 0x2A0
  event 1 0x0000
    ssVarSet #13 0x0320
    ssGobjForceSorting 0x00CC #5
    ssGobjForceSorting 0x0086 #5
    end
  endevent
  event 16 0x0000
    ssGobjForceSorting 0x00CC #5
    ssGobjForceSorting 0x0086 #5
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0090 0x0032
      cond ssBoxIsInUse 0x0042 /not,and
      cond ssVarIsEqual 0x0010 0x0001 /and
      cond ssVarIsEqual 0x0010 0x0002 /or
    then
      ssGobjShow 0x0090
    else
      ssGobjHide 0x0090
    endif
    end
  endevent
  event 13 0x00D3
    ssVarInc #17
    end
  endevent
  event 10 0x0066
    ssGobjShow 0x01BC
    ssCmd4B #0
    ssBoxEnable #65
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssXARadio #125 0x0002
      ssVarSet #12 0x0001
      ssBoxDisable #26
    endif
    end
  endevent
  event 5 0x007D
    ssCmd08 #0 0x0003
    end
  endevent
  event 31 0x00CC
    ssNpcSetTarget 0x00CC 0x0086
    ssNpcSetFireMode 0x00CC #3
    ssVarSet #15 0x0001
    ssVarSet #14 0x0001
    end
  endevent
  event 40 0x00CC
    ssVarSet #15 0x0000
    ssCmd00 #0
    ssCmd00 #1
    ssCmd00 #2
    ssXAPlay 0x0233
    ssTimerSet #4 0x003C
    end
  endevent
  event 8 0x0004
    ssGobjEnable #101
    end
  endevent
  event 3 0x001A
    ssBoxDisable #26
    ssVarSet #12 0x0001
    ssXARadio #65 0x0002
    end
  endevent
  event 5 0x0041
    ssCmd08 #0 0x0003
    end
  endevent
  event 10 0x00D2
    ssGobjShow #3
    ssNpcInvulnerable #3
    ssTimerSet #0 0x0096
    end
  endevent
  event 8 0x0000
    ssOnScreenTimerStop #0
    ssBoxEnable #72
    ssBoxEnable #79
    ssNpcSetHitpoints #3 0x0001
    ssBoxDisable #64
    ssGobjDamage #3 0x03E9
    ssGobjDamage #104 0x03E9
    ssGobjDamage #105 0x03E9
    ssGobjDamage #106 0x03E9
    ssGobjDamage #107 0x03E9
    ssGobjDamage #108 0x03E9
    ssBoxEnable #28
    ssTimerSet #1 0x0002
    ssNpcEnable 0x8204
    ssGobjSetActivationDist 0x8204
    ssGobjSetDisableNever 0x8204 #1
    ssNpcSetTargetHitProbability 0x00CC #3
    ssNpcSetFireMode 0x00CC #1
    ssNpcSetTarget 0x00CC 0x0086
    ssVarSet #15 0x0000
    ssNpcWalk 0x00CC #1
    ssNpcStop 0x0086
    ssNpcSetHeadAimingTarget 0x0086 0x00CC
    ssNpcSetHeadAimingTarget 0x0086 0x00D3
    ssNpcSurrender 0x0086 #1
    ssVarSet #16 0x0001
    ssTimerSet #5 0x0050
    end
  endevent
  event 8 0x0005
    ssGobjHide 0x8606
    ssGobjHide #3
    ssBoxEnable #62
    end
  endevent
  event 3 0x003E
    ssBoxDisable #62
    ssXAPlayLow 0x010B
    end
  endevent
  event 5 0x010B
    ssScriptEnable #4
    end
  endevent
  event 3 0x001C
    ssNpcSetTarget 0x00CC 0x0086
    ssNpcSetFireMode 0x00CC #3
    ssVarSet #15 0x0001
    end
  endevent
  event 3 0x0042
    ssVarSet #16 0x0002
    ssNpcRun 0x00CC #1
    ssNpcDestinationPoint 0x00CC #2
    end
  endevent
  event 3 0x004F
    ssXAStop #0
    ssBoxDisable #79
    ssBoxEnable #80
    end
  endevent
  event 3 0x004F
    ssBoxEnable #79
    ssBoxDisable #80
    end
  endevent
  event 9 0x00CC
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcSetFireMode 0x00CC #1
      ssNpcCrouch 0x00CC #1
      ssNpcStop 0x00CC
      ssNpcSurrender 0x0086 #0
    endif
    end
  endevent
  event 4 0x0042
    ssNpcCrouch 0x00CC #0
    ssNpcSurrender 0x0086 #1
    ssNpcSetTarget 0x00CC 0x00D3
    ssVarSet #15 0x0000
    end
  endevent
  event 8 0x0001
    if
      cond ssBoxIsInUse 0x0048
    then
      ssCmd4C #36 0x00EC
    endif
    ssSectorOp #0 0x0003
    ssSectorOp #1 0x0002
    ssGobjShow 0x8400
    ssTimerSet #3 0x0028
    end
  endevent
  event 8 0x0003
    ssVarSet 0x8000 #1
    ssCmd08 #4 0x0003
    end
  endevent
  event 40 0x0086
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssXAStop #0
      ssXAPlayLow 0x00DD
    endif
    end
  endevent
  leftover 0x00000000
endscript

script MINIBOSS
  flags 0x06FF0201
  data 0x0008 0x0028
  timers 0 0 0 0 0 0
  start event 2 +6
  event 1 0x0000
    ssNpcEnable 0x00CA
    ssNpcRun 0x00CA #1
    ssTimerSet #5 0x0005
    ssNpcSetAwareness 0x00CA #2
    ssNpcSetTargetHitProbability 0x00CA #3
    ssNpcSetFireMode 0x00CA #1
    ssTimerSet #2 0x003C
    ssNpcForcePath 0x00CA #1
    end
  endevent
  event 8 0x0002
    ssNpcSetTarget 0x00CA #0
    end
  endevent
  event 9 0x00CA
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcForcePath 0x00CA #2
    endif
    if
      cond ssDATAIsEqual 0x0002
    then
      ssVarSet 0x8001 #0
      ssNpcSetFireMode 0x00CA #3
    endif
    end
  endevent
  event 8 0x0005
    ssGobjMessage #8 0x0012
    ssGobjMessage #40 0x0012
    ssTimerSet #4 0x000F
    ssCmd4B #37
    ssCmd4B #37
    ssVarSet 0x8001 #1
    end
  endevent
  event 8 0x0004
    ssGobjHide #8
    ssGobjHide #40
    end
  endevent
  event 13 0x0000
    ssNpcSetTarget 0x00CA 0x00D3
    ssTimerSet #0 0x0028
    end
  endevent
  event 8 0x0000
    ssNpcSetHeadShot 0x00CA #1
    ssNpcSetTargetHitProbability 0x00CA #0
    ssNpcSetTarget 0x00CA 0x00D3
    ssNpcSetFireMode 0x00CA #3
    ssNpcSetAggression 0x00CA #10
    end
  endevent
  event 24 0x00CA
    ssNpcSetHeadShot 0x00CA #1
    ssNpcSetTargetHitProbability 0x00CA #0
    ssNpcSetAggression 0x00CA #10
    ssNpcChangeWeapon 0x00CA #11
    end
  endevent
  event 13 0x0001
    ssVarSet 0x8001 #1
    end
  endevent
  event 40 0x00CA
    ssTimerSet #3 0x0014
    ssCmd08 #4 0x0002
    end
  endevent
  event 8 0x0003
    ssVarSet 0x8001 #0
    ssScriptEnable #5
    ssTimerSet #1 0x003C
    end
  endevent
  event 8 0x0001
    ssScriptDisable #6
    end
  endevent
  tail 0x0053
  leftover 0x00000000
endscript

script PUPPETEER02A
  flags 0x00000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x124
  event 0 0x0000
    if
      cond ssNpcIsDown 0x005B
      cond ssNpcIsInViewCone 0x005B /not,and
      cond ssNpcIsActive 0x005B /and
    then
      ssVarInc #0
      if
        cond ssVarIsEqual 0x0000 0x003C
      then
        ssNpcDisable #91
      endif
    endif
    if
      cond ssNpcIsDown 0x005C
      cond ssNpcIsInViewCone 0x005C /not,and
      cond ssNpcIsActive 0x005C /and
    then
      ssVarInc #1
      if
        cond ssVarIsEqual 0x0001 0x003C
      then
        ssNpcDisable #92
      endif
    endif
    if
      cond ssNpcIsDown 0x005D
      cond ssNpcIsInViewCone 0x005D /not,and
      cond ssNpcIsActive 0x005D /and
    then
      ssVarInc #2
      if
        cond ssVarIsEqual 0x0002 0x003C
      then
        ssNpcDisable #93
      endif
    endif
    if
      cond ssNpcIsDown 0x005E
      cond ssNpcIsInViewCone 0x005E /not,and
      cond ssNpcIsActive 0x005E /and
    then
      ssVarInc #3
      if
        cond ssVarIsEqual 0x0003 0x003C
      then
        ssNpcDisable #94
      endif
    endif
    if
      cond ssNpcIsDown 0x005F
      cond ssNpcIsInViewCone 0x005F /not,and
      cond ssNpcIsActive 0x005F /and
    then
      ssVarInc #4
      if
        cond ssVarIsEqual 0x0004 0x003C
      then
        ssNpcDisable #95
      endif
    endif
    if
      cond ssNpcIsDown 0x0060
      cond ssNpcIsInViewCone 0x0060 /not,and
      cond ssNpcIsActive 0x0060 /and
    then
      ssVarInc #5
      if
        cond ssVarIsEqual 0x0005 0x003C
      then
        ssNpcDisable #96
      endif
    endif
    if
      cond ssNpcIsDown 0x0061
      cond ssNpcIsInViewCone 0x0061 /not,and
      cond ssNpcIsActive 0x0061 /and
    then
      ssVarInc #6
      if
        cond ssVarIsEqual 0x0006 0x003C
      then
        ssNpcDisable #97
      endif
    endif
    end
  endevent
  leftover 0x00000000
endscript

script PUPPETEER02
  flags 0x0D121E01
  data 0x0056 0x0057 0x0084 0x0058 0x0059 0x005A 0x005B 0x005C 0x005D 0x005E 0x005F 0x0085 0x0060 0x0061 0x0062 0x0063 0x0072 0x006E 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0
  start event 35 +7
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0056
      cond ssNpcIsInViewCone 0x0056 /not,and
      cond ssNpcIsActive 0x0056 /and
    then
      ssVarInc #25
      if
        cond ssVarIsEqual 0x0019 0x003C
      then
        ssNpcDisable #86
      endif
    endif
    if
      cond ssNpcIsDown 0x0057
      cond ssNpcIsInViewCone 0x0057 /not,and
      cond ssNpcIsActive 0x0057 /and
    then
      ssVarInc #26
      if
        cond ssVarIsEqual 0x001A 0x003C
      then
        ssNpcDisable #87
      endif
    endif
    if
      cond ssNpcIsDown 0x0058
      cond ssNpcIsInViewCone 0x0058 /not,and
      cond ssNpcIsActive 0x0058 /and
    then
      ssVarInc #27
      if
        cond ssVarIsEqual 0x001B 0x003C
      then
        ssNpcDisable #88
      endif
    endif
    if
      cond ssNpcIsDown 0x0059
      cond ssNpcIsInViewCone 0x0059 /not,and
      cond ssNpcIsActive 0x0059 /and
    then
      ssVarInc #28
      if
        cond ssVarIsEqual 0x001C 0x003C
      then
        ssNpcDisable #89
      endif
    endif
    if
      cond ssNpcIsDown 0x005A
      cond ssNpcIsInViewCone 0x005A /not,and
      cond ssNpcIsActive 0x005A /and
    then
      ssVarInc #29
      if
        cond ssVarIsEqual 0x001D 0x003C
      then
        ssNpcDisable #90
      endif
    endif
    if
      cond ssNpcIsDown 0x0056
      cond ssNpcIsDown 0x0057 /and
      cond ssNpcIsDown 0x0084 /not,and
      cond ssVarIsEqual 0x0014 0x0000 /and
    then
      ssBoxEnable #60
      ssBoxEnable #1
      ssVarSet #20 0x0001
    endif
    if
      cond ssNpcIsDown 0x005E
      cond ssNpcIsDown 0x005F /and
      cond ssNpcIsDown 0x0085 /not,and
      cond ssVarIsEqual 0x0015 0x0000 /and
    then
      ssBoxEnable #61
      ssBoxEnable #2
      ssVarSet #21 0x0001
    endif
    end
  endevent
  event 3 0x000F
    ssBoxDisable #15
    ssNpcEnable 0x8300
    ssNpcStop 0x8300
    ssNpcSurrender 0x0084 #1
    ssTimerSet #11 0x0064
    ssNpcSetFireMode 0x8300 #1
    end
  endevent
  event 8 0x000B
    end
  endevent
  event 3 0x000D
    if
      cond ssVarIsEqual 0x0012 0x0000
    then
      ssXAPlayGobjLow 0x00B0 0x0057
      ssVarSet #18 0x0001
    endif
    end
  endevent
  event 3 0x000E
    ssTimerSet #0 0x0014
    end
  endevent
  event 4 0x000E
    ssTimerSet #0 0x0000
    end
  endevent
  event 8 0x0000
    ssNpcMoveNormal #87
    ssNpcForcePath #87 0x0004
    ssNpcSetFireMode #87 0x0000
    end
  endevent
  event 9 0x0057
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcSetTarget #86 0x0084
      ssNpcSetTargetHitProbability #86 0x0003
      ssNpcSetHeadShot #86 0x0001
      ssNpcSetFireMode #86 0x0003
    endif
    end
  endevent
  event 40 0x0057
    ssNpcSetTarget #86 0x0084
    ssNpcSetHeadShot #86 0x0001
    ssNpcSetTargetHitProbability #86 0x0003
    ssNpcSetFireMode #86 0x0003
    ssVarSet #18 0x0001
    end
  endevent
  event 40 0x0056
    ssNpcSetTarget #87 0x0084
    ssNpcSetHeadShot #87 0x0001
    ssNpcSetTargetHitProbability #87 0x0003
    ssNpcSetFireMode #87 0x0003
    ssVarSet #18 0x0001
    end
  endevent
  event 40 0x0084
    ssCmd08 #2 0x0001
    end
  endevent
  event 3 0x0001
    ssVarSet #22 0x0001
    ssBoxDisable #1
    ssBoxDisable #60
    ssGobjEnable 0x0088
    ssNpcSurrender 0x0084 #0
    ssNpcSetHeadAimingTarget 0x0084 0x00D3
    end
  endevent
  event 10 0x008B
    ssBoxDisable #1
    ssGobjEnable 0x0088
    ssNpcSurrender 0x0084 #0
    ssNpcSetHeadAimingTarget 0x0084 0x00D3
    end
  endevent
  event 33 0x0088
    if
      cond ssVarIsEqual 0x0016 0x0001
    then
      ssGabeTeleport 0x00D6 #18
    endif
    ssXAPlay 0x0156
    ssTimerSet #1 0x001E
    end
  endevent
  event 8 0x0001
    ssNpcSetTargetNormal 0x0084
    ssNpcMoveNormal 0x0084
    ssNpcForcePath 0x0084 #4
    end
  endevent
  event 34 0x0088
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0016 0x0001
    then
      ssGobjMessage 0x008B #18
    endif
    ssNpcDisable 0x0084
    ssGabeTeleport 0x00D7 #18
    ssBoxEnable #12
    ssCheckpoint #0
    end
  endevent
  event 3 0x000C
    ssBoxEnable #69
    ssBoxDisable #12
    ssGobjDamage 0x00DF 0x03E8
    ssTimerSet #2 0x0014
    end
  endevent
  event 13 0x00DF
    if
      cond ssBoxIsInUse 0x0045
    then
      ssCmd4C #36 0x00E9
    endif
    end
  endevent
  event 8 0x0002
    ssNpcEnable 0x8203
    ssNpcSetAwareness 0x8203 #2
    ssNpcSetTarget 0x8203 0x00D3
    ssNpcSetFireMode 0x8203 #3
    ssNpcForcePath #88 0x0008
    ssNpcForcePath #89 0x0003
    end
  endevent
  event 3 0x000B
    ssBoxDisable #11
    ssNpcEnable 0x8205
    ssGobjDamage 0x0148 0x03E8
    ssGobjDamage 0x0147 0x03E8
    ssNpcSetTarget 0x8205 0x00D3
    end
  endevent
  event 13 0x8205
    if
      cond ssNpcIsDown 0x005A
      cond ssNpcIsDown 0x005B /and
    then
      ssCheckpoint #0
    endif
    end
  endevent
  event 3 0x000A
    ssBoxEnable #70
    ssBoxDisable #10
    ssGobjDamage 0x00DE 0x03E8
    ssTimerSet #3 0x0014
    end
  endevent
  event 13 0x00DE
    if
      cond ssBoxIsInUse 0x0046
    then
      ssCmd4C #36 0x00EA
    endif
    end
  endevent
  event 8 0x0003
    ssNpcEnable 0x8207
    ssNpcSetAwareness 0x8207 #2
    ssNpcSetTarget 0x8203 0x00D3
    ssNpcSetFireMode 0x8207 #3
    ssNpcForcePath #92 0x0006
    ssNpcForcePath #93 0x0008
    end
  endevent
  event 3 0x0009
    ssBoxDisable #9
    ssNpcEnable 0x8309
    ssNpcStop 0x8309
    ssNpcSurrender 0x0085 #1
    ssTimerSet #12 0x0064
    ssNpcSetFireMode 0x8309 #1
    end
  endevent
  event 8 0x000C
    end
  endevent
  event 3 0x0007
    if
      cond ssVarIsEqual 0x0013 0x0000
    then
      ssNpcMoveNormal #94
      ssXAPlayGobjLow 0x00D0 0x005E
      ssVarSet #19 0x0001
    endif
    end
  endevent
  event 3 0x0008
    ssTimerSet #4 0x0014
    end
  endevent
  event 4 0x0008
    ssTimerSet #4 0x0000
    end
  endevent
  event 8 0x0004
    ssNpcMoveNormal #95
    ssNpcForcePath #95 0x0004
    ssNpcSetFireMode #95 0x0003
    end
  endevent
  event 9 0x005F
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcSetTarget #94 0x0085
      ssNpcSetHeadShot #94 0x0001
      ssNpcSetFireMode #94 0x0003
      ssNpcSetTargetHitProbability #94 0x0003
    endif
    end
  endevent
  event 40 0x005F
    ssNpcSetTarget #94 0x0085
    ssNpcSetHeadShot #94 0x0001
    ssNpcSetFireMode #94 0x0003
    ssNpcSetTargetHitProbability #94 0x0003
    ssVarSet #19 0x0001
    end
  endevent
  event 40 0x005E
    ssNpcSetTarget #95 0x0085
    ssNpcSetHeadShot #95 0x0001
    ssNpcSetFireMode #95 0x0003
    ssNpcSetTargetHitProbability #95 0x0003
    ssVarSet #19 0x0001
    end
  endevent
  event 40 0x0085
    ssCmd08 #2 0x0001
    end
  endevent
  event 3 0x0002
    ssVarSet #23 0x0001
    ssBoxDisable #2
    ssBoxDisable #61
    ssGobjEnable 0x0089
    ssNpcSurrender 0x0085 #0
    ssNpcSetHeadAimingTarget 0x0085 0x00D3
    end
  endevent
  event 10 0x008C
    ssBoxDisable #2
    ssGobjEnable 0x0089
    ssNpcSurrender 0x0085 #0
    ssNpcSetHeadAimingTarget 0x0085 0x00D3
    end
  endevent
  event 33 0x0089
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      ssGabeTeleport 0x00D8 #11
    endif
    ssXAPlay 0x00BB
    ssTimerSet #5 0x001E
    end
  endevent
  event 8 0x0005
    ssNpcSetTargetNormal 0x0085
    ssNpcMoveNormal 0x0085
    ssNpcForcePath 0x0085 #4
    end
  endevent
  event 34 0x0089
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0017 0x0001
    then
      ssGobjMessage 0x008C #18
    endif
    ssGobjMessage 0x008D #18
    ssNpcDisable 0x0085
    ssVarSet 0x8004 #1
    ssGabeTeleport 0x00D9 #11
    ssBoxEnable #5
    end
  endevent
  event 3 0x0005
    ssBoxDisable #5
    ssNpcEnable 0x820C
    ssNpcForcePath #96 0x0001
    ssGobjDamage 0x012E 0x03E8
    ssGobjDamage 0x012B 0x03E8
    ssNpcSetTarget 0x820C 0x00D3
    end
  endevent
  event 9 0x0060
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcMoveNormal #96
    endif
    end
  endevent
  event 3 0x0004
    ssBoxEnable #71
    ssBoxDisable #4
    ssGobjDamage 0x00DD 0x03E8
    ssGobjShow #115
    ssTimerSet #6 0x0014
    end
  endevent
  event 13 0x00DD
    if
      cond ssBoxIsInUse 0x0047
    then
      ssCmd4C #36 0x00EC
    endif
    end
  endevent
  event 8 0x0006
    ssNpcEnable 0x820E
    ssNpcSetMissFire 0x820E #1
    ssNpcSetHeadShot 0x820E #1
    ssNpcSetAwareness 0x820E #2
    ssNpcSetTarget 0x8203 0x00D3
    ssNpcSetFireMode 0x820E #3
    ssTimerSet #7 0x0050
    end
  endevent
  event 40 0x0062
    if
      cond ssVarIsEqual 0x0018 0x0000
    then
      ssTimerSet #7 0x0001
    endif
    end
  endevent
  event 40 0x0063
    if
      cond ssVarIsEqual 0x0018 0x0000
    then
      ssTimerSet #7 0x0001
    endif
    end
  endevent
  event 8 0x0007
    ssVarSet #24 0x0001
    ssGobjShow #103
    ssGobjDamage #103 0x03E9
    ssGobjShow #115
    ssTimerSet #9 0x003C
    ssTimerSet #8 0x0014
    end
  endevent
  event 8 0x0008
    ssGobjShow 0x8210
    end
  endevent
  event 8 0x0009
    ssXARadio #94 0x0000
    end
  endevent
  event 5 0x005E
    ssCmd08 #0 0x0002
    ssScriptEnable #6
    ssCheckpoint #0
    ssScriptDisable #8
    end
  endevent
  leftover 0x5F4A424F
endscript

script MARAMOVIE
  flags 0x01090E01
  data 0x00CB 0x0054 0x0055 0x0054 0x0055 0x0039 0x0038 0x0019 0x0018 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start events +224
  event 1 0x0000
    ssGobjEnable 0x00CD
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0054
      cond ssNpcIsInViewCone 0x0054 /not,and
      cond ssNpcIsActive 0x0054 /and
    then
      ssVarInc #11
      if
        cond ssVarIsEqual 0x000B 0x000A
      then
        ssNpcDisable #84
      endif
    endif
    if
      cond ssNpcIsDown 0x0055
      cond ssNpcIsInViewCone 0x0055 /not,and
      cond ssNpcIsActive 0x0055 /and
    then
      ssVarInc #12
      if
        cond ssVarIsEqual 0x000C 0x000A
      then
        ssNpcDisable #85
      endif
    endif
    if
      cond ssNpcIsDown 0x0054
      cond ssNpcIsDown 0x0055 /and
      cond ssVarIsEqual 0x0009 0x0002 /and
    then
      ssCheckpoint #0
      ssScriptEnable #8
      ssScriptEnable #7
      ssScriptDisable #9
    endif
    if
      cond ssVarIsEqual 0x0009 0x0002
      cond ssVarIsEqual 0x000D 0x0000 /and
    then
      ssBoxDisable #16
      ssVarSet #13 0x0001
    endif
    end
  endevent
  event 40 0x0054
    ssVarInc #9
    end
  endevent
  event 40 0x0055
    ssVarInc #9
    end
  endevent
  event 33 0x00CD
    ssLevelDisableNPCs #0
    ssNpcEnable 0x8300
    ssGobjSetDisableNever 0x8300 #1
    ssGobjSetDisableNever 0x8405 #1
    ssGobjSetActivationDist 0x8300
    ssGobjSetActivationDist 0x8405
    ssNpcSetAwareness 0x8300 #2
    ssNpcSetFireMode 0x00CB #3
    ssNpcSetFireMode 0x8203 #1
    ssNpcStop 0x8203
    ssNpcSetTarget 0x8203 0x00D3
    ssNpcSetTarget 0x00CB 0x0064
    ssNpcSetHeadAimingTarget 0x00CB 0x0064
    ssNpcForcePath 0x00CB #2
    end
  endevent
  event 9 0x00CB
    if
      cond ssDATAIsEqual 0x0002
    then
      ssGobjMessage #25 0x0012
      ssGobjMessage #57 0x0012
      ssCmd4B #37
      ssNpcForcePath 0x00CB #3
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcForcePath 0x00CB #5
      ssTimerSet #0 0x0014
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssGobjMessage #24 0x0012
      ssGobjMessage #56 0x0012
      ssCmd4B #37
      ssVarSet 0x8002 #1
      ssNpcForcePath 0x00CB #6
      ssNpcCrouch 0x8203 #0
      ssNpcSetFireMode 0x8203 #3
      ssNpcForcePath #84 0x0003
      ssNpcForcePath #85 0x0001
      ssVarSet #10 0x0001
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssVarSet 0x8002 #0
      ssNpcForcePath 0x00CB #7
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssGobjSetDisableNever 0x8405 #0
      ssGobjSetDisableNever 0x00CB #0
      ssGobjSetActivationDist 0x00CB
      ssGobjSetActivationDist 0x8405
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetFireMode 0x00CB #1
    ssNpcSetTargetNormal 0x00CB
    ssXAPlay 0x0184
    end
  endevent
  event 9 0x0054
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcCrouch #84 0x0001
    endif
    end
  endevent
  event 9 0x0055
    if
      cond ssDATAIsEqual 0x0001
    then
      ssNpcForcePath #85 0x0003
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcCrouch #85 0x0001
    endif
    end
  endevent
  event 34 0x00CD
    ssXAStop #0
    ssGobjSetDisableNever 0x8203 #0
    ssGobjSetActivationDist 0x8203
    ssGobjSetDisableNever 0x00CB #0
    ssNpcDisable 0x00CB
    ssGobjSetDisableNever 0x8405 #0
    ssGobjHide #24
    ssGobjHide #56
    ssGobjHide #25
    ssGobjHide #57
    ssGobjSetActivationDist 0x00CB
    ssGobjSetActivationDist 0x8405
    end
  endevent
  event 18 0x00CD
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssNpcSetFireMode 0x8203 #3
      ssNpcForcePath #84 0x0003
      ssNpcForcePath #85 0x0001
    endif
    end
  endevent
  event 3 0x0010
    ssNpcSetHeadShot 0x8203 #1
    ssNpcSetFireMode 0x8203 #3
    ssGobjDamage 0x00D3 0x03E8
    end
  endevent
  event 3 0x0006
    ssBoxDisable #6
    ssCheckpoint #0
    end
  endevent
  tail 0x9840
  leftover 0x0F8B0054
endscript

script PUPPETEER01
  flags 0x080D1E01
  data 0x0048 0x0049 0x004A 0x004B 0x004C 0x004D 0x004E 0x004F 0x0050 0x0051 0x0052 0x0053 0x0083 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0
  start event 28 +7
  event 1 0x0000
    ssNpcEnable 0x8200
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget 0x8200 0x00D3
    ssNpcForcePath #72 0x0002
    ssNpcForcePath #73 0x0002
    ssTimerSet #7 0x000F
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0048
      cond ssNpcIsInViewCone 0x0048 /not,and
      cond ssNpcIsActive 0x0048 /and
    then
      ssVarInc #17
      if
        cond ssVarIsEqual 0x0011 0x003C
      then
        ssNpcDisable #72
      endif
    endif
    if
      cond ssNpcIsDown 0x0049
      cond ssNpcIsInViewCone 0x0049 /not,and
      cond ssNpcIsActive 0x0049 /and
    then
      ssVarInc #18
      if
        cond ssVarIsEqual 0x0012 0x003C
      then
        ssNpcDisable #73
      endif
    endif
    if
      cond ssNpcIsDown 0x004A
      cond ssNpcIsInViewCone 0x004A /not,and
      cond ssNpcIsActive 0x004A /and
    then
      ssVarInc #19
      if
        cond ssVarIsEqual 0x0013 0x003C
      then
        ssNpcDisable #74
      endif
    endif
    if
      cond ssNpcIsDown 0x004B
      cond ssNpcIsInViewCone 0x004B /not,and
      cond ssNpcIsActive 0x004B /and
    then
      ssVarInc #20
      if
        cond ssVarIsEqual 0x0014 0x003C
      then
        ssNpcDisable #75
      endif
    endif
    if
      cond ssNpcIsDown 0x004C
      cond ssNpcIsInViewCone 0x004C /not,and
      cond ssNpcIsActive 0x004C /and
    then
      ssVarInc #21
      if
        cond ssVarIsEqual 0x0015 0x003C
      then
        ssNpcDisable #76
      endif
    endif
    if
      cond ssNpcIsDown 0x004D
      cond ssNpcIsInViewCone 0x004D /not,and
      cond ssNpcIsActive 0x004D /and
    then
      ssVarInc #22
      if
        cond ssVarIsEqual 0x0016 0x003C
      then
        ssNpcDisable #77
      endif
    endif
    if
      cond ssNpcIsDown 0x004E
      cond ssNpcIsInViewCone 0x004E /not,and
      cond ssNpcIsActive 0x004E /and
    then
      ssVarInc #23
      if
        cond ssVarIsEqual 0x0017 0x003C
      then
        ssNpcDisable #78
      endif
    endif
    if
      cond ssNpcIsDown 0x004F
      cond ssNpcIsInViewCone 0x004F /not,and
      cond ssNpcIsActive 0x004F /and
    then
      ssVarInc #24
      if
        cond ssVarIsEqual 0x0018 0x003C
      then
        ssNpcDisable #79
      endif
    endif
    if
      cond ssNpcIsDown 0x0050
      cond ssNpcIsInViewCone 0x0050 /not,and
      cond ssNpcIsActive 0x0050 /and
    then
      ssVarInc #25
      if
        cond ssVarIsEqual 0x0019 0x003C
      then
        ssNpcDisable #80
      endif
    endif
    if
      cond ssNpcIsDown 0x0051
      cond ssNpcIsInViewCone 0x0051 /not,and
      cond ssNpcIsActive 0x0051 /and
    then
      ssVarInc #26
      if
        cond ssVarIsEqual 0x001A 0x003C
      then
        ssNpcDisable #81
      endif
    endif
    if
      cond ssNpcIsDown 0x0052
      cond ssNpcIsInViewCone 0x0052 /not,and
      cond ssNpcIsActive 0x0052 /and
    then
      ssVarInc #27
      if
        cond ssVarIsEqual 0x001B 0x003C
      then
        ssNpcDisable #82
      endif
    endif
    if
      cond ssNpcIsDown 0x0053
      cond ssNpcIsInViewCone 0x0053 /not,and
      cond ssNpcIsActive 0x0053 /and
    then
      ssVarInc #28
      if
        cond ssVarIsEqual 0x001C 0x003C
      then
        ssNpcDisable #83
      endif
    endif
    if
      cond ssNpcIsDown 0x0052
      cond ssNpcIsDown 0x0053 /and
      cond ssNpcIsDown 0x0083 /not,and
      cond ssVarIsEqual 0x000E 0x0000 /and
    then
      ssBoxEnable #59
      ssBoxEnable #0
      ssVarSet #14 0x0001
    endif
    end
  endevent
  event 9 0x0048
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcForcePath #72 0x0004
    endif
    end
  endevent
  event 9 0x0049
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcForcePath #73 0x0004
    endif
    end
  endevent
  event 8 0x0007
    ssGobjMessage #38 0x0012
    ssGobjMessage #70 0x0012
    ssCmd4B #37
    ssTimerSet #4 0x000F
    end
  endevent
  event 8 0x0004
    ssGobjHide #38
    ssGobjHide #70
    ssTimerSet #5 0x0014
    end
  endevent
  event 40 0x0048
    end
  endevent
  event 8 0x0005
    end
  endevent
  event 3 0x0019
    ssBoxEnable #67
    ssBoxDisable #25
    ssGobjDamage 0x00E1 0x03E8
    ssTimerSet #0 0x0014
    end
  endevent
  event 13 0x00E1
    if
      cond ssBoxIsInUse 0x0043
    then
      ssCmd4C #36 0x00E7
    endif
    end
  endevent
  event 8 0x0000
    ssNpcEnable 0x8202
    ssNpcSetAwareness 0x8202 #2
    ssNpcMoveNormal 0x8202
    ssNpcSetTarget 0x8202 0x00D3
    ssNpcForcePath #74 0x0003
    ssNpcForcePath #75 0x0003
    end
  endevent
  event 3 0x0018
    ssBoxDisable #24
    ssNpcEnable 0x8204
    ssNpcForcePath #76 0x0005
    ssGobjDamage 0x010C 0x03E8
    ssGobjDamage 0x010B 0x03E8
    ssNpcSetTarget 0x8204 0x00D3
    end
  endevent
  event 3 0x0017
    ssBoxDisable #23
    ssNpcEnable 0x8206
    ssNpcSetTarget 0x8206 0x00D3
    ssNpcCrouch #78 0x0001
    end
  endevent
  event 3 0x0015
    ssBoxEnable #68
    ssBoxDisable #21
    ssGobjDamage 0x00E0 0x03E8
    ssTimerSet #1 0x0014
    end
  endevent
  event 13 0x00E0
    if
      cond ssBoxIsInUse 0x0044
    then
      ssCmd4C #36 0x00E8
    endif
    end
  endevent
  event 8 0x0001
    ssNpcEnable 0x8208
    ssNpcSetAwareness 0x8208 #2
    ssNpcMoveNormal 0x8208
    ssNpcSetTarget 0x8208 0x00D3
    ssNpcForcePath #80 0x0008
    ssNpcForcePath #81 0x0008
    end
  endevent
  event 3 0x0014
    ssBoxDisable #20
    ssNpcEnable 0x830A
    ssNpcStop 0x830A
    ssNpcSurrender 0x0083 #1
    ssTimerSet #6 0x0064
    ssNpcSetFireMode 0x830A #1
    end
  endevent
  event 8 0x0006
    ssXAPlayGobjLow 0x010E 0x0083
    end
  endevent
  event 3 0x0012
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #13 0x0001
      ssXAPlayGobjLow 0x0083 0x0053
    endif
    end
  endevent
  event 3 0x0013
    ssTimerSet #2 0x0014
    end
  endevent
  event 4 0x0013
    ssTimerSet #2 0x0000
    end
  endevent
  event 8 0x0002
    ssNpcMoveNormal #83
    ssNpcForcePath #83 0x0004
    ssNpcSetFireMode #83 0x0003
    ssNpcSetTargetHitProbability #83 0x0003
    end
  endevent
  event 9 0x0053
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcSetTarget #83 0x0083
      ssNpcSetHeadShot #83 0x0001
      ssNpcSetFireMode #83 0x0003
    endif
    end
  endevent
  event 40 0x0053
    ssNpcSetTarget #82 0x0083
    ssNpcSetTargetHitProbability #82 0x0003
    ssNpcSetFireMode #82 0x0003
    ssVarSet #13 0x0001
    end
  endevent
  event 40 0x0052
    ssNpcSetTarget #83 0x0083
    ssNpcSetTargetHitProbability #83 0x0003
    ssNpcSetFireMode #83 0x0003
    ssVarSet #13 0x0001
    end
  endevent
  event 40 0x0083
    ssCmd08 #2 0x0001
    end
  endevent
  event 3 0x0000
    ssGobjEnable 0x0087
    ssVarSet #15 0x0001
    ssNpcSurrender 0x0083 #0
    ssNpcSetHeadAimingTarget 0x0083 0x00D3
    ssBoxDisable #0
    ssBoxDisable #59
    end
  endevent
  event 10 0x008A
    ssGobjEnable 0x0087
    ssNpcSurrender 0x0083 #0
    ssNpcSetHeadAimingTarget 0x0083 0x00D3
    ssBoxDisable #0
    end
  endevent
  event 33 0x0087
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssGabeTeleport 0x00D4 #23
    endif
    ssXAPlay 0x0155
    ssTimerSet #3 0x001E
    end
  endevent
  event 8 0x0003
    ssNpcSetTargetNormal 0x0083
    ssNpcMoveNormal 0x0083
    ssNpcForcePath 0x0083 #4
    end
  endevent
  event 34 0x0087
    ssXAStop #0
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssGobjMessage 0x008A #18
    endif
    ssNpcDisable 0x0083
    ssVarSet 0x8004 #2
    ssGabeTeleport 0x00D5 #23
    ssCheckpoint #0
    ssNpcDisable #72
    ssNpcDisable #73
    ssNpcDisable #74
    ssNpcDisable #75
    ssNpcDisable #76
    ssNpcDisable #77
    ssNpcDisable #78
    ssNpcDisable #79
    ssNpcDisable #80
    ssNpcDisable #81
    ssNpcDisable #82
    ssNpcDisable #83
    ssScriptDisable #10
    end
  endevent
  leftover 0x00000000
endscript

script ACTIVATION
  flags 0x01000201
  data 0x0000 0x0000
  timers 0
  timerpad 0x5441
  start event 1 +27
  event 1 0x0000
    end
  endevent
  event 16 0x0000
    ssCmd4B #38
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssSectorOp #0 0x0002
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssSectorOp #0 0x0003
      ssSectorOp #1 0x0002
    endif
    if
      cond ssBoxIsInUse 0x0043
    then
      ssCmd4C #36 0x00E7
    endif
    if
      cond ssBoxIsInUse 0x0044
    then
      ssCmd4C #36 0x00E8
    endif
    if
      cond ssBoxIsInUse 0x0045
    then
      ssCmd4C #36 0x00E9
    endif
    if
      cond ssBoxIsInUse 0x0046
    then
      ssCmd4C #36 0x00EA
    endif
    if
      cond ssBoxIsInUse 0x0047
    then
      ssCmd4C #36 0x00EB
    endif
    if
      cond ssBoxIsInUse 0x0048
    then
      ssCmd4C #36 0x00EC
    endif
    if
      cond ssBoxIsInUse 0x0039
    then
      ssGobjDamage 0x00D3 #20
    endif
    if
      cond ssBoxIsInUse 0x003A
    then
      ssGobjDamage 0x00D3 #20
    endif
    end
  endevent
  event 3 0x0043
    ssCmd4C #36 0x00E7
    end
  endevent
  event 4 0x0043
    ssCmd4D #36
    end
  endevent
  event 3 0x0044
    ssCmd4C #36 0x00E8
    end
  endevent
  event 4 0x0044
    ssCmd4D #36
    end
  endevent
  event 3 0x0045
    ssCmd4C #36 0x00E9
    end
  endevent
  event 4 0x0045
    ssCmd4D #36
    end
  endevent
  event 3 0x0046
    ssCmd4C #36 0x00EA
    end
  endevent
  event 4 0x0046
    ssCmd4D #36
    end
  endevent
  event 3 0x0047
    ssCmd4C #36 0x00EB
    end
  endevent
  event 4 0x0047
    ssCmd4D #36
    end
  endevent
  event 3 0x0048
    ssCmd4C #36 0x00EC
    end
  endevent
  event 4 0x0048
    ssCmd4D #36
    end
  endevent
  event 3 0x0016
    ssBoxDisable #22
    ssXARadio #75 0x0000
    end
  endevent
  event 5 0x004B
    ssCheckpoint #0
    ssCmd08 #0 0x0001
    end
  endevent
  event 3 0x0011
    ssBoxDisable #17
    ssScriptEnable #9
    end
  endevent
  event 10 0x00F1
    ssVarSet 0x8003 #1
    ssTimerSet #0 0x0014
    end
  endevent
  event 8 0x0000
    ssNpcGetAmmoCountFcn 0x00D3 #12
    ssVarSetPoint@97 #1
    if
      cond ssVarIsEqual 0x0001 0x0000
      cond ssNpcIsDown 0x00CC /not,and
    then
      ssCmd08 #2 0x0000
      ssTimerSet #0 0x0000
    endif
    ssTimerSet #0 0x0014
    end
  endevent
  tail 0xC404
  leftover 0x4DA40048
endscript

script TRUELEVELSTART
  flags 0x020E1001
  data 0x006D 0x006F 0x0070 0x0071 0x0073 0x0027 0x0047 0x0072 0x006E 0x0091 0x00DC 0x008E 0x008F 0x0090 0x0000 0x0000
  timers 0 0
  start 0x258
  event 1 0x0000
    ssGobjEnable 0x00E2
    ssCmd4B #38
    ssSectorOp #0 0x0002
    ssGobjHide 0x8500
    ssGobjHide #103
    ssGobjHide 0x8205
    ssGobjHide 0x8207
    ssGobjHide 0x8209
    ssGobjHide 0x01BC
    ssGobjHide #3
    ssGobjHide 0x830B
    ssGobjForceSorting 0x00ED #5
    end
  endevent
  event 33 0x00E2
    ssTimerSet #0 0x0014
    ssXARadio #39 0x0001
    end
  endevent
  event 8 0x0000
    ssTimerSet #1 0x0014
    ssVarSet #14 0x0001
    ssGobjMessage #38 0x0012
    ssGobjMessage #70 0x0012
    ssCmd4B #37
    end
  endevent
  event 8 0x0001
    ssGobjMessage #38 0x0012
    ssGobjMessage #70 0x0012
    ssCmd4B #37
    end
  endevent
  event 34 0x00E2
    ssXAStop #0
    ssScriptEnable #10
    ssScriptEnable #1
    ssScriptEnable #11
    ssScriptEnable #2
    ssScriptDisable #12
    end
  endevent
  leftover 0x424F4726
endscript

script LEVEL
  flags 0x00000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0xF8
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #0
    ssScriptEnable #5
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssScriptEnable #12
      ssVarSet #5 0x0001
    endif
    end
  endevent
  tail 0x3230
  leftover 0x00000000
endscript
