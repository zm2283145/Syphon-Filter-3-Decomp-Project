; MCAVES.SS: 25 level scripts (format: docs/LEVEL_SCRIPTS.md)

script DISTANCECHECKER
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 0 0x0000
    if
      cond ssVarIsEqual 0x800C 0x0000
    then
      if
        cond ssNpcIsActive 0x0043
        cond ssGabeIsNear 0x0043 0x0064 /not,and
        cond ssVarIsEqual 0x0000 0x0000 /and
      then
        ssVarSet #0 0x0063
        ssCmd1E #2 0x0000
      endif
      if
        cond ssNpcIsActive 0x0044
        cond ssGabeIsNear 0x0044 0x0064 /not,and
        cond ssVarIsEqual 0x0000 0x0000 /and
      then
        ssVarSet #0 0x0063
        ssCmd1E #2 0x0000
      endif
      if
        cond ssNpcIsActive 0x0093
        cond ssGabeIsNear 0x0093 0x0050 /not,and
        cond ssVarIsEqual 0x0000 0x0000 /and
        cond ssVarIsEqual 0x800B 0x0000 /and
      then
        ssVarSet #0 0x0063
        ssCmd1E #2 0x0000
      endif
      if
        cond ssNpcIsActive 0x0093
        cond ssGabeIsNear 0x0093 0x0078 /not,and
        cond ssVarIsEqual 0x0000 0x0000 /and
        cond ssVarIsEqual 0x800B 0x0001 /and
      then
        ssVarSet #0 0x0063
        ssCmd1E #2 0x0000
      endif
      if
        cond ssNpcIsActive 0x0045
        cond ssGabeIsNear 0x0045 0x0064 /not,and
        cond ssVarIsEqual 0x0000 0x0000 /and
      then
        ssVarSet #0 0x0063
        ssCmd1E #2 0x0000
      endif
    endif
    end
  endevent
  tail 0xFE0E
  leftover 0x9800000A
endscript

script EOLCHECKER
  flags 0x00000101
  data 0x0000 0x0000
  start event 1
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x005E
      cond ssVarIsEqual 0x0000 0x0000 /and
    then
      ssVarSet #0 0x0063
      ssBoxDisable #94
      ssGobjEnable #30
    endif
    end
  endevent
  event 33 0x001E
    ssGabeTeleport #31 0x0021
    ssXARadio #102 0x0001
    end
  endevent
  event 34 0x001E
    ssXAStop #0
    if
      cond ssVarIsEqual 0x800A 0x0000
    then
      ssCmd00 #8
      ssXAPlay 0x0238
    endif
    if
      cond ssVarIsEqual 0x800A 0x0000 /not
    then
      ssCmd4D #39
      ssGobjEnable #27
      ssScriptDisable #1
    endif
    end
  endevent
  event 5 0x0238
    ssCmd4D #39
    ssGobjEnable #27
    ssScriptDisable #1
    end
  endevent
  leftover 0x0005FE08
endscript

script EVACUATEACTIVATION
  flags 0x00040501
  data 0x007C 0x007D 0x007F 0x0080 0x0000 0x0000
  start event 6 +4
  event 1 0x0000
    ssBoxDisable 0x0082
    end
  endevent
  event 3 0x007D
    if
      cond ssNpcIsAlive 0x007B
    then
      ssNpcEnable #123
    endif
    if
      cond ssNpcIsAlive 0x007B /not
    then
      ssBoxDisable #125
    endif
    end
  endevent
  event 3 0x007B
    if
      cond ssNpcIsAlive 0x007B
    then
      ssNpcDisable #123
    endif
    if
      cond ssNpcIsAlive 0x007B /not
    then
      ssNpcDisable #123
      ssBoxDisable #123
    endif
    end
  endevent
  event 3 0x007E
    if
      cond ssNpcIsAlive 0x007B
    then
      ssNpcEnable #123
    endif
    if
      cond ssNpcIsAlive 0x007B /not
    then
      ssBoxDisable #126
    endif
    end
  endevent
  event 3 0x007C
    if
      cond ssNpcIsAlive 0x007B
    then
      ssNpcDisable #123
    endif
    if
      cond ssNpcIsAlive 0x007B /not
    then
      ssNpcDisable #123
      ssBoxDisable #124
    endif
    end
  endevent
  event 3 0x0080
    if
      cond ssNpcIsAlive 0x8200 /any
    then
      ssNpcEnable 0x8200
    endif
    if
      cond ssNpcIsAlive 0x8200 /not,any
    then
      ssBoxDisable 0x0080
    endif
    end
  endevent
  event 3 0x007F
    if
      cond ssNpcIsAlive 0x8200 /any
    then
      ssNpcDisable 0x8200
    endif
    if
      cond ssNpcIsAlive 0x8200 /not,any
    then
      ssNpcDisable 0x8200
      ssBoxDisable #127
    endif
    end
  endevent
  event 3 0x0085
    if
      cond ssNpcIsAlive 0x8202 /any
    then
      ssNpcEnable 0x8202
    endif
    if
      cond ssNpcIsAlive 0x8202 /not,any
    then
      ssBoxDisable 0x0080
    endif
    end
  endevent
  event 3 0x0084
    if
      cond ssNpcIsAlive 0x8202 /any
    then
      ssNpcDisable 0x8202
    endif
    if
      cond ssNpcIsAlive 0x8202 /not,any
    then
      ssNpcDisable 0x8202
      ssBoxDisable 0x0084
    endif
    end
  endevent
  event 3 0x0083
    ssBoxDisable 0x0083
    ssBoxEnable 0x0082
    ssNpcEnable #126
    ssNpcForcePath #126 0x000D
    end
  endevent
  event 9 0x007E
    ssNpcMoveNormal #126
    end
  endevent
  event 3 0x0082
    if
      cond ssNpcIsAlive 0x007E
    then
      ssNpcEnable #126
    endif
    if
      cond ssNpcIsAlive 0x007E /not
    then
      ssBoxDisable 0x0082
    endif
    end
  endevent
  event 3 0x0081
    if
      cond ssNpcIsAlive 0x007E
    then
      ssNpcDisable #126
    endif
    if
      cond ssNpcIsAlive 0x007E /not
    then
      ssNpcDisable #126
      ssBoxDisable 0x0081
    endif
    end
  endevent
  leftover 0x82000700
endscript

script EVACUATE
  flags 0x06080D01
  data 0x00EB 0x00EC 0x00ED 0x00EE 0x00EF 0x00F0 0x00F1 0x00F2 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 11 +8
  event 1 0x0000
    ssCheckpoint #0
    ssScriptEnable #0
    ssSectorOp #0 0x0022
    ssGobjHide #33
    ssGobjHide #34
    ssGobjHide 0x8800
    ssNpcMoveNormal #69
    ssNpcForcePath #69 0x0022
    ssNpcRun #69 0x0001
    ssNpcForcePath 0x0093 #34
    ssNpcWalk 0x0093 #1
    ssGobjForceSorting #2 0x0001
    end
  endevent
  event 16 0x0000
    ssGobjForceSorting #2 0x0001
    if
      cond ssVarIsEqual 0x8009 0x0000
    then
      ssSectorOp #0 0x0022
    endif
    if
      cond ssVarIsEqual 0x8009 0x0001
    then
      ssSectorOp #1 0x0022
      ssSectorOp #0 0x001F
    endif
    end
  endevent
  event 3 0x0061
    ssGobjForceSorting #2 0x0005
    end
  endevent
  event 4 0x0061
    ssGobjForceSorting #2 0x0001
    end
  endevent
  event 9 0x0045
    if
      cond ssDATAIsEqual 0x0022
    then
      ssNpcStop #69
      ssXAPlayGobjLow 0x01FF 0x0045
    endif
    if
      cond ssDATAIsEqual 0x002B
    then
      ssNpcStop #69
    endif
    if
      cond ssDATAIsEqual 0x0037
    then
      ssNpcStop #69
    endif
    if
      cond ssDATAIsEqual 0x003D
    then
      ssNpcStop #69
    endif
    if
      cond ssDATAIsEqual 0x003E
    then
      ssNpcCrouch #69 0x0001
      ssNpcChangeWeapon #69 0x0000
      ssNpcCASAction #69 0x0054
      ssTimerSet #0 0x0096
    endif
    if
      cond ssDATAIsEqual 0x0044
    then
      ssNpcCrouch #69 0x0001
      ssNpcChangeWeapon #69 0x0000
      ssNpcCASAction #69 0x0054
      ssTimerSet #1 0x0096
    endif
    if
      cond ssDATAIsEqual 0x0048
    then
      ssNpcCrouch #69 0x0001
    endif
    if
      cond ssDATAIsEqual 0x004C
    then
      ssGobjMessage #2 0x0012
      ssNpcCrouch 0x0093 #0
      ssNpcForcePath 0x0093 0x004A
      ssNpcForcePath #69 0x0058
    endif
    if
      cond ssDATAIsEqual 0x0058
    then
      ssNpcStop #69
      ssGobjLookAt #69 0x0093
    endif
    end
  endevent
  event 8 0x0000
    ssNpcChangeWeapon #69 0x0009
    ssNpcCASAction #69 0x0094
    ssNpcCrouch #69 0x0000
    ssNpcForcePath #69 0x0044
    end
  endevent
  event 8 0x0001
    ssVarSet #12 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000C 0x0001
      cond ssBoxIsInUse 0x0073 /and
    then
      ssVarSet #12 0x0063
      ssGobjEnable #22
    endif
    end
  endevent
  event 33 0x0016
    ssNpcDisable #110
    ssNpcDisable #111
    ssScriptDisable #0
    ssVarSet 0x800B #1
    ssXAPlay 0x00F3
    ssGabeTeleport #21 0x0020
    ssNpcChangeWeapon #69 0x0009
    ssNpcCASAction #69 0x0094
    ssNpcCrouch #69 0x0000
    ssNpcForcePath #69 0x0048
    ssTimerSet #2 0x0061
    ssTimerSet #3 0x0064
    ssTimerSet #4 0x0082
    end
  endevent
  event 8 0x0004
    ssNpcCrouch #69 0x0000
    ssNpcForcePath #69 0x004C
    ssNpcRun #69 0x0001
    end
  endevent
  event 8 0x0002
    ssGobjShow 0x8800
    end
  endevent
  event 8 0x0003
    ssGobjDamage 0x8800 0x03E8
    ssGobjDamage 0x8800 0x03E8
    ssGobjShow #34
    ssVarSet 0x8009 #1
    end
  endevent
  event 34 0x0016
    ssXAStop #0
    ssVarSet #11 0x0001
    ssBoxEnable #95
    ssSectorOp #1 0x0022
    ssSectorOp #0 0x001F
    ssGobjHide #34
    ssGobjShow #33
    ssGobjSetDisableNever #33 0x0001
    ssTimerSet #5 0x003C
    ssCheckpoint #0
    end
  endevent
  event 8 0x0005
    ssDo #2
    end
  endevent
  event 11 0x0002
    ssNpcEnable #112
    ssNpcEnable #114
    ssNpcEnable #115
    ssNpcSetAwareness #112 0x0002
    ssNpcSetAwareness #114 0x0002
    ssNpcSetAwareness #115 0x0002
    ssNpcForcePath #112 0x0003
    ssNpcForcePath #114 0x0006
    ssNpcSetTarget #112 0x0098
    ssNpcSetTarget #114 0x0098
    ssNpcSetTarget #115 0x0098
    end
  endevent
  event 3 0x005F
    ssGobjDamage 0x0098 0x03E8
    ssGobjDamage 0x0098 0x03E8
    end
  endevent
  event 9 0x0093
    if
      cond ssDATAIsEqual 0x0022
    then
      ssNpcForcePath #69 0x002B
      ssNpcForcePath 0x0093 #43
    endif
    if
      cond ssDATAIsEqual 0x002B
    then
      ssNpcForcePath #69 0x0037
      ssNpcForcePath 0x0093 #55
    endif
    if
      cond ssDATAIsEqual 0x0037
    then
      ssNpcForcePath #69 0x003D
      ssNpcForcePath 0x0093 #59
    endif
    if
      cond ssDATAIsEqual 0x003B
    then
      ssNpcForcePath #69 0x003E
      ssNpcForcePath 0x0093 #60
    endif
    if
      cond ssDATAIsEqual 0x003C
    then
      ssNpcForcePath 0x0093 0x0042
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0042
    then
      ssNpcCrouch 0x0093 #1
    endif
    if
      cond ssDATAIsEqual 0x004A
    then
      ssBoxEnable #94
      ssScriptEnable #1
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssVarIsEqual 0x0008 0x0001 /and
    then
      ssVarSet #8 0x0063
      ssVarSet #9 0x0063
      ssDo #1
    endif
    end
  endevent
  event 3 0x0078
    ssVarSet #8 0x0001
    end
  endevent
  event 4 0x0078
    ssVarSet #8 0x0000
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #9 0x0001
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      ssDo #1
      ssVarSet #8 0x0063
    endif
    end
  endevent
  event 11 0x0001
    ssNpcEnable #110
    ssNpcEnable #111
    ssNpcSetAwareness #110 0x0002
    ssNpcSetAwareness #111 0x0002
    ssNpcForcePath #110 0x0007
    ssNpcForcePath #111 0x0006
    end
  endevent
  event 9 0x006E
    ssNpcCrouch #110 0x0001
    end
  endevent
  event 9 0x006F
    ssNpcMoveNormal #111
    end
  endevent
  event 3 0x0044
    ssVarSet #10 0x0000
    end
  endevent
  event 3 0x0043
    ssVarSet #10 0x0001
    end
  endevent
  tail 0x0004
  leftover 0x00449400
endscript

script DEBUGSCRIPT
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssGabeTeleport #21 0x0020
    ssGobjSetActivationDist 0x0093
    ssGobjSetActivationDist #69
    ssGobjSetDisableNever 0x0093 #1
    ssGobjSetDisableNever #69 0x0001
    ssNpcEnable 0x0093
    ssNpcEnable #69
    ssNpcTeleportToPoint 0x0093 #55
    ssNpcTeleportToPoint #69 0x0037
    ssNpcForcePath 0x0093 #59
    ssNpcForcePath #69 0x0037
    ssScriptEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script MOVEELEVATOR
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #24
    end
  endevent
  event 33 0x0018
    ssGabeTeleport #25 0x001D
    ssGobjMessage #72 0x0021
    end
  endevent
  event 18 0x0018
    ssGobjHide #72
    ssGobjShow #73
    ssGabeTeleport #4 0x001D
    ssVarSet 0x8007 0x0063
    end
  endevent
  event 34 0x0018
    ssXAStop #0
    ssVarSet 0x8007 0x0063
    ssNpcTeleportToPoint 0x0093 #26
    ssNpcTeleportToPoint #69 0x001A
    ssScriptEnable #3
    ssScriptDisable #5
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8007 0x0000
    then
      ssNpcTrackElevator #69 0x0048
      ssNpcTrackElevator 0x0093 0x0048
    endif
    end
  endevent
  leftover 0x00000000
endscript

script ABANDONUTOPIA
  flags 0x09000A01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 7 +30
  event 1 0x0000
    ssGobjSetDisableNever 0x0092 #0
    ssGobjSetDisableNever #69 0x0001
    ssGobjSetDisableNever 0x0093 #1
    ssNpcSetAwareness 0x0093 #0
    ssNpcWalk 0x0093 #1
    ssNpcDisable 0x0092
    ssNpcEnable 0x0093
    ssTimerSet #0 0x0050
    ssTimerSet #1 0x0050
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #69 0x000C
    ssNpcRun #69 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcWalk 0x0093 #1
    ssNpcForcePath 0x0093 #7
    end
  endevent
  event 3 0x005D
    ssVarSet #7 0x0001
    end
  endevent
  event 4 0x005D
    ssVarSet #7 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssGabeIsNear 0x0090 0x0018
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0063
      ssNpcFollowGabe 0x0090 #9
      ssNpcSetTarget 0x0090 0x0098
      ssNpcSetMissFire 0x0090 #0
      ssNpcCrouch 0x0090 #0
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #6 0x0063
      ssGobjMessage #72 0x0021
      ssScriptEnable #5
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssVarIsEqual 0x0001 0x0001 /and
    then
      ssVarSet #5 0x0063
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssNpcIsDead 0x0095 /and
      cond ssNpcIsDead 0x0096 /and
    then
      ssVarSet #9 0x0063
      ssNpcForcePath #69 0x0015
      ssNpcSetTargetNormal #69
      ssNpcSetFireMode #69 0x0000
    endif
    end
  endevent
  event 9 0x0045
    if
      cond ssDATAIsEqual 0x000C
    then
      ssGobjLookAt #69 0x0095
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0015
    then
      ssDo #1
    endif
    if
      cond ssDATAIsEqual 0x0018
    then
      ssNpcStop #69
      ssVarSet #6 0x0001
    endif
    end
  endevent
  event 9 0x0093
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcForcePath 0x0093 #8
      ssDo #4
    endif
    if
      cond ssDATAIsEqual 0x0008
    then
      ssDo #2
      ssDo #5
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssDo #3
      ssDo #6
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssNpcStop 0x0093
      ssGobjLookAt 0x0093 0x0098
      ssNpcForcePath #69 0x0018
      ssNpcForcePath 0x0093 #24
    endif
    if
      cond ssDATAIsEqual 0x0018
    then
    endif
    end
  endevent
  event 21 0x0048
    ssVarSet 0x8007 0x0063
    ssScriptDisable #6
    end
  endevent
  event 11 0x0000
    ssTimerSet #2 0x03E8
    ssCmd08 #0 0x0004
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssXAPlayLow #92
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
    endif
    end
  endevent
  event 8 0x0002
    ssXAPlayGobjLow 0x0235 0x0045
    ssCmd08 #4 0x0004
    ssDo #7
    end
  endevent
  event 11 0x0007
    ssVarSet #9 0x0001
    ssNpcSetTargetNormal #69
    ssNpcSetAwareness #69 0x0002
    ssNpcSetTarget #69 0x0095
    ssNpcSetFireMode #69 0x0003
    ssNpcSetTargetHitProbability #69 0x0003
    ssTimerSet #7 0x003C
    end
  endevent
  event 8 0x0007
    ssNpcSetTarget #69 0x0096
    ssTimerSet #8 0x003C
    end
  endevent
  event 8 0x0008
    ssNpcSetFireMode #69 0x0000
    ssNpcSetTargetHitProbability #69 0x0000
    ssNpcSetAwareness #69 0x0002
    end
  endevent
  event 13 0x0095
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssDo #7
    endif
    if
      cond ssObjectiveIsCompleted 0x0004 /not
    then
      ssCmd08 #2 0x0004
    endif
    end
  endevent
  event 13 0x0096
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      ssDo #7
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssXAPlayLow 0x0216
      ssVarSet #5 0x0001
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssXAPlayGobjLow 0x0216 0x0045
    endif
    if
      cond ssVarIsEqual 0x0001 0x0002
    then
      ssXAPlayLow 0x0216
    endif
    end
  endevent
  event 11 0x0004
    ssNpcEnable #107
    ssVarInc 0x8006
    ssNpcForcePath #107 0x0005
    ssTimerSet #3 0x0078
    end
  endevent
  event 9 0x006B
    ssNpcCrouch #107 0x0001
    ssNpcSetTarget #107 0x0093
    ssNpcSetMissFire #107 0x0001
    end
  endevent
  event 8 0x0003
    ssNpcSetMissFire #107 0x0000
    ssNpcEnable 0x0090
    ssVarInc 0x8006
    ssNpcForcePath 0x0090 #3
    end
  endevent
  event 9 0x0090
    if
      cond ssDATAIsEqual 0x0003
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssNpcCrouch 0x0090 #1
      ssNpcSetTarget 0x0090 0x0045
      ssNpcSetMissFire 0x0090 #1
      ssTimerSet #4 0x0042
    endif
    if
      cond ssDATAIsEqual 0x0003
      cond ssVarIsEqual 0x0008 0x0063 /and
    then
      ssNpcFollowGabe 0x0090 #9
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      ssNpcFollowGabe 0x0090 #3
    endif
    end
  endevent
  event 8 0x0004
    ssNpcSetMissFire 0x0090 #0
    end
  endevent
  event 11 0x0005
    ssNpcEnable 0x008C
    ssVarInc 0x8006
    ssNpcForcePath 0x008C #3
    ssNpcSetTarget 0x008C 0x0098
    ssTimerSet #5 0x0048
    end
  endevent
  event 9 0x008C
    ssNpcCrouch 0x008C #1
    end
  endevent
  event 8 0x0005
    ssNpcEnable 0x008B
    ssVarInc 0x8006
    ssNpcForcePath 0x008B #5
    end
  endevent
  event 9 0x008B
    ssNpcMoveNormal 0x008B
    ssNpcSetTarget 0x008B 0x0093
    end
  endevent
  event 11 0x0006
    ssNpcEnable 0x008D
    ssVarInc 0x8006
    ssNpcForcePath 0x008D #4
    ssTimerSet #6 0x0060
    end
  endevent
  event 8 0x0006
    ssNpcEnable 0x008F
    ssVarInc 0x8006
    ssNpcForcePath 0x008F #2
    end
  endevent
  event 9 0x008D
    ssNpcMoveNormal 0x008D
    end
  endevent
  event 9 0x008F
    ssNpcMoveNormal 0x008F
    end
  endevent
  event 11 0x0002
    ssNpcForcePath 0x0093 #13
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssXAPlayLow 0x0122
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssXAPlayGobjLow 0x0122 0x0093
    endif
    if
      cond ssVarIsEqual 0x0002 0x0002
    then
      ssXAPlayLow 0x0122
    endif
    end
  endevent
  event 11 0x0003
    ssNpcForcePath 0x0093 #22
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssXAPlayLow 0x0178
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssXAPlayGobjLow 0x0178 0x0093
    endif
    if
      cond ssVarIsEqual 0x0003 0x0002
    then
      ssXAPlayLow 0x0178
    endif
    end
  endevent
  event 3 0x0049
    ssVarSet #0 0x0000
    end
  endevent
  event 3 0x004A
    ssVarSet #0 0x0001
    end
  endevent
  event 3 0x004B
    ssVarSet #0 0x0002
    end
  endevent
  event 3 0x004C
    ssVarSet #1 0x0000
    end
  endevent
  event 3 0x004D
    ssVarSet #1 0x0001
    end
  endevent
  event 3 0x004E
    ssVarSet #1 0x0002
    end
  endevent
  event 3 0x0052
    ssVarSet #2 0x0000
    end
  endevent
  event 3 0x0053
    ssVarSet #2 0x0001
    end
  endevent
  event 3 0x0054
    ssVarSet #2 0x0002
    end
  endevent
  event 3 0x0055
    ssVarSet #2 0x0002
    end
  endevent
  event 3 0x0056
    ssVarSet #3 0x0000
    end
  endevent
  event 3 0x0057
    ssVarSet #3 0x0001
    end
  endevent
  event 3 0x0058
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x0059
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x005A
    ssVarSet #4 0x0000
    end
  endevent
  event 3 0x005B
    ssVarSet #4 0x0001
    end
  endevent
  event 3 0x005C
    ssVarSet #4 0x0002
    end
  endevent
  leftover 0xFF002887
endscript

script BUNKERBATTLE
  flags 0x09000D01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 19 +107
  event 1 0x0000
    ssVarSet 0x8006 #2
    ssBoxDisable 0x008E
    ssBoxDisable #118
    ssBoxDisable #119
    end
  endevent
  event 40 0x008B
    ssTimerSet #0 0x0028
    end
  endevent
  event 40 0x008C
    ssTimerSet #1 0x0028
    end
  endevent
  event 40 0x008D
    ssTimerSet #2 0x0028
    end
  endevent
  event 40 0x008E
    ssTimerSet #3 0x0028
    end
  endevent
  event 40 0x008F
    ssTimerSet #4 0x0028
    end
  endevent
  event 40 0x0090
    ssTimerSet #5 0x0028
    end
  endevent
  event 40 0x0069
    ssTimerSet #6 0x0028
    end
  endevent
  event 40 0x006A
    ssTimerSet #7 0x0028
    end
  endevent
  event 40 0x006B
    ssTimerSet #8 0x0028
    end
  endevent
  event 8 0x0000
    ssVarSet #0 0x0001
    end
  endevent
  event 8 0x0001
    ssVarSet #1 0x0001
    end
  endevent
  event 8 0x0002
    ssVarSet #2 0x0001
    end
  endevent
  event 8 0x0003
    ssVarSet #3 0x0001
    end
  endevent
  event 8 0x0004
    ssVarSet #4 0x0001
    end
  endevent
  event 8 0x0005
    ssVarSet #5 0x0001
    end
  endevent
  event 8 0x0006
    ssVarSet #6 0x0001
    end
  endevent
  event 8 0x0007
    ssVarSet #7 0x0001
    end
  endevent
  event 8 0x0008
    ssVarSet #8 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssNpcIsInViewCone 0x008B /not,and
    then
      ssNpcDisable 0x008B
      ssVarInc #12
      ssVarDec 0x8006
      ssVarSet #0 0x0063
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssNpcIsInViewCone 0x008C /not,and
    then
      ssNpcDisable 0x008C
      ssVarInc #12
      ssVarDec 0x8006
      ssVarSet #1 0x0063
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssNpcIsInViewCone 0x008D /not,and
    then
      ssNpcDisable 0x008D
      ssVarInc #12
      ssVarDec 0x8006
      ssVarSet #2 0x0063
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssNpcIsInViewCone 0x008F /not,and
    then
      ssNpcDisable 0x008E
      ssVarDec 0x8006
      ssVarSet #3 0x0063
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssNpcIsInViewCone 0x008F /not,and
    then
      ssNpcDisable 0x008F
      ssVarInc #12
      ssVarDec 0x8006
      ssVarSet #4 0x0063
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssNpcIsInViewCone 0x0090 /not,and
    then
      ssNpcDisable 0x0090
      ssVarInc #12
      ssVarDec 0x8006
      ssVarSet #5 0x0063
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssNpcIsInViewCone 0x0069 /not,and
    then
      ssNpcDisable #105
      ssVarDec 0x8006
      ssVarSet #6 0x0063
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssNpcIsInViewCone 0x006A /not,and
    then
      ssNpcDisable #106
      ssVarDec 0x8006
      ssVarSet #7 0x0063
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
      cond ssNpcIsInViewCone 0x006B /not,and
    then
      ssNpcDisable #107
      ssVarInc #12
      ssVarDec 0x8006
      ssVarSet #8 0x0063
    endif
    if
      cond ssNpcIsActive 0x008E
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssBoxDisable 0x008E
      ssVarSet #9 0x0063
    endif
    if
      cond ssNpcIsActive 0x0069
      cond ssVarIsEqual 0x000A 0x0000 /and
    then
      ssBoxDisable #118
      ssVarSet #10 0x0063
    endif
    if
      cond ssNpcIsActive 0x006A
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      ssBoxDisable #119
      ssVarSet #11 0x0063
    endif
    if
      cond ssVarIsEqual 0x000C 0x0004
    then
      ssBoxEnable 0x008E
      ssBoxEnable #118
      ssBoxEnable #119
      ssVarSet #12 0x0063
    endif
    end
  endevent
  event 3 0x008E
    if
      cond ssVarIsLessThan 0x8006 0x0005
    then
      ssNpcEnable 0x008E
      ssVarInc 0x8006
      ssNpcForcePath 0x008E #5
    endif
    end
  endevent
  event 9 0x008E
    ssNpcMoveNormal 0x008E
    end
  endevent
  event 3 0x0076
    if
      cond ssVarIsLessThan 0x8006 0x0005
    then
      ssNpcEnable #105
      ssVarInc 0x8006
      ssNpcForcePath #105 0x0009
      ssBoxDisable #118
    endif
    end
  endevent
  event 9 0x0069
    ssNpcMoveNormal #105
    end
  endevent
  event 3 0x0077
    if
      cond ssVarIsLessThan 0x8006 0x0005
    then
      ssNpcEnable #106
      ssVarInc 0x8006
      ssNpcForcePath #106 0x000F
      ssBoxDisable #119
    endif
    end
  endevent
  event 9 0x006A
    ssNpcMoveNormal #106
    end
  endevent
  leftover 0x31303154
endscript

script LEAVEUTOPIAMOVIE
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssNpcSetFireMode #69 0x0000
    ssGobjEnable 0x00D7
    end
  endevent
  event 33 0x00D7
    ssGabeTeleport 0x00E1 #20
    ssGobjSetDisableNever #69 0x0000
    ssGobjSetDisableNever #68 0x0000
    ssGobjSetDisableNever #67 0x0000
    ssGobjSetDisableNever #66 0x0000
    ssGobjSetDisableNever 0x0092 #0
    ssGobjSetDisableNever 0x0093 #0
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    ssNpcActivateImmediate #28
    ssModelOp #4 0x001C
    ssNpcForcePath #28 0x0001
    ssGobjSetDisableNever #69 0x0001
    ssGobjSetDisableNever 0x0092 #1
    ssNpcEnable #69
    ssNpcEnable 0x0092
    ssNpcStop 0x0092
    ssNpcCrouch 0x0092 #1
    ssNpcCASAction 0x0092 0x0058
    ssNpcStop #69
    ssNpcStop 0x0092
    ssNpcTeleportToPoint #69 0x0000
    ssGobjLookAt #69 0x001C
    end
  endevent
  event 9 0x001C
    if
      cond ssDATAIsEqual 0x0001
    then
      ssGobjLookAt #28 0x0045
      ssXAPlay #84
    endif
    if
      cond ssDATAIsEqual 0x0005
    then
      ssNpcCrouch #28 0x0001
      ssGobjLookAt 0x0092 #28
      ssGobjLookAt #28 0x0092
      ssXAPlay 0x0121
      ssNpcCASAction #28 0x0054
    endif
    end
  endevent
  event 5 0x0054
    ssNpcSetTargetNormal #28
    ssNpcSetTargetNormal #69
    ssNpcForcePath #28 0x0005
    end
  endevent
  event 5 0x0121
    ssNpcCASAction #28 0x0094
    ssXAPlay 0x008D
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0000
    ssNpcCrouch #28 0x0000
    end
  endevent
  event 34 0x00D7
    if
      cond ssVarIsEqual 0x8004 0x0000
    then
      ssCmd08 #1 0x0000
      ssVarSet 0x8004 0x0063
    endif
    ssXAStop #0
    ssBoxEnable #81
    ssModelOp #5 0x001C
    ssCmd08 #4 0x0003
    ssScriptEnable #6
    ssScriptDisable #8
    end
  endevent
  leftover 0x00000881
endscript

script UTOPIASTORMERS
  flags 0x02010201
  data 0x0084 0x0000
  timers 0 0
  start event 1 +14
  event 1 0x0000
    ssNpcEnable 0x0081
    ssNpcForcePath 0x0081 #2
    ssBoxDisable 0x008A
    ssGobjSetDisableNever #68 0x0000
    ssNpcDisable #68
    ssGobjSetDisableNever #69 0x0001
    ssNpcEnable #69
    ssNpcStop #69
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8100 /all
      cond ssBoxIsInUse 0x003D /and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssVarSet #1 0x0063
      ssGobjSetDisableNever #69 0x0000
      ssGobjSetDisableNever 0x0084 #0
      ssGobjSetActivationDist #69
      ssGobjSetActivationDist 0x0084
      ssTimerSet #1 0x0000
      ssScriptEnable #8
      ssScriptEnable #7
      ssNpcSetTargetNormal #69
      ssScriptDisable #9
    endif
    end
  endevent
  event 3 0x0070
    if
      cond ssNpcIsActive 0x0092 /not
    then
      ssTimerSet #1 0x0000
      ssNpcEnable 0x0092
      ssNpcStop 0x0092
      ssNpcCrouch 0x0092 #1
      ssNpcCASAction 0x0092 0x0058
    endif
    end
  endevent
  event 4 0x0070
    ssNpcDisable 0x0092
    end
  endevent
  event 3 0x0086
    if
      cond ssNpcIsDown 0x0081 /not
    then
      ssNpcEnable 0x0081
    endif
    end
  endevent
  event 4 0x0086
    if
      cond ssNpcIsDown 0x0081 /not
    then
      ssNpcDisable 0x0081
    endif
    if
      cond ssNpcIsDown 0x0081
    then
      ssBoxDisable 0x0086
      ssNpcDisable 0x0081
    endif
    end
  endevent
  event 9 0x0081
    ssNpcMoveNormal 0x0081
    end
  endevent
  event 3 0x003E
    ssNpcEnable 0x8100
    ssBoxDisable #62
    ssNpcSetAwareness 0x8100 #2
    ssGobjSetDisableNever #69 0x0001
    ssGobjSetDisableNever 0x0084 #1
    ssGobjSetActivationDist #69
    ssGobjSetActivationDist 0x0084
    ssNpcForcePath 0x0084 #7
    ssNpcSetTarget #69 0x0084
    ssNpcSetFireMode #69 0x0003
    ssTimerSet #1 0x01F4
    end
  endevent
  event 8 0x0001
    ssNpcEnable #69
    ssNpcSetTarget 0x8100 0x0045
    ssNpcSetHeadShot 0x8100 #1
    ssNpcSetTargetHitProbability 0x8100 #3
    ssNpcSetFireMode 0x8100 #3
    end
  endevent
  event 9 0x0084
    ssNpcCrouch 0x0084 #1
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0000
    ssNpcSetTarget 0x0084 0x0045
    end
  endevent
  tail 0xFE08
  leftover 0x9F000004
endscript

script LABOR
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssScriptDisable #0
    end
  endevent
  event 3 0x0091
    if
      cond ssNpcIsActive 0x0092 /not
    then
      ssNpcEnable 0x0092
      ssNpcStop 0x0092
      ssNpcCrouch 0x0092 #1
      ssNpcCASAction 0x0092 0x0058
    endif
    end
  endevent
  event 3 0x0090
    if
      cond ssNpcIsActive 0x0092
    then
      ssNpcDisable 0x0092
    endif
    end
  endevent
  event 10 0x0065
    ssCmd4B #0
    ssGobjHide 0x00F3
    ssGobjShow 0x00F4
    ssVarSet 0x8005 #1
    ssCmd08 #4 0x0002
    ssScriptEnable #9
    ssScriptDisable #10
    end
  endevent
  event 10 0x003A
    ssCmd4C #4 0x003A
    end
  endevent
  leftover 0x00000000
endscript

script UTOPIA
  flags 0x02001301
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start event 10 +17
  event 1 0x0000
    ssBoxDisable #109
    ssBoxDisable #110
    ssTimerSet #0 0x0014
    end
  endevent
  event 8 0x0000
    ssNpcCrouch #68 0x0000
    ssNpcRun #68 0x0001
    ssNpcForcePath #68 0x0007
    end
  endevent
  event 9 0x0044
    if
      cond ssDATAIsEqual 0x0007
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssDo #1
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssDo #2
    endif
    if
      cond ssDATAIsEqual 0x0011
    then
      ssDo #3
    endif
    if
      cond ssDATAIsEqual 0x0016
    then
      ssDo #4
    endif
    if
      cond ssDATAIsEqual 0x001D
    then
      ssDo #5
    endif
    if
      cond ssDATAIsEqual 0x0021
    then
      ssDo #6
    endif
    if
      cond ssDATAIsEqual 0x0022
    then
      ssDo #7
    endif
    if
      cond ssDATAIsEqual 0x0024
    then
      ssDo #8
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8005 0x0001
    then
      ssVarSet 0x8005 0x0063
      ssScriptDisable #11
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0009 0x0001 /and
    then
      ssDo #10
      ssNpcForcePath #68 0x000B
      ssVarSet #9 0x0063
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
      cond ssVarIsEqual 0x000A 0x0001 /and
    then
      ssDo #11
      ssNpcForcePath #68 0x000D
      ssVarSet #10 0x0063
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssVarIsEqual 0x000B 0x0001 /and
    then
      ssDo #12
      ssNpcForcePath #68 0x0011
      ssVarSet #11 0x0063
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x000C 0x0001 /and
    then
      ssDo #13
      ssNpcForcePath #68 0x0016
      ssVarSet #12 0x0063
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssVarIsEqual 0x000D 0x0001 /and
    then
      ssNpcForcePath #68 0x001D
      ssVarSet #13 0x0063
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssVarIsEqual 0x000E 0x0001 /and
    then
      ssNpcForcePath #68 0x0021
      ssVarSet #14 0x0063
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x000F 0x0001 /and
    then
      ssDo #14
      ssVarSet #15 0x0063
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssVarIsEqual 0x0010 0x0001 /and
    then
      ssNpcForcePath #68 0x0024
      ssVarSet #16 0x0063
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
      cond ssVarIsEqual 0x0011 0x0001 /and
    then
      ssDo #9
      ssVarSet #17 0x0063
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #9 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssDo #10
      ssNpcForcePath #68 0x000B
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssDo #10
      ssNpcForcePath #68 0x000B
    endif
    end
  endevent
  event 11 0x000A
    ssGobjMessage #0 0x0012
    ssCmd4C #45 0x0000
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #10 0x0001
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssDo #11
      ssNpcForcePath #68 0x000D
    endif
    if
      cond ssVarIsEqual 0x0001 0x0002
    then
      ssDo #11
      ssNpcForcePath #68 0x000D
    endif
    end
  endevent
  event 11 0x000B
    ssGobjMessage #0 0x0012
    ssCmd4C #45 0x0000
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssVarSet #11 0x0001
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssDo #12
      ssNpcForcePath #68 0x0011
    endif
    if
      cond ssVarIsEqual 0x0002 0x0002
    then
      ssDo #12
      ssNpcForcePath #68 0x0011
    endif
    end
  endevent
  event 11 0x000C
    ssGobjMessage #1 0x0012
    ssCmd4C #45 0x0001
    end
  endevent
  event 11 0x0003
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #12 0x0001
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssDo #13
      ssNpcForcePath #68 0x0016
    endif
    if
      cond ssVarIsEqual 0x0003 0x0002
    then
      ssDo #13
      ssNpcForcePath #68 0x0016
    endif
    end
  endevent
  event 11 0x000D
    ssGobjMessage #1 0x0012
    ssCmd4C #45 0x0001
    end
  endevent
  event 11 0x0004
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #13 0x0001
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssNpcForcePath #68 0x001D
    endif
    if
      cond ssVarIsEqual 0x0004 0x0002
    then
      ssNpcForcePath #68 0x001D
    endif
    end
  endevent
  event 11 0x0005
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssVarSet #14 0x0001
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssNpcForcePath #68 0x0021
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
    then
      ssNpcForcePath #68 0x0021
    endif
    end
  endevent
  event 11 0x0006
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
      ssVarSet #15 0x0001
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
      ssDo #14
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
      ssDo #14
    endif
    end
  endevent
  event 11 0x000E
    ssNpcForcePath #68 0x0022
    end
  endevent
  event 11 0x0007
    ssGobjEnable #46
    end
  endevent
  event 33 0x002E
    ssTimerSet #1 0x07D0
    ssGabeTeleport #56 0x0014
    ssGobjLookAt #68 0x0098
    ssGobjLookAt 0x0098 0x0092
    ssXAPlay #7
    ssVarSet #18 0x0001
    end
  endevent
  event 34 0x002E
    ssXAStop #0
    ssCmd08 #4 0x0000
    ssCmd08 #0 0x0003
    ssCmd08 #0 0x0002
    ssVarSet 0x8004 #1
    ssNpcForcePath #68 0x0024
    ssGobjSetDisableNever #68 0x0000
    ssBoxEnable #109
    ssBoxEnable #110
    ssScriptDisable #0
    end
  endevent
  event 11 0x0008
    ssNpcStop #68
    ssGobjLookAt #68 0x0092
    end
  endevent
  event 3 0x006D
    ssNpcDisable #68
    end
  endevent
  event 3 0x006E
    ssNpcEnable #68
    end
  endevent
  event 3 0x0026
    ssVarSet #0 0x0000
    end
  endevent
  event 3 0x0027
    ssVarSet #0 0x0001
    end
  endevent
  event 3 0x0028
    ssVarSet #0 0x0002
    end
  endevent
  event 3 0x0029
    ssVarSet #1 0x0000
    end
  endevent
  event 3 0x002A
    ssVarSet #1 0x0001
    end
  endevent
  event 3 0x002B
    ssVarSet #1 0x0002
    end
  endevent
  event 3 0x002C
    ssVarSet #3 0x0000
    end
  endevent
  event 3 0x002D
    ssVarSet #2 0x0001
    end
  endevent
  event 3 0x002E
    ssVarSet #2 0x0002
    end
  endevent
  event 3 0x002F
    ssVarSet #3 0x0000
    end
  endevent
  event 3 0x0030
    ssVarSet #3 0x0001
    end
  endevent
  event 3 0x0031
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x0032
    ssVarSet #4 0x0000
    end
  endevent
  event 3 0x0033
    ssVarSet #4 0x0001
    end
  endevent
  event 3 0x0034
    ssVarSet #4 0x0002
    end
  endevent
  event 3 0x0035
    ssVarSet #4 0x0002
    end
  endevent
  event 3 0x0036
    ssVarSet #5 0x0000
    end
  endevent
  event 3 0x0037
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x0038
    ssVarSet #5 0x0002
    end
  endevent
  event 3 0x0039
    ssVarSet #6 0x0000
    end
  endevent
  event 3 0x003A
    ssVarSet #6 0x0001
    end
  endevent
  event 3 0x003B
    ssVarSet #6 0x0002
    end
  endevent
  leftover 0xFE070001
endscript

script LOBBYWAR
  flags 0x02020401
  data 0x0075 0x0076 0x0000 0x0000
  timers 0 0
  start event 4
  event 1 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
      ssVarSet #3 0x0001
      ssGobjEnable #96
      ssNpcSetVisibilityDistances #1 0x0001
      ssNpcEnable 0x8200
      ssNpcStop #117
      ssNpcCrouch #117 0x0001
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssNpcEnable 0x8200
      ssTimerSet #1 0x000A
      ssNpcSetVisibilityDistances #0 0x0000
      ssGobjEnable #97
    endif
    end
  endevent
  event 8 0x0001
    ssGobjDamage 0x8200 0x03E8
    ssGobjDamage 0x8200 0x03E8
    end
  endevent
  event 33 0x0061
    ssGabeTeleport #100 0x000B
    ssGobjSetDisableNever #67 0x0000
    ssNpcDisable #67
    ssGobjSetDisableNever #68 0x0001
    ssNpcEnable #68
    ssNpcStop #68
    ssNpcCrouch #68 0x0001
    end
  endevent
  event 34 0x0061
    ssXAStop #0
    ssVarSet #2 0x0063
    ssCheckpoint #0
    ssScriptEnable #11
    ssScriptDisable #12
    end
  endevent
  event 33 0x0060
    ssXAPlay 0x00BC
    ssNpcMoveNormal #118
    ssGabeTeleport #100 0x000B
    ssGobjSetDisableNever #67 0x0000
    ssNpcDisable #67
    ssGobjSetDisableNever #68 0x0001
    ssNpcEnable #68
    ssNpcStop #68
    ssNpcCrouch #68 0x0001
    end
  endevent
  event 34 0x0060
    ssXAStop #0
    ssNpcSetVisibilityDistances #0 0x0000
    ssNpcTeleportToPoint #118 0x0006
    ssGobjLookAt #118 0x0044
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssXAPlay 0x0140
    ssNpcCrouch #117 0x0000
    ssNpcSetAwareness 0x8200 #2
    ssNpcForcePath #117 0x0005
    ssNpcForcePath #118 0x000B
    ssNpcSetTarget 0x8200 0x0098
    end
  endevent
  event 9 0x0075
    ssNpcCrouch #117 0x0001
    end
  endevent
  event 9 0x0076
    ssNpcCrouch #118 0x0001
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssVarIsEqual 0x0002 0x0000 /and
      cond ssVarIsEqual 0x0003 0x0001 /and
    then
      ssVarSet #3 0x0063
      ssVarSet #2 0x0063
      ssCheckpoint #0
      ssScriptEnable #11
      ssScriptDisable #12
    endif
    end
  endevent
  tail 0x60E4
  leftover 0x2DC3000B
endscript

script FALLINGMIBS
  flags 0x04FF0401
  data 0x0087 0x0088 0x0089 0x008A
  timers 0 0 0 0
  start events +64
  event 1 0x0000
    ssNpcEnable 0x8200
    ssNpcSetAwareness 0x8200 #2
    ssNpcForcePath 0x0087 #7
    ssNpcForcePath 0x0088 #6
    ssTimerSet #3 0x0064
    end
  endevent
  event 8 0x0003
    ssNpcEnable 0x8202
    ssNpcSetAwareness 0x8202 #2
    ssNpcForcePath 0x0089 #9
    ssNpcForcePath 0x008A #10
    end
  endevent
  event 9 0x0087
    ssNpcMoveNormal 0x0087
    ssGobjDamage 0x0087 0x03E8
    ssGobjDamage 0x0087 0x03E8
    end
  endevent
  event 9 0x0088
    ssNpcMoveNormal 0x0088
    ssNpcCrouch 0x0088 #1
    end
  endevent
  event 9 0x0089
    ssNpcMoveNormal 0x0089
    ssGobjDamage 0x0089 0x03E8
    ssGobjDamage 0x0089 0x03E8
    end
  endevent
  event 9 0x008A
    ssNpcMoveNormal 0x008A
    ssGobjDamage 0x008A 0x03E8
    ssGobjDamage 0x008A 0x03E8
    end
  endevent
  event 13 0x0087
    ssTimerSet #0 0x0001
    end
  endevent
  event 13 0x0089
    ssTimerSet #1 0x0028
    end
  endevent
  event 13 0x008A
    ssTimerSet #2 0x0001
    end
  endevent
  event 8 0x0000
    ssNpcDisable 0x0087
    end
  endevent
  event 8 0x0001
    ssNpcDisable 0x0089
    end
  endevent
  event 8 0x0002
    ssNpcDisable 0x008A
    end
  endevent
  event 3 0x0050
    ssNpcEnable 0x8200
    ssNpcEnable 0x8202
    end
  endevent
  event 4 0x0050
    ssNpcDisable 0x8200
    ssNpcDisable 0x8202
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssNpcIsDead 0x8202 /and,all
    then
      ssScriptDisable #13
    endif
    end
  endevent
  event 3 0x004F
    ssBoxDisable #79
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTarget 0x8200 0x0098
    ssNpcSetTargetHitProbability 0x8200 #3
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetHeadShot 0x8202 #1
    ssNpcSetTarget 0x8202 0x0098
    ssNpcSetTargetHitProbability 0x8202 #3
    ssNpcSetFireMode 0x8202 #3
    end
  endevent
  leftover 0x00640283
endscript

script KIDSECONDLEG
  flags 0x07022A01
  data 0x0085 0x0086 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0
  start event 22 +35
  event 1 0x0000
    ssNpcSetTarget 0x0091 0x0043
    ssGobjSetDisableNever #66 0x0000
    ssNpcDisable #66
    ssGobjSetDisableNever #67 0x0001
    if
      cond ssNpcIsActive 0x0043 /not
    then
      ssNpcEnable #67
      ssNpcStop #67
    endif
    ssTimerSet #0 0x0014
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x001C 0x0001
    then
      ssNpcCrouch #67 0x0001
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0021 0x0000
    then
      ssVarSet #33 0x0001
      ssNpcForcePath #67 0x0005
    endif
    end
  endevent
  event 9 0x0043
    if
      cond ssDATAIsEqual 0x0005
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssDo #1
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssDo #2
    endif
    if
      cond ssDATAIsEqual 0x0009
    then
      if
        cond ssVarIsEqual 0x0026 0x0000
      then
        ssVarSet #38 0x0001
        ssNpcForcePath #67 0x000A
      endif
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssDo #3
    endif
    if
      cond ssDATAIsEqual 0x000B
    then
      ssDo #12
    endif
    if
      cond ssDATAIsEqual 0x000D
    then
      ssDo #4
    endif
    if
      cond ssDATAIsEqual 0x001D
    then
      ssDo #5
    endif
    if
      cond ssDATAIsEqual 0x0029
    then
      ssDo #6
    endif
    if
      cond ssDATAIsEqual 0x002B
    then
      ssDo #7
    endif
    if
      cond ssDATAIsEqual 0x0033
    then
      ssDo #8
    endif
    if
      cond ssDATAIsEqual 0x004E
    then
      ssDo #9
    endif
    if
      cond ssDATAIsEqual 0x0054
    then
      ssDo #10
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x001D 0x0001
      cond ssBoxIsInUse 0x003C /and
      cond ssGabeIsClimbing 0x0000 /not,and
    then
      ssVarSet #29 0x0063
      ssBoxDisable #60
      ssGobjEnable #63
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssVarIsEqual 0x000E 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0028 0x0000
      then
        ssVarSet #40 0x0001
        ssNpcForcePath #67 0x0006
        ssVarSet #14 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssVarIsEqual 0x000F 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0023 0x0000
      then
        ssVarSet #35 0x0001
        ssNpcCrouch #67 0x0000
        ssNpcForcePath #67 0x0007
        ssVarSet #15 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssVarIsEqual 0x0010 0x0001 /and
    then
      ssGobjEnable #19
      ssVarSet #16 0x0063
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssVarIsEqual 0x0011 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0026 0x0000
      then
        ssVarSet #38 0x0001
        ssNpcForcePath #67 0x000A
        ssVarSet #17 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x0012 0x0001 /and
    then
      ssVarSet #18 0x0063
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssVarIsEqual 0x0013 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0022 0x0000
      then
        ssVarSet #34 0x0001
        ssNpcForcePath #67 0x001D
        ssVarSet #19 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
      cond ssVarIsEqual 0x0014 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x001F 0x0000
      then
        ssVarSet #31 0x0001
        ssNpcForcePath #67 0x0029
        ssVarSet #20 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssVarIsEqual 0x0015 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0020 0x0000
      then
        ssVarSet #32 0x0001
        ssNpcForcePath #67 0x002B
        ssVarSet #21 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
      cond ssVarIsEqual 0x0016 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0024 0x0000
      then
        ssVarSet #36 0x0001
        ssNpcForcePath #67 0x0033
        ssVarSet #22 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
      cond ssVarIsEqual 0x0017 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x001E 0x0000
      then
        ssVarSet #30 0x0001
        ssNpcForcePath #67 0x004E
        ssVarSet #23 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
      cond ssVarIsEqual 0x0018 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0025 0x0000
      then
        ssVarSet #37 0x0001
        ssNpcForcePath #67 0x0054
        ssVarSet #24 0x0063
      endif
    endif
    if
      cond ssVarIsEqual 0x000D 0x0001
      cond ssVarIsEqual 0x0019 0x0001 /and
    then
      ssDo #11
      ssVarSet #25 0x0063
    endif
    if
      cond ssNpcIsDead 0x8200 /all
      cond ssVarIsEqual 0x001A 0x0000 /and
    then
      ssVarSet #26 0x0063
      ssTimerSet #1 0x0028
    endif
    if
      cond ssNpcIsDown 0x0085
      cond ssNpcIsInViewCone 0x0085 /not,and
      cond ssNpcIsActive 0x0085 /and
    then
      ssNpcDisable 0x0085
    endif
    if
      cond ssNpcIsDown 0x0086
      cond ssNpcIsInViewCone 0x0086 /not,and
      cond ssNpcIsActive 0x0086 /and
    then
      ssNpcDisable 0x0086
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssVarSet #14 0x0001
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      if
        cond ssVarIsEqual 0x0028 0x0000
      then
        ssVarSet #40 0x0001
        ssNpcForcePath #67 0x0006
      endif
    endif
    if
      cond ssVarIsEqual 0x0002 0x0002
    then
      if
        cond ssVarIsEqual 0x0028 0x0000
      then
        ssVarSet #40 0x0001
        ssNpcForcePath #67 0x0006
      endif
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #15 0x0001
      ssNpcCrouch #67 0x0001
      ssNpcEnable #102
      ssBoxEnable #116
      ssBoxDisable #117
      ssNpcSetAwareness #102 0x0002
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      if
        cond ssVarIsEqual 0x0023 0x0000
      then
        ssVarSet #35 0x0001
        ssNpcForcePath #67 0x0007
      endif
    endif
    if
      cond ssVarIsEqual 0x0003 0x0002
    then
      if
        cond ssVarIsEqual 0x0023 0x0000
      then
        ssVarSet #35 0x0001
        ssNpcForcePath #67 0x0007
      endif
    endif
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssVarSet #16 0x0001
      ssNpcCrouch #67 0x0001
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssGobjEnable #19
    endif
    if
      cond ssVarIsEqual 0x0004 0x0002
    then
      ssGobjEnable #19
    endif
    end
  endevent
  event 33 0x0013
    ssGabeTeleport 0x00D3 #8
    ssXAPlay 0x0096
    end
  endevent
  event 34 0x0013
    ssXAStop #0
    ssNpcEnable 0x8200
    ssNpcStop 0x8200
    ssTimerSet #4 0x0032
    ssNpcCrouch #67 0x0001
    ssVarSet #28 0x0001
    ssTimerSet #6 0x0005
    ssCheckpoint #0
    end
  endevent
  event 8 0x0006
    if
      cond ssVarIsEqual 0x0027 0x0000
    then
      ssVarSet #39 0x0001
      ssNpcForcePath #67 0x0009
    endif
    end
  endevent
  event 8 0x0004
    ssNpcMoveNormal 0x8200
    ssNpcForcePath 0x0085 #3
    ssNpcForcePath 0x0086 #4
    ssNpcSetAwareness 0x8200 #2
    end
  endevent
  event 9 0x0085
    ssTimerSet #5 0x0064
    ssNpcCrouch 0x0085 #1
    ssNpcMoveNormal 0x0085
    end
  endevent
  event 9 0x0086
    ssTimerSet #5 0x0064
    ssNpcMoveNormal 0x0086
    end
  endevent
  event 8 0x0005
    ssNpcSetTarget 0x8200 0x0043
    ssNpcSetFireMode 0x8200 #3
    ssNpcSetHeadShot 0x8200 #1
    ssNpcSetTargetHitProbability 0x8200 #3
    ssNpcSetTargetModifier 0x8200 #7
    end
  endevent
  event 11 0x0003
    if
      cond ssVarIsEqual 0x0006 0x0000
    then
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
    then
    endif
    if
      cond ssVarIsEqual 0x0006 0x0002
    then
    endif
    end
  endevent
  event 8 0x0001
    ssVarSet #29 0x0001
    end
  endevent
  event 33 0x003F
    ssBoxDisable #98
    ssGabeTeleport #65 0x0008
    ssNpcTeleportToPoint #67 0x000A
    ssNpcForcePath #67 0x000B
    end
  endevent
  event 11 0x000C
    if
      cond ssVarIsEqual 0x001B 0x0000
    then
      ssVarSet #27 0x0001
      ssXAPlay 0x0106
      ssNpcDisable 0x0085
      ssNpcDisable 0x0086
      ssTimerSet #2 0x0021
      ssTimerSet #3 0x003B
    endif
    end
  endevent
  event 34 0x003F
    ssXAStop #0
    ssVarSet #27 0x0001
    ssTimerSet #2 0x0001
    ssNpcDisable 0x0085
    ssNpcDisable 0x0086
    end
  endevent
  event 8 0x0002
    ssVarSet 0x8003 #1
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x0029 0x0000
    then
      ssVarSet #41 0x0001
      ssNpcForcePath #67 0x000D
    endif
    end
  endevent
  event 11 0x0004
    ssVarSet #28 0x0000
    if
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssNpcCrouch #67 0x0000
      ssVarSet #19 0x0001
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
    then
      if
        cond ssVarIsEqual 0x0022 0x0000
      then
        ssVarSet #34 0x0001
        ssNpcCrouch #67 0x0000
        ssNpcForcePath #67 0x001D
      endif
    endif
    if
      cond ssVarIsEqual 0x0007 0x0002
    then
      if
        cond ssVarIsEqual 0x0022 0x0000
      then
        ssVarSet #34 0x0001
        ssNpcCrouch #67 0x0000
        ssNpcForcePath #67 0x001D
      endif
    endif
    end
  endevent
  event 11 0x0005
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssVarSet #20 0x0001
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      if
        cond ssVarIsEqual 0x001F 0x0000
      then
        ssVarSet #31 0x0001
        ssNpcForcePath #67 0x0029
      endif
    endif
    if
      cond ssVarIsEqual 0x0008 0x0002
    then
      if
        cond ssVarIsEqual 0x001F 0x0000
      then
        ssVarSet #31 0x0001
        ssNpcForcePath #67 0x0029
      endif
    endif
    end
  endevent
  event 11 0x0006
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssVarSet #21 0x0001
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
    then
      if
        cond ssVarIsEqual 0x0020 0x0000
      then
        ssVarSet #32 0x0001
        ssNpcForcePath #67 0x002B
      endif
    endif
    if
      cond ssVarIsEqual 0x0009 0x0002
    then
      if
        cond ssVarIsEqual 0x0020 0x0000
      then
        ssVarSet #32 0x0001
        ssNpcForcePath #67 0x002B
      endif
    endif
    end
  endevent
  event 11 0x0007
    if
      cond ssVarIsEqual 0x000A 0x0000
    then
      ssVarSet #22 0x0001
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      if
        cond ssVarIsEqual 0x0024 0x0000
      then
        ssVarSet #36 0x0001
        ssNpcForcePath #67 0x0033
      endif
    endif
    if
      cond ssVarIsEqual 0x000A 0x0002
    then
      if
        cond ssVarIsEqual 0x0024 0x0000
      then
        ssVarSet #36 0x0001
        ssNpcForcePath #67 0x0033
      endif
    endif
    end
  endevent
  event 11 0x0008
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssVarSet #23 0x0001
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      if
        cond ssVarIsEqual 0x001E 0x0000
      then
        ssVarSet #30 0x0001
        ssNpcForcePath #67 0x004E
      endif
    endif
    if
      cond ssVarIsEqual 0x000B 0x0002
    then
      if
        cond ssVarIsEqual 0x001E 0x0000
      then
        ssVarSet #30 0x0001
        ssNpcForcePath #67 0x004E
      endif
    endif
    end
  endevent
  event 11 0x0009
    if
      cond ssVarIsEqual 0x000C 0x0000
    then
      ssVarSet #24 0x0001
    endif
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      if
        cond ssVarIsEqual 0x0025 0x0000
      then
        ssVarSet #37 0x0001
        ssNpcForcePath #67 0x0054
      endif
    endif
    if
      cond ssVarIsEqual 0x000C 0x0002
    then
      if
        cond ssVarIsEqual 0x0025 0x0000
      then
        ssVarSet #37 0x0001
        ssNpcForcePath #67 0x0054
      endif
    endif
    end
  endevent
  event 11 0x000A
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #25 0x0001
    endif
    if
      cond ssVarIsEqual 0x000D 0x0001
    then
      ssDo #11
    endif
    if
      cond ssVarIsEqual 0x000D 0x0002
    then
      ssDo #11
    endif
    end
  endevent
  event 11 0x000B
    ssScriptEnable #12
    ssScriptDisable #14
    end
  endevent
  event 3 0x0071
    ssBoxDisable #113
    ssScriptEnable #12
    ssScriptDisable #14
    end
  endevent
  event 3 0x0009
    ssVarSet #2 0x0000
    end
  endevent
  event 3 0x000A
    ssVarSet #2 0x0000
    end
  endevent
  event 3 0x000B
    ssVarSet #2 0x0000
    end
  endevent
  event 3 0x000C
    ssVarSet #2 0x0001
    end
  endevent
  event 3 0x000D
    ssVarSet #2 0x0002
    end
  endevent
  event 3 0x000E
    ssVarSet #3 0x0000
    end
  endevent
  event 3 0x000F
    ssVarSet #3 0x0001
    end
  endevent
  event 3 0x0010
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x0011
    ssVarSet #4 0x0000
    end
  endevent
  event 3 0x0012
    ssVarSet #4 0x0001
    end
  endevent
  event 3 0x0013
    ssVarSet #4 0x0002
    end
  endevent
  event 3 0x0014
    ssVarSet #5 0x0000
    end
  endevent
  event 3 0x0015
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x0016
    ssVarSet #5 0x0002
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
  event 3 0x0019
    ssVarSet #6 0x0002
    end
  endevent
  event 3 0x001A
    ssVarSet #7 0x0000
    end
  endevent
  event 3 0x001B
    ssVarSet #7 0x0001
    end
  endevent
  event 3 0x001C
    ssVarSet #7 0x0002
    end
  endevent
  event 3 0x001D
    ssVarSet #8 0x0000
    end
  endevent
  event 3 0x001E
    ssVarSet #8 0x0001
    end
  endevent
  event 3 0x001F
    ssVarSet #8 0x0002
    end
  endevent
  event 3 0x0020
    ssVarSet #9 0x0000
    end
  endevent
  event 3 0x0021
    ssVarSet #9 0x0001
    end
  endevent
  event 3 0x0022
    ssVarSet #9 0x0002
    end
  endevent
  event 3 0x0023
    ssVarSet #10 0x0000
    end
  endevent
  event 3 0x0024
    ssVarSet #10 0x0001
    end
  endevent
  event 3 0x0025
    ssVarSet #10 0x0002
    end
  endevent
  event 3 0x0000
    ssVarSet #11 0x0000
    end
  endevent
  event 3 0x0001
    ssVarSet #11 0x0001
    end
  endevent
  event 3 0x0002
    ssVarSet #11 0x0002
    end
  endevent
  event 3 0x0003
    ssVarSet #12 0x0000
    end
  endevent
  event 3 0x0004
    ssVarSet #12 0x0001
    end
  endevent
  event 3 0x0005
    ssVarSet #12 0x0002
    end
  endevent
  event 3 0x0006
    ssVarSet #13 0x0000
    end
  endevent
  event 3 0x0007
    ssVarSet #13 0x0001
    end
  endevent
  event 3 0x0008
    ssVarSet #13 0x0002
    end
  endevent
  tail 0x0001
  leftover 0x00188440
endscript

script FIRSTBADSITUATION
  flags 0x01FF0401
  data 0x0067 0x0068 0x006D 0x0091
  timers 0
  timerpad 0x424F
  start event 2 +30
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssNpcEnable 0x8400
    ssNpcStop 0x0091
    ssTimerSet #0 0x00C8
    ssNpcSetTarget 0x8400 0x0098
    ssNpcSetAwareness 0x8400 #2
    ssNpcForcePath #103 0x0003
    ssNpcForcePath #104 0x0002
    ssNpcForcePath #109 0x0006
    end
  endevent
  event 8 0x0000
    ssNpcRun 0x0091 #1
    ssNpcForcePath 0x0091 #8
    ssNpcSetFireMode 0x0091 #3
    ssNpcSetTargetHitProbability 0x0091 #3
    end
  endevent
  event 9 0x0091
    if
      cond ssDATAIsEqual 0x0008
    then
      if
        cond ssNpcIsActive 0x0042
      then
        ssNpcSetTarget 0x0091 0x0042
        ssNpcSetFireMode 0x0091 #3
        ssNpcSetHeadShot 0x0091 #1
        ssXAPlayGobjLow 0x01FD 0x0042
      endif
      if
        cond ssNpcIsActive 0x0043
      then
        ssNpcSetTarget 0x0091 0x0043
        ssNpcSetFireMode 0x0091 #3
        ssNpcSetHeadShot 0x0091 #1
        ssXAPlayGobjLow 0x01FD 0x0043
      endif
    endif
    end
  endevent
  event 13 0x0091
    ssGobjSetDisableNever 0x0091 #0
    ssGobjSetActivationDist 0x0091
    ssBoxEnable 0x008F
    end
  endevent
  event 9 0x0067
    ssNpcMoveNormal #103
    end
  endevent
  event 9 0x0068
    ssNpcMoveNormal #104
    end
  endevent
  event 9 0x006D
    ssNpcMoveNormal #109
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
      cond ssNpcIsInViewCone 0x0042 /not,and
      cond ssNpcIsDown 0x0042 /not,and
    then
      ssVarSet 0x8001 0x0063
      ssGobjSetDisableNever #66 0x0000
      ssNpcDisable #66
      ssNpcEnable #67
      ssGobjSetDisableNever #67 0x0001
      ssNpcStop #67
      ssNpcCrouch #67 0x0001
    endif
    if
      cond ssNpcIsDead 0x8400 /all
    then
      ssVarSet 0x8002 #1
      ssBoxDisable #111
      ssCheckpoint #0
      ssScriptEnable #14
      ssScriptDisable #15
    endif
    end
  endevent
  tail 0x0091
  leftover 0x14430042
endscript

script KID
  flags 0x08001101
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0
  start events +272
  event 1 0x0000
    ssGobjHide #23
    ssNpcEnable #66
    ssGobjSetDisableNever #66 0x0001
    ssNpcStop #66
    ssTimerSet #0 0x0037
    ssBoxDisable 0x008F
    end
  endevent
  event 8 0x0000
    ssNpcRun #66 0x0001
    ssNpcForcePath #66 0x000C
    ssXAPlayGobj 0x014A 0x0042
    end
  endevent
  event 3 0x0068
    ssVarSet #15 0x0001
    end
  endevent
  event 9 0x0042
    if
      cond ssDATAIsEqual 0x000C
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0013
    then
      ssDo #1
    endif
    if
      cond ssDATAIsEqual 0x0018
    then
      ssDo #2
    endif
    if
      cond ssDATAIsEqual 0x0025
    then
      ssDo #3
    endif
    if
      cond ssDATAIsEqual 0x002F
    then
      ssDo #4
    endif
    if
      cond ssDATAIsEqual 0x0034
    then
      ssVarSet 0x8001 #1
      ssDo #5
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssNpcForcePath #66 0x0013
      ssVarSet #6 0x0063
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssVarIsEqual 0x0001 0x0001 /and
    then
      ssDo #6
      ssVarSet #7 0x0063
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssVarIsEqual 0x0003 0x0001 /and
    then
      ssDo #8
      ssVarSet #9 0x0063
    endif
    if
      cond ssVarIsEqual 0x000A 0x0001
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
    endif
    if
      cond ssBoxIsInUse 0x008F
      cond ssNpcIsDown 0x0091 /and
      cond ssVarIsEqual 0x000C 0x0000 /and
    then
      ssVarSet #12 0x0063
      ssBoxDisable 0x008F
      ssNpcDisable 0x0091
    endif
    if
      cond ssVarIsEqual 0x000F 0x0001
      cond ssGabeIsNear 0x0042 0x0010 /and
    then
      ssVarSet #15 0x0063
      ssXAPlayGobjLow 0x01C5 0x0042
    endif
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssBoxDisable 0x00C7
      ssVarSet 0x8002 0x0063
      ssNpcStop #67
      ssNpcCrouch #67 0x0000
      ssNpcForcePath #67 0x0005
      ssScriptDisable #16
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #6 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssTimerSet #1 0x001A
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssVarSet #6 0x0063
      ssNpcForcePath #66 0x0013
    endif
    end
  endevent
  event 8 0x0001
    ssVarSet #6 0x0063
    ssNpcForcePath #66 0x0013
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #7 0x0001
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssDo #6
    endif
    if
      cond ssVarIsEqual 0x0001 0x0002
    then
      ssDo #6
    endif
    end
  endevent
  event 8 0x0003
    ssDo #6
    end
  endevent
  event 11 0x0006
    ssVarSet #7 0x0063
    ssNpcCrouch #66 0x0001
    ssNpcCASAction #66 0x0054
    ssTimerSet #2 0x0064
    ssXAPlayGobjLow 0x014B 0x0042
    end
  endevent
  event 8 0x0002
    ssNpcCrouch #66 0x0000
    ssGobjShow #23
    ssNpcCASAction #66 0x0094
    ssNpcForcePath #66 0x0018
    ssNpcRun #66 0x0001
    ssTimerSet #4 0x004F
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssDo #7
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssDo #7
    endif
    if
      cond ssVarIsEqual 0x0002 0x0002
    then
      ssDo #7
    endif
    end
  endevent
  event 11 0x0007
    ssNpcCrouch #66 0x0001
    end
  endevent
  event 8 0x0004
    ssGobjDamage #23 0x03E8
    ssTimerSet #5 0x0013
    end
  endevent
  event 8 0x0005
    ssNpcCrouch #66 0x0000
    ssNpcForcePath #66 0x0025
    end
  endevent
  event 11 0x0003
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSet #9 0x0001
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssDo #8
    endif
    if
      cond ssVarIsEqual 0x0003 0x0002
    then
      ssTimerSet #6 0x000A
    endif
    end
  endevent
  event 11 0x0008
    ssNpcStop #66
    ssXAPlayGobjLow 0x0090 0x0042
    ssScriptDisable #0
    end
  endevent
  event 3 0x0063
    ssTimerSet #6 0x0000
    ssBoxDisable #99
    ssNpcForcePath #66 0x002F
    ssScriptEnable #0
    end
  endevent
  event 8 0x0006
    ssBoxDisable #99
    ssNpcForcePath #66 0x002F
    ssScriptEnable #0
    end
  endevent
  event 11 0x0004
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssXAPlayGobjLow 0x01FD 0x0042
      ssNpcForcePath #66 0x0034
      ssVarSet #10 0x0001
      ssDo #10
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssXAPlayGobjLow 0x0177 0x0042
      ssNpcForcePath #66 0x0034
      ssDo #10
    endif
    if
      cond ssVarIsEqual 0x0004 0x0002
    then
      ssXAPlayGobjLow 0x0120 0x0042
      ssNpcForcePath #66 0x0034
      ssDo #10
    endif
    end
  endevent
  event 11 0x000A
    ssBoxDisable #64
    ssScriptEnable #15
    end
  endevent
  event 11 0x0005
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssTimerSet #7 0x00A0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
    then
      ssTimerSet #7 0x00FA
    endif
    if
      cond ssVarIsEqual 0x0005 0x0002
    then
      ssTimerSet #7 0x00FA
    endif
    end
  endevent
  event 8 0x0007
    if
      cond ssVarIsEqual 0x000E 0x0000
    then
      ssVarSet #14 0x0063
      ssDo #9
    endif
    end
  endevent
  event 3 0x00C6
    ssBoxDisable 0x00C6
    ssVarSet #14 0x0063
    ssTimerSet #7 0x0000
    end
  endevent
  event 3 0x00C7
    ssBoxDisable 0x00C7
    ssGobjDamage #66 0x03E8
    ssGobjDamage #66 0x03E8
    end
  endevent
  event 11 0x0009
    end
  endevent
  event 3 0x00B2
    ssVarSet #0 0x0000
    end
  endevent
  event 3 0x00B3
    ssVarSet #0 0x0001
    end
  endevent
  event 3 0x00B4
    ssVarSet #0 0x0002
    end
  endevent
  event 3 0x00B5
    ssVarSet #1 0x0000
    end
  endevent
  event 3 0x00B6
    ssVarSet #1 0x0001
    end
  endevent
  event 3 0x00B7
    ssVarSet #1 0x0002
    end
  endevent
  event 3 0x00B8
    ssVarSet #2 0x0000
    end
  endevent
  event 3 0x00B9
    ssVarSet #2 0x0001
    end
  endevent
  event 3 0x00BA
    ssVarSet #2 0x0002
    end
  endevent
  event 3 0x00BB
    ssVarSet #3 0x0000
    end
  endevent
  event 3 0x00BC
    ssVarSet #3 0x0001
    end
  endevent
  event 3 0x00BD
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x00BE
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x00BF
    ssVarSet #3 0x0002
    end
  endevent
  event 3 0x00C0
    ssVarSet #4 0x0000
    end
  endevent
  event 3 0x00C1
    ssVarSet #4 0x0001
    end
  endevent
  event 3 0x00C2
    ssVarSet #4 0x0002
    end
  endevent
  event 3 0x00C3
    ssVarSet #5 0x0000
    end
  endevent
  event 3 0x00C4
    ssVarSet #5 0x0001
    end
  endevent
  event 3 0x00C5
    ssVarSet #5 0x0002
    end
  endevent
  event 3 0x0042
    ssVarSet #16 0x0000
    end
  endevent
  event 3 0x0041
    ssVarSet #16 0x0001
    end
  endevent
  event 3 0x006F
    ssBoxDisable #111
    ssGobjDamage #66 0x03E8
    ssGobjDamage #66 0x03E8
    end
  endevent
  tail 0x0063
  leftover 0x1BC321C3
endscript

script NITEVIZ
  flags 0x00000101
  data 0x0000 0x0000
  start event 1 +7
  event 1 0x0000
    ssBoxDisable 0x0094
    ssBoxDisable 0x0092
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
      cond ssVarIsEqual 0x8003 0x0001 /and
    then
      ssVarSet 0x8003 0x0063
      ssVarSet #0 0x0063
      ssNightVision #1
      ssBoxEnable 0x0094
      ssBoxEnable 0x0092
    endif
    end
  endevent
  event 3 0x0094
    ssNightVision #1
    end
  endevent
  event 4 0x0092
    ssNightVision #0
    end
  endevent
  event 3 0x0095
    ssNightVision #1
    end
  endevent
  event 4 0x0093
    ssNightVision #0
    end
  endevent
  tail 0x0094
  leftover 0xFF003181
endscript

script ACTIVATION
  flags 0x00FF1401
  data 0x0077 0x0078 0x0066 0x0067 0x0068 0x006C 0x006D 0x0074 0x0075 0x0076 0x0077 0x0078 0x0079 0x007A 0x0085 0x0086 0x0087 0x0088 0x0089 0x008A
  start 0x2D8
  event 1 0x0000
    ssBoxDisable #116
    ssBoxDisable 0x00B0
    ssNpcSetTarget 0x8902 0x0098
    ssNpcSetTarget 0x890B 0x0098
    end
  endevent
  event 3 0x0075
    ssBoxDisable #117
    ssBoxEnable #116
    ssNpcEnable #102
    ssNpcSetAwareness #102 0x0002
    ssNpcDestinationPoint #102 0x0003
    end
  endevent
  event 9 0x0066
    ssNpcCrouch #102 0x0001
    ssNpcMoveNormal #102
    end
  endevent
  event 3 0x0074
    if
      cond ssNpcIsAlive 0x0066
    then
      ssNpcEnable #102
    endif
    end
  endevent
  event 4 0x0074
    if
      cond ssNpcIsAlive 0x0066
    then
      ssNpcDisable #102
    endif
    if
      cond ssNpcIsAlive 0x0066 /not
    then
      ssNpcDisable #102
      ssBoxDisable #116
    endif
    end
  endevent
  event 3 0x00AE
    ssBoxEnable 0x00B0
    end
  endevent
  event 3 0x00AF
    ssBoxDisable 0x00B0
    end
  endevent
  event 3 0x00B0
    if
      cond ssNpcIsAlive 0x8200 /any
    then
      ssNpcEnable 0x8200
    endif
    if
      cond ssNpcIsDead 0x8200 /all
    then
      ssBoxDisable 0x00B0
    endif
    end
  endevent
  event 4 0x00B0
    ssNpcDisable 0x8200
    if
      cond ssNpcIsDead 0x8200 /all
    then
      ssNpcDisable 0x8200
      ssBoxDisable 0x00B0
    endif
    end
  endevent
  event 41 0x0077
    ssNpcSetAwareness #119 0x0002
    ssNpcDestinationPoint #119 0x0003
    end
  endevent
  event 9 0x0077
    ssNpcCrouch #119 0x0001
    end
  endevent
  event 41 0x0078
    ssNpcSetAwareness #120 0x0002
    ssNpcDestinationPoint #120 0x0002
    end
  endevent
  event 9 0x0078
    ssNpcCrouch #120 0x0001
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script EXPLOSIONSWOO
  flags 0x01000201
  data 0x0000 0x0000
  timers 0
  timerpad 0x4F4D
  start event 4
  event 1 0x0000
    ssNpcRadarVisible #70 0x0000
    ssNpcInvulnerable #70
    ssNpcEnable #70
    ssNpcStop #70
    ssNpcThrowGrenade #70 0x0001
    end
  endevent
  event 16 0x0000
    ssNpcRadarVisible #70 0x0000
    end
  endevent
  event 24 0x0046
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssTimerSet #0 0x0001
    endif
    end
  endevent
  event 8 0x0000
    ssNpcThrowGrenade #70 0x0001
    end
  endevent
  event 3 0x0079
    ssNpcDisable #70
    end
  endevent
  event 3 0x007A
    ssNpcEnable #70
    ssTimerSet #0 0x0001
    end
  endevent
  event 3 0x0069
    ssBoxDisable #105
    ssTimerSet #0 0x0000
    ssVarSet #0 0x0001
    ssNpcEnable #121
    ssNpcEnable #122
    ssNpcForcePath #121 0x000F
    ssNpcForcePath #122 0x0002
    end
  endevent
  event 9 0x0079
    ssVarSet #1 0x0001
    ssNpcMoveNormal #121
    end
  endevent
  event 9 0x007A
    ssNpcCrouch #122 0x0001
    ssNpcMoveNormal #122
    end
  endevent
  event 3 0x00AD
    ssBoxDisable 0x00AD
    ssNpcDisable #121
    ssNpcDisable #122
    ssScriptDisable #19
    end
  endevent
  tail 0x2AC6
  leftover 0xFF000001
endscript

script TESTMEPLEASE
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcEnable 0x00D6
    ssNpcEnable 0x00D5
    ssNpcWalk 0x00D5 #1
    ssNpcForcePath 0x00D5 #3
    ssNpcCASAction 0x00D6 0x0058
    end
  endevent
  event 9 0x00D5
    ssNpcCASAction 0x00D5 0x0054
    end
  endevent
  leftover 0x00000000
endscript

script TESTUTOPIAANDON
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGabeTeleport #100 0x000B
    ssGobjSetDisableNever #68 0x0001
    ssNpcEnable #68
    ssNpcStop #68
    ssNpcCrouch #68 0x0001
    ssScriptEnable #11
    end
  endevent
  leftover 0x00000000
endscript

script TIMERSCRIPT
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x4650
    end
  endevent
  event 8 0x0000
    ssVarSet 0x800A 0x0063
    ssScriptDisable #22
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssGobjEnable #6
    ssNpcEnable #71
    ssNpcStop #71
    end
  endevent
  event 33 0x0006
    ssTimerSet #0 0x00D2
    end
  endevent
  event 8 0x0000
    ssNpcForcePath #71 0x0004
    ssGobjLookAt #71 0x0098
    ssNpcSetTarget #71 0x0098
    ssNpcSetFireMode #71 0x0001
    end
  endevent
  event 9 0x0047
    if
      cond ssDATAIsEqual 0x0004
    then
      ssNpcStop #71
      ssTimerSet #1 0x01B8
      ssXAPlay #14
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcStop #71
    endif
    end
  endevent
  event 8 0x0001
    ssNpcForcePath #71 0x0007
    end
  endevent
  event 34 0x0006
    ssTimerSet #0 0x0000
    ssXAStop #0
    ssNpcDisable #71
    ssScriptEnable #22
    ssScriptEnable #16
    ssScriptEnable #19
    ssScriptEnable #0
    ssScriptDisable #23
    end
  endevent
  leftover 0x0004FE08
endscript

script LEVEL
  flags 0x01000E01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4941
  start 0x20C
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssScriptEnable #18
    ssBoxDisable #81
    ssBoxDisable #94
    ssScriptEnable #2
    ssScriptEnable #17
    ssNpcCASAction 0x0092 0x005A
    ssNpcCASAction 0x0093 0x005A
    ssGobjHide #73
    ssGobjHide 0x00F4
    ssNpcSetTexture 0x0092 #11
    ssNpcSetTexture 0x0093 #11
    ssBoxDisable #95
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssCmd4B #39
      ssScriptEnable #23
      ssVarSet #13 0x0001
    endif
    end
  endevent
  event 16 0x0000
    ssCmd4B #39
    ssNpcCASAction 0x0092 0x005A
    ssNpcCASAction 0x0092 0x0058
    ssNpcCASAction 0x0093 0x005A
    ssNpcSetTexture 0x0092 #11
    ssNpcSetTexture 0x0093 #11
    end
  endevent
  event 13 0x00B4
    ssVarSet #0 0x0001
    end
  endevent
  event 3 0x0060
    ssBoxDisable #96
    end
  endevent
  event 3 0x00AC
    ssScriptEnable #10
    ssBoxDisable 0x00AC
    end
  endevent
  event 3 0x0051
    ssScriptDisable #11
    end
  endevent
  event 3 0x0040
    ssBoxDisable #64
    ssScriptEnable #15
    end
  endevent
  event 10 0x0003
    ssCmd4C #4 0x0003
    end
  endevent
  event 40 0x0042
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0043
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0044
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0045
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0047
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0092
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x0093
    ssCmd1E #2 0x0000
    end
  endevent
  event 3 0x009B
    ssVarSet #12 0x0001
    end
  endevent
  event 4 0x009B
    ssVarSet #12 0x0000
    end
  endevent
  event 13 0x0095
    if
      cond ssObjectiveIsCompleted 0x0004 /not
    then
      ssXAStop #0
      ssCmd08 #2 0x0004
    endif
    end
  endevent
  event 13 0x0096
    if
      cond ssObjectiveIsCompleted 0x0004 /not
    then
      ssXAStop #0
      ssCmd08 #2 0x0004
    endif
    end
  endevent
  leftover 0x0000524F
endscript
