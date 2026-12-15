; JUNGLE.SS: 25 level scripts (format: docs/LEVEL_SCRIPTS.md)

script NPCSWAP
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 2 +9
  event 1 0x0000
    ssBoxDisable 0x00B5
    ssModelOp #0 0x0001
    ssModelOp #1 0x00A2
    ssVarSet #2 0x0001
    end
  endevent
  event 16 0x0000
    ssModelOp #0 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
    then
      ssVarSet 0x800C #1
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssVarSet 0x800C #2
    endif
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssVarSet 0x800C #3
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x800C 0x0001
    then
      ssVarSet 0x800C #0
      ssNpcDisable 0x00A2
      ssModelOp #3 0x00A2
      ssModelOp #1 0x00A9
      ssVarSet #0 0x0001
      ssVarSet #2 0x0000
    endif
    if
      cond ssVarIsEqual 0x800C 0x0002
    then
      ssVarSet 0x800C #0
      ssModelOp #3 0x00A2
      ssModelOp #1 0x00FE
      ssVarSet #2 0x0000
      ssVarSet #1 0x0001
    endif
    if
      cond ssVarIsEqual 0x800C 0x0003
    then
      ssVarSet 0x800C #0
      ssModelOp #3 0x00A9
      ssModelOp #1 0x00A2
      ssVarSet #0 0x0000
      ssVarSet #2 0x0001
    endif
    end
  endevent
  event 3 0x00B5
    ssBoxDisable 0x00B5
    ssModelOp #3 0x00A2
    ssModelOp #2 0x00FE
    ssVarSet #2 0x0000
    ssVarSet #1 0x0001
    end
  endevent
  event 32 0x00A2
    ssVarSet 0x800D #1
    ssVarSet 0x800E #0
    ssVarSet 0x800F #0
    end
  endevent
  event 32 0x00A9
    ssVarSet 0x800D #0
    ssVarSet 0x800E #1
    ssVarSet 0x800F #0
    end
  endevent
  event 32 0x00FE
    ssVarSet 0x800D #0
    ssVarSet 0x800E #0
    ssVarSet 0x800F #1
    end
  endevent
  leftover 0x00A27981
endscript

script FAKEGABECHANGEWEAPON
  flags 0x00020301
  data 0x002B 0x002C 0x0000 0x0000
  start event 0 +46
  event 1 0x0000
    ssVarSetInfo #2 0x0000
    if
      cond ssWeaponIsEqual 0x0002 0x0000
    then
      ssNpcChangeWeapon 0x8200 #0
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0001
    then
      ssNpcChangeWeapon 0x8200 #1
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0002
    then
      ssNpcChangeWeapon 0x8200 #2
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0003
    then
      ssNpcChangeWeapon 0x8200 #3
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0004
    then
      ssNpcChangeWeapon 0x8200 #4
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0005
    then
      ssNpcChangeWeapon 0x8200 #5
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0006
    then
      ssNpcChangeWeapon 0x8200 #6
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0007
    then
      ssNpcChangeWeapon 0x8200 #7
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0008
    then
      ssNpcChangeWeapon 0x8200 #8
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0009
    then
      ssNpcChangeWeapon 0x8200 #9
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000A
    then
      ssNpcChangeWeapon 0x8200 #10
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000B
    then
      ssNpcChangeWeapon 0x8200 #11
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000C
    then
      ssNpcChangeWeapon 0x8200 #12
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000D
    then
      ssNpcChangeWeapon 0x8200 #13
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000E
    then
      ssNpcChangeWeapon 0x8200 #14
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x000F
    then
      ssNpcChangeWeapon 0x8200 #15
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0010
    then
      ssNpcChangeWeapon 0x8200 #16
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0011
    then
      ssNpcChangeWeapon 0x8200 #17
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0012
    then
      ssNpcChangeWeapon 0x8200 #18
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0013
    then
      ssNpcChangeWeapon 0x8200 #19
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0014
    then
      ssNpcChangeWeapon 0x8200 #20
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0015
    then
      ssNpcChangeWeapon 0x8200 #21
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0016
    then
      ssNpcChangeWeapon 0x8200 #22
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0017
    then
      ssNpcChangeWeapon 0x8200 #23
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0018
    then
      ssNpcChangeWeapon 0x8200 #24
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001A
    then
      ssNpcChangeWeapon 0x8200 #26
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001B
    then
      ssNpcChangeWeapon 0x8200 #27
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001C
    then
      ssNpcChangeWeapon 0x8200 #28
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001E
    then
      ssNpcChangeWeapon 0x8200 #30
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x001F
    then
      ssNpcChangeWeapon 0x8200 #31
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0020
    then
      ssNpcChangeWeapon 0x8200 #32
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0021
    then
      ssNpcChangeWeapon 0x8200 #33
    endif
    if
      cond ssWeaponIsEqual 0x0002 0x0025
    then
      ssNpcChangeWeapon 0x8200 #37
    endif
    ssScriptDisable #1
    end
  endevent
  leftover 0x2B5B001B
endscript

script SOUNDSTUFF
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    end
  endevent
  event 8 0x0001
    ssTimerSet #1 0x0078
    end
  endevent
  event 16 0x0000
    if
      cond ssBoxIsInUse 0x0032
    then
      ssCmd4C #47 0x002D
    endif
    if
      cond ssBoxIsInUse 0x0034
    then
      ssCmd4C #47 0x002E
    endif
    if
      cond ssBoxIsInUse 0x0036
    then
      ssCmd4C #47 0x002F
    endif
    if
      cond ssBoxIsInUse 0x0038
    then
      ssCmd4C #47 0x0030
    endif
    end
  endevent
  event 3 0x0032
    if
      cond ssNpcIsDead 0x002D /not
    then
      ssCmd4C #47 0x002D
    endif
    end
  endevent
  event 4 0x0032
    ssCmd4D #47
    end
  endevent
  event 3 0x0034
    if
      cond ssNpcIsDead 0x002E /not
    then
      ssCmd4C #47 0x002E
    endif
    end
  endevent
  event 4 0x0034
    ssCmd4D #47
    end
  endevent
  event 3 0x0036
    if
      cond ssNpcIsDead 0x002F /not
    then
      ssCmd4C #47 0x002F
    endif
    end
  endevent
  event 4 0x0036
    ssCmd4D #47
    end
  endevent
  event 3 0x0038
    if
      cond ssNpcIsDead 0x0030 /not
    then
      ssCmd4C #47 0x0030
    endif
    end
  endevent
  event 4 0x0038
    ssCmd4D #47
    end
  endevent
  event 13 0x002D
    ssCmd4D #47
    ssBoxDisable #50
    ssTimerSet #0 0x0027
    end
  endevent
  event 13 0x002E
    ssCmd4D #47
    ssBoxDisable #52
    ssTimerSet #0 0x0027
    end
  endevent
  event 13 0x002F
    ssCmd4D #47
    ssBoxDisable #54
    end
  endevent
  event 13 0x0030
    ssCmd4D #47
    ssBoxDisable #56
    end
  endevent
  leftover 0x0004FE06
endscript

script ENDOFLEVELCHECK
  flags 0x01FF0001
  timers 0
  start events +0
  event 1 0x0000
    if
      cond ssVarIsEqual 0x8005 0x0001
    then
      ssGobjMessage 0x00EB #18
      ssScriptDisable #3
    endif
    if
      cond ssVarIsEqual 0x8005 0x0002
    then
      ssGobjMessage 0x00EC #18
      ssTimerSet #0 0x0005
    endif
    if
      cond ssVarIsEqual 0x8005 0x0003
    then
      ssGobjMessage 0x00ED #18
      ssScriptDisable #3
    endif
    end
  endevent
  event 8 0x0000
    ssXARadio #30 0x0000
    ssCmd08 #0 0x0006
    ssScriptDisable #3
    end
  endevent
  tail 0x8400
  leftover 0x00038005
endscript

script KABOOM
  flags 0x00121401
  data 0x00BA 0x00BB 0x00BC 0x00BD 0x00BE 0x00BF 0x00C0 0x00C1 0x00C2 0x00C3 0x00C4 0x00C5 0x00C6 0x00C7 0x00C8 0x00C9 0x00CA 0x00CB 0x0000 0x0000
  start 0x2D4
  event 0 0x0000
    if
      cond ssCond28 0x00BA 0x0028
    then
      ssVarSetInfo #18 0x0003
      ssVarSetInfo #19 0x0004
      if
        cond ssVarIsLessThan 0x0012 0x0002
      then
        ssVarSet #18 0x0002
      endif
      if
        cond ssVarIsGreaterThan 0x0012 0x0012
      then
        ssVarSet #18 0x0012
      endif
      if
        cond ssVarIsLessThan 0x0012 0x0004
      then
        ssGobjDamage 0x8B00 0x03E8
        ssGobjDamage 0x8B00 0x03E8
        ssGobjDamage 0x870B 0x03E8
        ssGobjDamage 0x870B 0x03E8
      endif
      ssCmd0A 0x2012
    else
      ssCmd0A #0
    endif
    end
  endevent
  leftover 0x424F4726
endscript

script NODETECTORYET
  flags 0x00121501
  data 0x00BA 0x00BB 0x00BC 0x00BD 0x00BE 0x00BF 0x00C0 0x00C1 0x00C2 0x00C3 0x00C4 0x00C5 0x00C6 0x00C7 0x00C8 0x00C9 0x00CA 0x00CB 0x0000 0x0000 0x0000 0x0000
  start 0x300
  event 0 0x0000
    if
      cond ssCond28 0x00BA 0x0028
    then
      ssVarSetInfo #19 0x0003
      ssVarSetInfo #20 0x0004
      if
        cond ssVarIsLessThan 0x0013 0x0002
      then
        ssVarSet #19 0x0002
      endif
      if
        cond ssVarIsGreaterThan 0x0013 0x0012
      then
        ssVarSet #19 0x0012
      endif
      if
        cond ssVarIsLessThan 0x0013 0x0004
      then
        ssGobjDamage 0x8B00 0x03E8
        ssGobjDamage 0x8B00 0x03E8
        ssGobjDamage 0x870B 0x03E8
        ssGobjDamage 0x870B 0x03E8
      endif
    else
      ssCmd0A #0
    endif
    end
  endevent
  leftover 0x00000000
endscript

script CROPS0
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable 0x0087
    ssBoxEnable 0x008F
    ssBoxEnable 0x0092
    ssGobjShow 0x00DD
    ssGobjShow 0x00E5
    ssGobjShow 0x00E8
    end
  endevent
  event 10 0x00DD
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E5
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E8
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script CROPS1
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable 0x0088
    ssBoxEnable 0x008C
    ssBoxEnable 0x0091
    ssGobjShow 0x00DE
    ssGobjShow 0x00E2
    ssGobjShow 0x00E7
    end
  endevent
  event 10 0x00DE
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E2
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E7
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script CROPS2
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable 0x0089
    ssBoxEnable 0x008E
    ssBoxEnable 0x0093
    ssGobjShow 0x00DF
    ssGobjShow 0x00E4
    ssGobjShow 0x00E9
    end
  endevent
  event 10 0x00DF
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E4
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E9
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script CROPS3
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxEnable 0x008B
    ssBoxEnable 0x008D
    ssBoxEnable 0x0093
    ssGobjShow 0x00E1
    ssGobjShow 0x00E3
    ssGobjShow 0x00E9
    end
  endevent
  event 10 0x00E1
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E3
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  event 10 0x00E9
    ssVarInc 0x8005
    ssScriptEnable #3
    end
  endevent
  leftover 0x00000000
endscript

script BURNINGCROPS
  flags 0x014E5001
  data 0x004C 0x004D 0x004E 0x011F 0x0120 0x0121 0x0049 0x004A 0x004B 0x011C 0x011D 0x011E 0x004F 0x0050 0x0051 0x0122 0x0123 0x0124 0x0043 0x0044 0x0045 0x0116 0x0119 0x011B 0x0046 0x0047 0x0048 0x0117 0x0118 0x011A 0x0031 0x0032 0x0033 0x0104 0x0105 0x0106 0x0052 0x0053 0x0054 0x0125 0x0126 0x0127 0x0034 0x0035 0x0036 0x0107 0x0108 0x0109 0x0037 0x0038 0x0039 0x010A 0x010B 0x010C 0x0055 0x0056 0x0057 0x0128 0x0129 0x012A 0x003D 0x003E 0x003F 0x010D 0x010F 0x0111 0x003A 0x003B 0x003C 0x010E 0x0110 0x0112 0x0040 0x0041 0x0042 0x0113 0x0114 0x0115 0x0000 0x0000
  timers 0
  timerpad 0x424F
  start 0xAD8
  event 1 0x0000
    ssVarSetRandom #79 0x0004
    ssTimerSet #0 0x0028
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x0030
      cond ssVarIsEqual 0x004E 0x0000 /and
    then
      ssVarSet #78 0x0063
      ssGeneratorEnable #17
      ssGeneratorEnable #18
      ssGeneratorEnable #19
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
      ssGeneratorEnable #45
      ssGeneratorEnable #46
      ssGeneratorEnable #47
      ssGeneratorEnable #48
      ssGeneratorEnable #49
      ssGeneratorEnable #50
      ssGeneratorEnable #51
      ssGeneratorEnable #52
      ssGeneratorEnable #53
      ssGeneratorEnable #54
      ssGeneratorEnable #55
      ssGeneratorEnable #56
      ssGeneratorEnable #57
      ssGeneratorEnable #58
      ssGeneratorEnable #59
      ssGeneratorEnable #60
      ssGeneratorEnable #61
      ssGeneratorEnable #62
      ssGeneratorEnable #63
    endif
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x004F 0x0000
    then
      ssDo #0
    endif
    if
      cond ssVarIsEqual 0x004F 0x0001
    then
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x004F 0x0002
    then
      ssDo #2
    endif
    if
      cond ssVarIsEqual 0x004F 0x0003
    then
      ssDo #3
    endif
    end
  endevent
  event 11 0x0000
    ssBoxEnable #122
    ssBoxEnable 0x0082
    ssBoxEnable 0x0085
    ssGobjShow 0x8606
    ssBoxDisable #123
    ssGobjShow 0x860C
    ssBoxDisable #124
    ssGobjShow 0x8612
    ssBoxDisable #125
    ssGobjShow 0x8618
    ssBoxDisable #126
    ssGobjShow 0x861E
    ssBoxDisable #127
    ssGobjShow 0x8624
    ssBoxDisable 0x0080
    ssGobjShow 0x862A
    ssBoxDisable 0x0081
    ssGobjShow 0x8636
    ssBoxDisable 0x0083
    ssGobjShow 0x863C
    ssBoxDisable 0x0084
    ssGobjShow 0x8648
    ssBoxDisable 0x0086
    ssBoxEnable #14
    ssBoxEnable #15
    ssBoxEnable #16
    ssBoxEnable #17
    ssBoxEnable #18
    ssBoxEnable #19
    ssBoxEnable #20
    ssBoxEnable #21
    ssBoxEnable #22
    ssBoxEnable #23
    ssBoxEnable #24
    ssBoxEnable #25
    ssBoxEnable #26
    ssBoxEnable #27
    ssBoxEnable #28
    ssBoxEnable #29
    ssBoxEnable #30
    ssBoxEnable #31
    ssBoxEnable #32
    ssBoxEnable #33
    ssBoxEnable #34
    ssBoxEnable #41
    ssBoxEnable #42
    ssBoxEnable #43
    ssBoxEnable #47
    ssBoxEnable #48
    ssBoxEnable #49
    ssVarSet 0x8004 #1
    end
  endevent
  event 11 0x0001
    ssBoxEnable #123
    ssBoxEnable #127
    ssBoxEnable 0x0084
    ssGobjShow 0x8600
    ssBoxDisable #122
    ssGobjShow 0x860C
    ssBoxDisable #124
    ssGobjShow 0x8612
    ssBoxDisable #125
    ssGobjShow 0x8618
    ssBoxDisable #126
    ssGobjShow 0x8624
    ssBoxDisable 0x0080
    ssGobjShow 0x862A
    ssBoxDisable 0x0081
    ssGobjShow 0x8630
    ssBoxDisable 0x0082
    ssGobjShow 0x8636
    ssBoxDisable 0x0083
    ssGobjShow 0x8642
    ssBoxDisable 0x0085
    ssGobjShow 0x8648
    ssBoxDisable 0x0086
    ssBoxEnable #11
    ssBoxEnable #12
    ssBoxEnable #13
    ssBoxEnable #17
    ssBoxEnable #18
    ssBoxEnable #19
    ssBoxEnable #20
    ssBoxEnable #21
    ssBoxEnable #22
    ssBoxEnable #23
    ssBoxEnable #24
    ssBoxEnable #25
    ssBoxEnable #29
    ssBoxEnable #30
    ssBoxEnable #31
    ssBoxEnable #32
    ssBoxEnable #33
    ssBoxEnable #34
    ssBoxEnable #35
    ssBoxEnable #36
    ssBoxEnable #37
    ssBoxEnable #44
    ssBoxEnable #45
    ssBoxEnable #46
    ssBoxEnable #47
    ssBoxEnable #48
    ssBoxEnable #49
    ssVarSet 0x8004 #2
    end
  endevent
  event 11 0x0002
    ssBoxEnable #124
    ssBoxEnable 0x0081
    ssBoxEnable 0x0086
    ssGobjShow 0x8600
    ssBoxDisable #122
    ssGobjShow 0x8606
    ssBoxDisable #123
    ssGobjShow 0x8612
    ssBoxDisable #125
    ssGobjShow 0x8618
    ssBoxDisable #126
    ssGobjShow 0x861E
    ssBoxDisable #127
    ssGobjShow 0x8624
    ssBoxDisable 0x0080
    ssGobjShow 0x8630
    ssBoxDisable 0x0082
    ssGobjShow 0x863C
    ssBoxDisable 0x0084
    ssGobjShow 0x8642
    ssBoxDisable 0x0085
    ssGobjShow 0x8636
    ssBoxDisable 0x0083
    ssBoxEnable #11
    ssBoxEnable #12
    ssBoxEnable #13
    ssBoxEnable #14
    ssBoxEnable #15
    ssBoxEnable #16
    ssBoxEnable #20
    ssBoxEnable #21
    ssBoxEnable #22
    ssBoxEnable #23
    ssBoxEnable #24
    ssBoxEnable #25
    ssBoxEnable #26
    ssBoxEnable #27
    ssBoxEnable #28
    ssBoxEnable #29
    ssBoxEnable #30
    ssBoxEnable #31
    ssBoxEnable #35
    ssBoxEnable #36
    ssBoxEnable #37
    ssBoxEnable #41
    ssBoxEnable #42
    ssBoxEnable #43
    ssBoxEnable #44
    ssBoxEnable #45
    ssBoxEnable #46
    ssVarSet 0x8004 #3
    end
  endevent
  event 11 0x0003
    ssBoxEnable #126
    ssBoxEnable 0x0080
    ssBoxEnable 0x0086
    ssGobjShow 0x8600
    ssBoxDisable #122
    ssGobjShow 0x8606
    ssBoxDisable #123
    ssGobjShow 0x860C
    ssBoxDisable #124
    ssGobjShow 0x8612
    ssBoxDisable #125
    ssGobjShow 0x861E
    ssBoxDisable #127
    ssGobjShow 0x862A
    ssBoxDisable 0x0081
    ssGobjShow 0x8630
    ssBoxDisable 0x0082
    ssGobjShow 0x8636
    ssBoxDisable 0x0083
    ssGobjShow 0x863C
    ssBoxDisable 0x0084
    ssGobjShow 0x8642
    ssBoxDisable 0x0085
    ssBoxEnable #11
    ssBoxEnable #12
    ssBoxEnable #13
    ssBoxEnable #14
    ssBoxEnable #15
    ssBoxEnable #16
    ssBoxEnable #17
    ssBoxEnable #18
    ssBoxEnable #19
    ssBoxEnable #20
    ssBoxEnable #21
    ssBoxEnable #22
    ssBoxEnable #26
    ssBoxEnable #27
    ssBoxEnable #28
    ssBoxEnable #32
    ssBoxEnable #33
    ssBoxEnable #34
    ssBoxEnable #35
    ssBoxEnable #36
    ssBoxEnable #37
    ssBoxEnable #41
    ssBoxEnable #42
    ssBoxEnable #43
    ssBoxEnable #44
    ssBoxEnable #45
    ssBoxEnable #46
    ssVarSet 0x8004 #4
    end
  endevent
  leftover 0x424F4726
endscript

script UNDERGROUNDRR
  flags 0x06041101
  data 0x00FE 0x0100 0x00B7 0x00B8 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0
  start event 16 +2
  event 1 0x0000
    ssNpcStop 0x00FE
    ssNpcStop 0x0100
    ssNpcCrouch 0x00FE #1
    ssNpcStop 0x00B8
    ssNpcSurrender 0x0100 #1
    ssBoxDisable 0x00AD
    ssBoxDisable 0x00AE
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0010 0x0001
    then
      ssGeneratorDisable #26
      ssGeneratorDisable #28
      ssGeneratorDisable #29
      ssGeneratorDisable #30
      ssGeneratorDisable #33
      ssGeneratorBegone #26
      ssGeneratorBegone #28
      ssGeneratorBegone #29
      ssGeneratorBegone #30
      ssGeneratorBegone #33
    endif
    end
  endevent
  event 33 0x0007
    ssLevelDisableNPCs #0
    ssVarSet #16 0x0001
    ssGeneratorDisable #26
    ssGeneratorDisable #28
    ssGeneratorDisable #29
    ssGeneratorDisable #30
    ssGeneratorDisable #33
    ssGeneratorBegone #26
    ssGeneratorBegone #28
    ssGeneratorBegone #29
    ssGeneratorBegone #30
    ssGeneratorBegone #33
    ssGobjSetDisableNever 0x00B8 #1
    ssGobjSetDisableNever 0x0100 #1
    ssGobjSetDisableNever 0x00B7 #1
    ssGobjSetDisableNever 0x00FE #1
    ssVarSet #12 0x0001
    ssVarSet #9 0x0001
    if
      cond ssNpcIsActive 0x0100 /not
    then
      ssNpcEnable 0x0100
    endif
    if
      cond ssNpcIsActive 0x00B8 /not
    then
      ssNpcEnable 0x00B8
    endif
    ssNpcSetVisibilityDistances #32 0x0020
    ssGabeTeleport #1 0x001E
    ssTimerSet #1 0x001E
    ssNpcBeating 0x00B8
    ssTimerSet #2 0x000A
    end
  endevent
  event 8 0x0001
    ssNpcBeating 0x00B8
    ssTimerSet #0 0x003C
    end
  endevent
  event 8 0x0002
    ssXAPlay 0x00D5
    subtitle_wait "Guardia:\"Ti ho detto di tornare al lavoro!\"" 23
    end
  endevent
  event 34 0x0007
    ssXAStop #0
    ssTimerSet #2 0x0000
    if
      cond ssNpcIsActive 0x00FE /not
    then
      ssNpcEnable 0x00FE
    endif
    if
      cond ssNpcIsActive 0x00B7 /not
    then
      ssNpcEnable 0x00B7
    endif
    ssVarSet #9 0x0001
    ssNpcSetVisibilityDistances #0 0x0000
    ssCmd08 #0 0x0005
    ssCmd1E #0 0x0001
    if
      cond ssVarIsEqual 0x000A 0x0001
    then
      ssGabeTeleport 0x0153 #28
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssGabeTeleport #39 0x001F
    endif
    ssCheckpoint #0
    ssTimerSet #5 0x0005
    end
  endevent
  event 3 0x00AD
    end
  endevent
  event 3 0x00AE
    end
  endevent
  event 8 0x0005
    ssGobjSetDisableNever 0x00B7 #0
    ssGobjSetDisableNever 0x00FE #0
    ssGobjSetDisableNever 0x00B8 #0
    ssGobjSetDisableNever 0x0100 #0
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssVarIsEqual 0x0007 0x0000 /and
    then
      ssNpcBeating 0x00B8
      ssVarSetRandom #8 0x0026
      ssTimerSet #0 0x0026
    endif
    if
      cond ssVarIsEqual 0x0009 0x0000
      cond ssVarIsEqual 0x0007 0x0000
    then
      ssVarSetRandom #8 0x0035
      ssTimerSet #0 0x0032
    endif
    end
  endevent
  event 25 0x00B8
    ssVarSet #7 0x0063
    end
  endevent
  event 3 0x00C4
    ssVarSet #10 0x0001
    ssVarSet #11 0x0000
    end
  endevent
  event 3 0x0004
    ssVarSet #10 0x0000
    ssVarSet #11 0x0001
    end
  endevent
  event 3 0x0078
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssNpcEnable 0x00FE
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssNpcEnable 0x0100
    endif
    end
  endevent
  event 3 0x0076
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0079
    if
      cond ssVarIsEqual 0x0004 0x0000
    then
      ssNpcEnable 0x00FE
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
    then
      ssNpcEnable 0x0100
    endif
    end
  endevent
  event 3 0x0077
    ssNpcDisable 0x8200
    end
  endevent
  event 3 0x0073
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssNpcEnable 0x8202
      ssVarSet #9 0x0001
    endif
    end
  endevent
  event 3 0x0071
    ssNpcDisable 0x8202
    ssVarSet #9 0x0000
    end
  endevent
  event 3 0x0074
    if
      cond ssVarIsEqual 0x000C 0x0001
    then
      ssNpcEnable 0x8202
      ssVarSet #9 0x0001
    endif
    end
  endevent
  event 3 0x0072
    ssNpcDisable 0x8202
    ssVarSet #9 0x0000
    end
  endevent
  event 3 0x0039
    if
      cond ssNpcIsDown 0x00B8
      cond ssNpcIsDown 0x00FE /not,and
    then
      ssBoxDisable #57
      ssGobjEnable 0x0093
    endif
    end
  endevent
  event 33 0x0093
    ssBoxEnable 0x00AD
    ssBoxEnable 0x00AE
    ssDo #0
    ssNpcSetFireMode 0x00B7 #1
    ssGabeTeleport 0x00FF #30
    ssNpcCrouch 0x00FE #0
    ssGobjLookAt 0x00FE 0x00EA
    ssTimerSet #3 0x0016
    end
  endevent
  event 8 0x0003
    ssNpcRun 0x00FE #1
    ssNpcDestinationPoint 0x00FE #11
    end
  endevent
  event 34 0x0093
    ssXAStop #0
    ssNpcSetFireMode 0x00B7 #0
    ssVarInc #13
    ssNpcDisable 0x00FE
    ssVarSet #4 0x0063
    ssGobjMessage 0x0102 #18
    end
  endevent
  event 3 0x003A
    if
      cond ssNpcIsDown 0x00B8
      cond ssNpcIsDown 0x0100 /not,and
    then
      ssBoxDisable #58
      ssGobjEnable 0x0095
    endif
    end
  endevent
  event 33 0x0095
    ssBoxEnable 0x00AD
    ssBoxEnable 0x00AE
    ssDo #0
    ssNpcSetFireMode 0x00B7 #1
    ssGabeTeleport 0x0101 #30
    ssNpcSurrender 0x0100 #0
    ssNpcCrouch 0x0100 #0
    ssGobjLookAt 0x0100 0x00EA
    ssTimerSet #4 0x0016
    end
  endevent
  event 8 0x0004
    ssNpcRun 0x0100 #1
    ssNpcDestinationPoint 0x0100 #12
    end
  endevent
  event 34 0x0095
    ssXAStop #0
    ssNpcSetFireMode 0x00B7 #0
    ssVarInc #13
    ssNpcDisable 0x0100
    ssVarSet #5 0x0063
    ssGobjMessage 0x0103 #18
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x000F 0x0000
    then
      ssXAPlay 0x0114
      subtitle_wait .words 0x7247 0x7A61 0x6569 0x6D20 0x6C69 0x656C 0x202C 0x6973 0x6E67 0x726F 0x2E65 0x5020 0x7265 0x6620 0x7661 0x726F 0x2C65 0x6120 0x7569 0x6974 0x6120 0x636E 0x6568 0x6920 0x6D20 0x6569 0x2069 0x6D61 0x6369 0x2E69 0x6800
    endif
    if
      cond ssVarIsEqual 0x000F 0x0001
    then
      ssXAPlay 0x0139
      subtitle_wait .words 0x6F4E 0x206E 0x6F70 0x7274 0x20F2 0x616D 0x2069 0x6972 0x6170 0x6167 0x6C72 0x2E61 0x4720 0x6172 0x697A 0x2065 0x6E69 0x6966 0x696E 0x6574 0x002E 0x216F
    endif
    ssVarInc #15
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000D 0x0002
      cond ssVarIsEqual 0x000E 0x0000 /and
    then
      ssVarSet #14 0x0063
      ssVarSet #16 0x0000
      ssGeneratorEnable #26
      ssGeneratorEnable #28
      ssGeneratorEnable #29
      ssGeneratorEnable #30
      ssGeneratorEnable #33
      ssCmd00 #11
      ssXAPlay 0x0233
      ssCmd1E #1 0x0001
      ssScriptDisable #11
    endif
    end
  endevent
  tail 0x0005
  leftover 0x000A8400
endscript

script JUNGLEHUTS
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 1 0x0000
    ssBoxDisable #88
    ssBoxDisable #89
    ssBoxDisable #98
    ssBoxDisable #104
    ssNpcCrouch 0x00B1 #1
    ssNpcCrouch 0x00B5 #1
    if
      cond ssHARD 0x0000
    then
      ssNpcSetHeadShot 0x00B5 #1
    endif
    end
  endevent
  event 3 0x0058
    ssNpcEnable 0x00B0
    end
  endevent
  event 3 0x0055
    ssNpcDisable 0x00B0
    end
  endevent
  event 3 0x0059
    ssNpcEnable 0x00B0
    end
  endevent
  event 3 0x0056
    ssNpcDisable 0x00B0
    end
  endevent
  event 3 0x005A
    ssNpcEnable 0x00B0
    end
  endevent
  event 3 0x0057
    ssNpcDisable 0x00B0
    end
  endevent
  event 3 0x0054
    ssNpcEnable 0x00B0
    ssBoxDisable #84
    ssBoxEnable #88
    ssBoxEnable #89
    end
  endevent
  event 3 0x005E
    ssNpcEnable 0x00B1
    end
  endevent
  event 3 0x005C
    ssNpcDisable 0x00B1
    end
  endevent
  event 3 0x005F
    ssNpcEnable 0x00B1
    end
  endevent
  event 3 0x005D
    ssNpcDisable 0x00B1
    end
  endevent
  event 3 0x005B
    ssNpcCrouch 0x00B1 #1
    ssNpcSetAwareness 0x00B1 #2
    ssNpcSetFireMode 0x00B1 #3
    ssGobjLookAt 0x00B1 0x00EA
    end
  endevent
  event 4 0x005B
    ssNpcSetAwareness 0x00B1 #2
    ssNpcSetFireMode 0x00B1 #0
    end
  endevent
  event 3 0x0062
    ssNpcEnable 0x00B2
    ssNpcEnable 0x00B3
    end
  endevent
  event 3 0x0060
    ssNpcDisable 0x00B2
    ssNpcDisable 0x00B3
    end
  endevent
  event 3 0x0063
    ssNpcEnable 0x00B2
    ssNpcEnable 0x00B3
    end
  endevent
  event 3 0x0061
    ssNpcDisable 0x00B2
    ssNpcDisable 0x00B3
    end
  endevent
  event 3 0x0064
    ssNpcEnable 0x00B2
    ssNpcDestinationPoint 0x00B2 #7
    ssBoxDisable #100
    end
  endevent
  event 3 0x0065
    ssBoxEnable #98
    ssNpcEnable 0x00B3
    ssBoxDisable #101
    end
  endevent
  event 9 0x00B2
    ssNpcMoveNormal 0x00B2
    ssNpcCrouch 0x00B2 #1
    end
  endevent
  event 3 0x0068
    ssNpcEnable 0x00B4
    end
  endevent
  event 3 0x0067
    ssNpcDisable 0x00B4
    end
  endevent
  event 3 0x0066
    ssBoxDisable #102
    ssBoxEnable #104
    ssNpcEnable 0x00B4
    end
  endevent
  event 3 0x006A
    ssNpcEnable 0x00B5
    end
  endevent
  event 3 0x0069
    ssNpcDisable 0x00B5
    end
  endevent
  event 3 0x006C
    ssNpcEnable 0x00B6
    end
  endevent
  event 3 0x006B
    ssNpcDisable 0x00B6
    end
  endevent
  leftover 0x0069C305
endscript

script AFTERELLIS
  flags 0x01000701
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4149
  start event 7 +2
  event 1 0x0000
    ssVarSet 0x8006 #1
    ssBoxDisable #9
    ssBoxDisable #7
    ssBoxDisable #10
    ssBoxDisable #8
    ssBoxEnable #117
    ssGeneratorEnable #1
    ssGeneratorEnable #2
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
    ssScriptEnable #12
    ssScriptEnable #11
    ssGobjSetDisableNever 0x00A2 #0
    ssNpcDisable 0x00A2
    ssGabeTeleport #0 0x0010
    ssGobjSetDisableNever 0x00A3 #1
    ssNpcEnable 0x00A3
    ssNpcStop 0x00A3
    ssGobjEnable #48
    ssTimerSet #0 0x002C
    ssBoxEnable #61
    ssBoxEnable #60
    ssBoxDisable #62
    ssCmd08 #0 0x0002
    ssCmd08 #0 0x0001
    ssCmd08 #0 0x0003
    ssCmd08 #0 0x0004
    ssCmd08 #4 0x0000
    end
  endevent
  event 3 0x00BC
    ssBoxDisable 0x00BC
    end
  endevent
  event 8 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcForcePath 0x00A3 #2
      ssNpcRun 0x00A3 #1
      ssNpcSetAwareness 0x00A3 #2
      ssVarSet #0 0x0063
    endif
    end
  endevent
  event 3 0x003D
    ssBoxDisable #61
    ssXARadio 0x00C1 #0
    end
  endevent
  event 3 0x003C
    ssGobjDamage 0x00A3 0x03E8
    ssGobjDamage 0x00A3 0x03E8
    end
  endevent
  event 3 0x0042
    ssBoxDisable #66
    ssGobjDamage 0x00A3 0x03E8
    ssGobjDamage 0x00A3 0x03E8
    end
  endevent
  event 3 0x0043
    ssBoxDisable #67
    ssGobjDamage 0x00A3 0x03E8
    ssGobjDamage 0x00A3 0x03E8
    end
  endevent
  event 3 0x0044
    ssBoxDisable #68
    ssGobjDamage 0x00A3 0x03E8
    ssGobjDamage 0x00A3 0x03E8
    end
  endevent
  event 9 0x00A3
    if
      cond ssDATAIsEqual 0x0002
      cond ssNpcIsAlive 0x0030 /and
    then
      ssXAPlayGobjLow 0x0193 0x00A3
      ssNpcStop 0x00A3
      ssNpcCrouch 0x00A3 #1
      ssNpcFakeSetFireMode #48 0x0003
      ssNpcFakeSetTarget #48 0x00EA
      ssNpcSetHeadShot 0x00A3 #1
    endif
    if
      cond ssDATAIsEqual 0x0002
      cond ssNpcIsDead 0x0030 /and
    then
      if
        cond ssVarIsEqual 0x0002 0x0000
      then
        ssVarSet #2 0x0063
        ssNpcRun 0x00A3 #1
        ssNpcCrouch 0x00A3 #0
        ssNpcForcePath 0x00A3 #3
      endif
    endif
    if
      cond ssDATAIsEqual 0x0003
      cond ssGabeIsNear 0x00A3 0x001E /and
    then
      if
        cond ssVarIsEqual 0x0001 0x0000
      then
        ssVarSet #1 0x0063
        ssVarSet #3 0x0001
        ssNpcForcePath 0x00A3 #1
      endif
    endif
    if
      cond ssDATAIsEqual 0x0003
      cond ssGabeIsNear 0x00A3 0x001E /not,and
    then
      if
        cond ssVarIsEqual 0x0001 0x0000
      then
        ssVarSet #1 0x0063
        ssVarSet #3 0x0001
        ssNpcForcePath 0x00A3 #1
      endif
    endif
    if
      cond ssDATAIsEqual 0x0001
      cond ssGabeIsNear 0x00A3 0x003C /not,and
    then
      ssGobjSetDisableNever 0x00A3 #0
      ssNpcDisable 0x00A3
      ssCmd1E #1 0x0000
    endif
    end
  endevent
  event 3 0x0045
    ssBoxDisable #69
    ssGobjSetDisableNever 0x00A3 #0
    ssNpcDisable 0x00A3
    ssCmd1E #1 0x0000
    end
  endevent
  event 3 0x0046
    ssBoxDisable #70
    ssGobjSetDisableNever 0x00A3 #0
    ssNpcDisable 0x00A3
    ssCmd1E #1 0x0000
    end
  endevent
  event 40 0x0030
    ssBoxDisable #66
    ssBoxDisable #67
    ssBoxDisable #68
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssVarSet #2 0x0063
      ssNpcRun 0x00A3 #1
      ssNpcCrouch 0x00A3 #0
      ssNpcForcePath 0x00A3 #3
      ssBoxDisable #60
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssGabeIsNear 0x00A3 0x0064 /not,and
    then
      ssVarSet #3 0x0063
      ssGobjSetDisableNever 0x00A3 #0
      ssNpcDisable 0x00A3
      ssCmd1E #1 0x0000
    endif
    end
  endevent
  event 6 0x0005
    ssVarSet #5 THIS
    ssNpcRun 0x2005 #1
    ssNpcForcePath 0x2005 #8
    end
  endevent
  event 9 0x2005
    ssNpcCrouch 0x2005 #1
    ssNpcSetFireMode 0x2005 #3
    end
  endevent
  event 6 0x0006
    if
      cond ssNpcIsAlive 0x0030
    then
      ssVarSet #6 THIS
      ssNpcRun 0x2006 #1
      ssNpcForcePath 0x2006 #11
    endif
    end
  endevent
  event 9 0x2006
    ssNpcMoveNormal 0x2006
    end
  endevent
  leftover 0x00A31941
endscript

script BIGBIGMOVIE
  flags 0x0E090F01
  data 0x0028 0x00F2 0x00A9 0x0055 0x0056 0x0057 0x0128 0x0129 0x012A 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  start event 19 +24
  event 1 0x0000
    ssGobjShow 0x8603
    ssGobjEnable #8
    end
  endevent
  event 33 0x0008
    ssNpcSetFireMode 0x00A2 #1
    ssTimerSet #3 0x0028
    ssNpcSetVisibilityDistances #1 0x0001
    ssGobjSetActivationDist 0x8300
    ssGobjSetDisableNever 0x8300 #1
    ssNpcEnable 0x8300
    ssNpcSetAwareness 0x8300 #0
    ssNpcStop 0x8300
    ssNpcSurrender #40 0x0001
    ssNpcSetFireMode 0x00A9 #1
    ssGobjLookAt #40 0x00F2
    ssGabeTeleport 0x0098 #14
    ssBoxDisable #3
    ssGabeTeleport 0x0097 #14
    ssNpcTeleportToPoint 0x00A2 #12
    ssNpcCrouch 0x00A2 #1
    ssNpcRun 0x00A2 #1
    ssGobjLookAt 0x00A2 0x00EA
    ssTimerSet #1 0x0064
    end
  endevent
  event 8 0x0003
    ssXAPlay 0x0137
    end
  endevent
  event 9 0x002B
    ssNpcStop #43
    ssNpcCrouch #43 0x0001
    end
  endevent
  event 8 0x0001
    ssNpcTeleportToPoint 0x00A2 #13
    ssNpcStop 0x00A2
    ssNpcDisable 0x00A2
    ssGabeTeleport 0x00F9 #16
    ssVarSet 0x800C #1
    ssTimerSet #4 0x0001
    ssTimerSet #2 0x000F
    end
  endevent
  event 8 0x0002
    ssXAPlay #32
    end
  endevent
  event 8 0x0004
    ssNpcDestinationPoint 0x00F2 #1
    ssTimerSet #5 0x001D
    end
  endevent
  event 8 0x0005
    ssTimerSet #6 0x0042
    end
  endevent
  event 8 0x0006
    ssNpcForcePath 0x00A9 #2
    ssTimerSet #7 0x0014
    end
  endevent
  event 8 0x0007
    ssNpcSetTarget 0x00A9 #40
    ssNpcSetHeadShot 0x00A9 #1
    end
  endevent
  event 40 0x0028
    ssNpcChangeWeapon 0x00A9 #0
    ssNpcSetAwareness 0x00A9 #0
    end
  endevent
  event 9 0x00A9
    ssNpcSetTargetHitProbability 0x00A9 #3
    ssNpcStop 0x00A9
    end
  endevent
  event 9 0x00F2
    ssNpcStop 0x00F2
    end
  endevent
  event 5 0x0020
    ssNpcSetAwareness 0x00A9 #2
    ssNpcSetFireMode 0x00A9 #3
    end
  endevent
  event 34 0x0008
    ssGobjSetDisableNever 0x8300 #0
    ssNpcDisable 0x8300
    ssNpcEnable 0x00A2
    ssTimerSet #3 0x0000
    ssTimerSet #2 0x0000
    ssNpcSetVisibilityDistances #0 0x0000
    ssVarSet 0x800C #3
    ssXAStop #0
    ssNpcCrouch 0x00A2 #0
    ssTimerSet #1 0x0000
    ssTimerSet #4 0x0000
    ssTimerSet #5 0x0000
    ssTimerSet #7 0x0000
    ssGobjSetActivationDist 0x8300
    ssGabeTeleport 0x0099 #14
    ssTimerSet #8 0x0005
    end
  endevent
  event 8 0x0008
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #13 0x0063
      ssNpcForcePath 0x00A2 #14
    endif
    end
  endevent
  event 3 0x0002
    ssVarSet #9 0x0001
    end
  endevent
  event 4 0x0002
    ssVarSet #9 0x0000
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x000A 0x0001
      cond ssVarIsEqual 0x0009 0x0001 /and
      cond ssVarIsEqual 0x000B 0x0000 /and
    then
      if
        cond ssVarIsEqual 0x000C 0x0000
      then
        ssVarSet #12 0x0063
        ssTimerSet #0 0x0000
        ssVarSet #11 0x0063
        ssNpcForcePath 0x00A2 #15
      endif
    endif
    end
  endevent
  event 9 0x00A2
    if
      cond ssDATAIsEqual 0x000E
      cond ssVarIsEqual 0x0009 0x0000 /and
    then
      ssVarSet #10 0x0001
      ssNpcStop 0x00A2
      ssTimerSet #0 0x0226
      if
        cond ssGabeIsNear 0x00A2 0x0028 /not
      then
        ssXARadio 0x00E3 #0
      endif
    endif
    if
      cond ssDATAIsEqual 0x000E
      cond ssVarIsEqual 0x0009 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x000C 0x0000
      then
        ssVarSet #12 0x0063
        ssNpcForcePath 0x00A2 #15
      endif
    endif
    if
      cond ssDATAIsEqual 0x000C
    then
      ssNpcStop 0x00A2
    endif
    if
      cond ssDATAIsEqual 0x000F
    then
      ssGobjEnable #18
    endif
    end
  endevent
  event 8 0x0000
    ssCmd08 #2 0x0000
    end
  endevent
  event 33 0x0012
    ssTimerSet #0 0x0000
    ssNpcSetAwareness #44 0x0000
    ssNpcSetAwareness 0x00A2 #0
    ssNpcSetVisibilityDistances #1 0x0001
    ssNpcActivateImmediate #44
    ssModelOp #4 0x002C
    ssNpcCrouch #44 0x0001
    ssNpcTeleportToPoint #44 0x0001
    ssNpcChangeWeapon #44 0x0000
    ssXAPlay #2
    ssTimerSet #9 0x00EB
    ssNpcTeleportToPoint 0x00A2 #15
    ssGabeTeleport #19 0x0010
    end
  endevent
  event 8 0x0009
    ssTimerSet #13 0x0079
    ssTimerSet #10 0x00D9
    end
  endevent
  event 8 0x000D
    ssNpcRadio 0x00A2 #1
    end
  endevent
  event 8 0x000A
    ssTimerSet #11 0x0096
    end
  endevent
  event 8 0x000B
    ssTimerSet #12 0x009F
    end
  endevent
  event 8 0x000C
    ssNpcCrouch #44 0x0000
    ssNpcRadio #44 0x0000
    ssNpcRadio 0x00A2 #0
    end
  endevent
  event 34 0x0012
    ssModelOp #5 0x002C
    ssNpcSetVisibilityDistances #0 0x0000
    ssTimerSet #12 0x0000
    ssTimerSet #13 0x0000
    ssTimerSet #9 0x0000
    ssTimerSet #10 0x0000
    ssTimerSet #11 0x0000
    ssXAStop #0
    ssBoxDisable #2
    ssNpcSetVisibilityDistances #0 0x0000
    ssScriptEnable #13
    ssVarSet 0x8003 #1
    ssBoxEnable 0x00B5
    ssScriptDisable #14
    end
  endevent
  tail 0x004D
  leftover 0x00000000
endscript

script LIAN
  flags 0x09031D01
  data 0x00AD 0x00AE 0x00AF 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0 0 0 0 0 0
  start event 21 +4
  event 1 0x0000
    ssNpcBlind 0x00A2 #1
    end
  endevent
  event 3 0x0052
    ssBoxDisable #82
    ssNpcEnable 0x00A2
    ssNpcSetTarget 0x00A2 #45
    ssNpcStop 0x00A2
    ssNpcCrouch 0x00A2 #1
    ssGobjSetDisableNever 0x00A2 #1
    end
  endevent
  event 40 0x00AC
    ssNpcSetTargetNormal 0x00A2
    ssNpcSetHeadShot 0x00A2 #0
    ssNpcSetFireMode 0x00A2 #0
    end
  endevent
  event 3 0x0051
    if
      cond ssVarIsEqual 0x001B 0x0000
    then
      ssVarSet #27 0x0063
      ssBoxDisable #81
      ssNpcMoveNormal 0x00A2
      ssNpcCrouch 0x00A2 #0
      ssNpcRun 0x00A2 #1
      ssNpcForcePath 0x00A2 #1
    endif
    end
  endevent
  event 3 0x0094
    if
      cond ssNpcIsDown 0x00A2 /not
    then
      ssBoxDisable 0x0094
      ssXAPlayGobjLow 0x0201 0x00A2
    endif
    end
  endevent
  event 3 0x003B
    ssVarSet #11 0x0001
    end
  endevent
  event 4 0x003B
    ssVarSet #11 0x0000
    end
  endevent
  event 9 0x00A2
    if
      cond ssDATAIsEqual 0x0001
    then
      ssDo #5
    endif
    if
      cond ssDATAIsEqual 0x0002
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0003
    then
      ssNpcStop 0x00A2
    endif
    if
      cond ssDATAIsEqual 0x0005
      cond ssNpcIsDown 0x00B9 /not,and
    then
      ssDo #6
    endif
    if
      cond ssDATAIsEqual 0x0005
      cond ssNpcIsDown 0x00B9 /and
    then
      if
        cond ssVarIsEqual 0x0015 0x0000
      then
        ssVarSet #21 0x0063
        ssNpcForcePath 0x00A2 #7
      endif
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcStop 0x00A2
      ssNpcCrouch 0x00A2 #1
      ssNpcSetTarget 0x00A2 0x00B9
      ssNpcSetHeadShot 0x00A2 #1
      ssTimerSet #4 0x0015
    endif
    if
      cond ssDATAIsEqual 0x0007
    then
      ssNpcStop 0x00A2
      ssTimerSet #3 0x001E
    endif
    if
      cond ssDATAIsEqual 0x0021
    then
      ssDo #2
    endif
    if
      cond ssDATAIsEqual 0x0029
    then
      ssDo #3
    endif
    if
      cond ssDATAIsEqual 0x001B
    then
      ssNpcStop 0x00A2
      ssTimerSet #5 0x001D
    endif
    if
      cond ssDATAIsEqual 0x000A
    then
      ssDo #4
    endif
    if
      cond ssDATAIsEqual 0x000C
      cond ssVarIsEqual 0x8000 0x0000 /and
    then
      ssVarSet 0x8001 #1
      ssBoxDisable #3
      ssVarSet 0x8000 0x0063
      ssNpcStop 0x00A2
      ssScriptEnable #14
    endif
    end
  endevent
  event 3 0x0053
    if
      cond ssNpcIsDead 0x8300 /not,all
    then
      ssBoxDisable #83
      ssGobjDamage 0x00A2 0x03E8
      ssGobjDamage 0x00A2 0x03E8
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssBoxIsInUse 0x00BE
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssNpcIsDown 0x00B9 /and
    then
      ssVarSetInfo #18 0x0000
      if
        cond ssWeaponIsEqual 0x0012 0x001F
      then
        ssVarSet #6 0x0063
        ssDo #1
      endif
    endif
    if
      cond ssBoxIsInUse 0x00BF
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssNpcIsDown 0x00B9 /and
    then
      ssVarSet #6 0x0063
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x0003 0x0003
      cond ssVarIsEqual 0x0004 0x0000 /and
    then
      if
        cond ssVarIsEqual 0x0019 0x0000
      then
        ssVarSet #25 0x0063
        ssVarSet #4 0x0063
        ssVarSet #3 0x0063
        ssNpcForcePath 0x00A2 #5
      endif
    endif
    if
      cond ssVarIsEqual 0x0009 0x0001
      cond ssVarIsEqual 0x000A 0x0000 /and
      cond ssVarIsEqual 0x0008 0x0001 /and
    then
      if
        cond ssVarIsEqual 0x0013 0x0000
      then
        ssVarSet #19 0x0063
        ssVarSet #10 0x0063
        ssNpcForcePath 0x00A2 #12
      endif
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
      cond ssVarIsEqual 0x000C 0x0001 /and
    then
      ssVarSet #12 0x0063
      ssDo #0
    endif
    if
      cond ssVarIsEqual 0x000E 0x0001
      cond ssVarIsEqual 0x000D 0x0001 /and
    then
      ssDo #7
      ssVarSet #14 0x0063
    endif
    if
      cond ssVarIsEqual 0x000E 0x0001
      cond ssVarIsEqual 0x000D 0x0002 /and
    then
      ssDo #7
      ssVarSet #14 0x0063
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssNpcIsAlive 0x002E
    then
      ssGobjEnable 0x00CD
    endif
    if
      cond ssNpcIsAlive 0x002E /not
    then
      ssGobjEnable 0x00FC
    endif
    end
  endevent
  event 33 0x00CD
    ssGabeTeleport 0x00CF #9
    ssXAPlayGobjLow 0x0085 0x00A2
    end
  endevent
  event 34 0x00CD
    ssBoxDisable #53
    ssGobjEnable #46
    ssNpcFakeSetFireMode #46 0x0003
    ssNpcFakeSetTarget #46 0x00EA
    ssXAStop #0
    end
  endevent
  event 11 0x0006
    ssNpcSetFireMode 0x00A2 #1
    ssNpcStop 0x00A2
    ssNpcCrouch 0x00A2 #1
    if
      cond ssVarIsEqual 0x000D 0x0000
    then
      ssVarSet #14 0x0001
    endif
    if
      cond ssVarIsEqual 0x000D 0x0001
    then
      ssDo #7
    endif
    if
      cond ssVarIsEqual 0x000D 0x0002
    then
      ssDo #7
    endif
    end
  endevent
  event 11 0x0007
    ssTimerSet #2 0x0002
    end
  endevent
  event 8 0x0002
    if
      cond ssNpcIsDown 0x00B9 /not
    then
      if
        cond ssVarIsEqual 0x001A 0x0000
      then
        ssVarSet #26 0x0063
        ssNpcCrouch 0x00A2 #1
        ssNpcForcePath 0x00A2 #6
      endif
    endif
    end
  endevent
  event 11 0x0005
    if
      cond ssVarIsEqual 0x000B 0x0000
    then
      ssNpcStop 0x00A2
      ssVarSet #12 0x0001
    endif
    if
      cond ssVarIsEqual 0x000B 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssNpcIsDead 0x002D /not
      cond ssVarIsEqual 0x000F 0x0000 /and
    then
      ssGobjEnable #4
      ssGobjEnable #45
      ssTimerSet #8 0x0034
      ssNpcFakeSetFireMode #45 0x0003
      ssNpcFakeSetTarget #45 0x00A2
      ssNpcFakeSetMissFire #45 0x0001
      ssNpcSetCoverFire 0x00A2 #0
      ssNpcChangeWeapon 0x00A2 #31
      ssVarInc #15
    endif
    if
      cond ssNpcIsDead 0x002D
    then
      ssGobjSetDisableNever 0x00AC #0
      ssGobjSetActivationDist 0x00AC
      ssNpcEnable 0x8300
      ssNpcFakeSetFireMode #45 0x0000
      ssXAStop #0
    endif
    end
  endevent
  event 33 0x0004
    ssXAPlay #118
    ssNpcForcePath 0x00A2 #2
    ssGobjLookAt 0x00A2 #45
    ssGabeTeleport #11 0x0005
    ssTimerSet #6 0x002D
    end
  endevent
  event 8 0x0008
    ssNpcFakeSetFireMode #45 0x0001
    end
  endevent
  event 8 0x0006
    ssTimerSet #0 0x0050
    end
  endevent
  event 8 0x0000
    ssNpcThrowGrenade 0x00A2 #16
    ssVarSet 0x8008 #1
    ssVarSet #16 0x0001
    end
  endevent
  event 34 0x0004
    ssXAStop #0
    ssNpcSetTargetNormal 0x00A2
    ssNpcBlind 0x00A2 #0
    ssTimerSet #6 0x0000
    ssTimerSet #0 0x0000
    ssNpcEnable 0x8300
    ssNpcFakeSetFireMode #45 0x0000
    ssXAStop #0
    if
      cond ssVarIsEqual 0x0010 0x0001
    then
    endif
    if
      cond ssNpcIsAlive 0x002D
      cond ssVarIsEqual 0x0010 0x0000 /and
    then
      ssGobjDamage #45 0x03E8
      ssGobjDamage 0x009A 0x03E8
      ssGobjDamage #45 0x03E8
      ssGobjDamage 0x009A 0x03E8
    endif
    end
  endevent
  event 11 0x0004
    if
      cond ssVarIsEqual 0x0008 0x0000
    then
      ssNpcStop 0x00A2
      ssGobjLookAt 0x00A2 0x00EA
      ssVarSet #9 0x0001
    endif
    if
      cond ssVarIsEqual 0x0008 0x0001
    then
      if
        cond ssVarIsEqual 0x0013 0x0000
      then
        ssVarSet #19 0x0063
        ssNpcForcePath 0x00A2 #12
      endif
    endif
    end
  endevent
  event 3 0x003E
    ssVarSet #8 0x0001
    end
  endevent
  event 4 0x003E
    ssVarSet #8 0x0000
    end
  endevent
  event 8 0x0005
    if
      cond ssVarIsEqual 0x001C 0x0000
    then
      ssVarSet #28 0x0063
      ssNpcForcePath 0x00A2 #10
    endif
    end
  endevent
  event 8 0x0003
    if
      cond ssVarIsEqual 0x0017 0x0000
    then
      ssVarSet #23 0x0063
      ssNpcCrouch 0x00A2 #0
      ssNpcRun 0x00A2 #1
      ssNpcForcePath 0x00A2 #33
    endif
    end
  endevent
  event 8 0x0004
    ssNpcSetFireMode 0x00A2 #3
    end
  endevent
  event 3 0x006D
    ssBoxDisable #109
    ssNpcSetHeadShot 0x00B9 #1
    ssNpcSetTarget 0x00B9 0x00EA
    ssNpcSetFireMode 0x00B9 #3
    ssNpcSetTargetHitProbability 0x00B9 #3
    end
  endevent
  event 25 0x00B9
    ssXAStop #0
    end
  endevent
  event 40 0x00B9
    if
      cond ssNpcIsDead 0x8300 /not,all
    then
      ssGobjDamage 0x00A2 0x03E8
      ssGobjDamage 0x00A2 0x03E8
    endif
    if
      cond ssNpcIsDead 0x8300 /all
    then
      if
        cond ssVarIsEqual 0x0015 0x0000
      then
        ssVarSet #21 0x0063
        ssXAStop #0
        ssNpcCrouch 0x00A2 #0
        ssNpcRun 0x00A2 #1
        ssNpcSetTargetNormal 0x00A2
        ssNpcSetFireMode 0x00A2 #0
        ssNpcSetTargetNormal 0x00A2
        ssNpcForcePath 0x00A2 #7
      endif
    endif
    end
  endevent
  event 13 0x002D
    if
      cond ssVarIsEqual 0x0018 0x0000
    then
      ssVarSet #24 0x0063
      ssGobjSetDisableNever 0x8300 #1
      ssNpcSetAwareness 0x8300 #2
      ssNpcRun 0x8300 #1
      ssNpcForcePath 0x00AD #2
      ssNpcForcePath 0x00AE #3
      ssNpcForcePath 0x00AF #3
      ssTimerSet #1 0x0014
      ssNpcChangeWeapon 0x00A2 #9
      ssNpcForcePath 0x00A2 #3
      ssNpcCrouch 0x00A2 #0
      ssNpcRun 0x00A2 #1
      ssCheckpoint #0
    endif
    end
  endevent
  event 8 0x0001
    ssGobjSetDisableNever 0x8300 #0
    end
  endevent
  event 9 0x00AD
    ssNpcMoveNormal 0x00AD
    end
  endevent
  event 9 0x00AE
    ssNpcMoveNormal 0x00AE
    end
  endevent
  event 9 0x00AF
    ssNpcMoveNormal 0x00AF
    end
  endevent
  event 40 0x00AD
    ssVarInc #3
    end
  endevent
  event 40 0x00AE
    ssVarInc #3
    end
  endevent
  event 40 0x00AF
    ssVarInc #3
    end
  endevent
  event 3 0x0033
    ssBoxDisable #51
    ssGobjEnable #45
    ssNpcFakeSetFireMode #45 0x0003
    ssNpcFakeSetTarget #45 0x00EA
    end
  endevent
  event 3 0x0035
    if
      cond ssNpcIsDown 0x00B9 /not
    then
      ssBoxDisable #53
      ssGobjEnable #46
      ssNpcFakeSetFireMode #46 0x0003
      ssNpcFakeSetTarget #46 0x00EA
    endif
    end
  endevent
  event 3 0x0037
    ssBoxDisable #55
    ssGobjEnable #47
    ssNpcFakeSetFireMode #47 0x0003
    ssNpcFakeSetTarget #47 0x00EA
    end
  endevent
  event 13 0x002F
    if
      cond ssNpcIsAlive 0x002E
    then
    endif
    if
      cond ssNpcIsAlive 0x002E /not
    then
      if
        cond ssVarIsEqual 0x0014 0x0000
      then
        ssVarSet #20 0x0063
        ssNpcForcePath 0x00A2 #27
      endif
    endif
    ssBoxDisable #0
    ssNpcCrouch 0x00A2 #0
    ssNpcRun 0x00A2 #1
    end
  endevent
  event 13 0x002E
    if
      cond ssNpcIsAlive 0x002F
    then
      ssXAStop #0
      ssGobjEnable 0x00FC
    endif
    if
      cond ssNpcIsAlive 0x002F /not
    then
      if
        cond ssVarIsEqual 0x0014 0x0000
      then
        ssVarSet #20 0x0063
        ssNpcForcePath 0x00A2 #27
        ssCheckpoint #0
      endif
    endif
    end
  endevent
  event 33 0x00FC
    if
      cond ssVarIsEqual 0x0016 0x0000
    then
      ssVarSet #22 0x0063
      ssGabeTeleport 0x0141 #9
      ssNpcTeleportToPoint 0x00A2 #33
      ssNpcCrouch 0x00A2 #0
      ssNpcRun 0x00A2 #1
      ssXAPlay 0x0192
      ssNpcForcePath 0x00A2 #41
    endif
    end
  endevent
  event 34 0x00FC
    ssXAStop #0
    ssNpcTeleportToPoint 0x00A2 #41
    ssCheckpoint #0
    end
  endevent
  event 3 0x0000
    ssBoxDisable #0
    ssCmd1E #2 0x0000
    end
  endevent
  event 11 0x0002
    if
      cond ssNpcIsAlive 0x002E
      cond ssGabeIsNear 0x00A2 0x0033 /not,and
    then
      ssVarSet #17 0x0001
      ssNpcStop 0x00A2
      ssNpcCrouch 0x00A2 #1
    endif
    if
      cond ssNpcIsAlive 0x002E
      cond ssGabeIsNear 0x00A2 0x0032 /and
    then
      ssNpcStop 0x00A2
      ssNpcCrouch 0x00A2 #1
    endif
    end
  endevent
  event 11 0x0003
    if
      cond ssNpcIsAlive 0x002F
    then
      ssNpcStop 0x00A2
      ssNpcCrouch 0x00A2 #1
    endif
    end
  endevent
  event 3 0x0003
    ssBoxDisable #3
    ssVarSet 0x8000 0x0063
    ssVarSet 0x8001 #0
    ssScriptEnable #14
    end
  endevent
  event 3 0x00B0
    ssVarSet #13 0x0000
    end
  endevent
  event 3 0x00B1
    ssVarSet #13 0x0001
    end
  endevent
  event 3 0x00B2
    ssVarSet #13 0x0002
    end
  endevent
  leftover 0x0001000C
endscript

script CHECKPOINTS
  flags 0x00000101
  data 0x0000 0x0000
  start event 1
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      ssScriptEnable #10
      ssBoxDisable 0x00BC
      ssVarSet 0x8006 0x0063
    endif
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssNpcSetHitpoints #2 0x01F4
    endif
    end
  endevent
  event 13 0x0011
    if
      cond ssObjectiveIsCompleted 0x0002 /not
    then
      ssCmd08 #2 0x0002
    endif
    end
  endevent
  event 13 0x0002
    if
      cond ssObjectiveIsCompleted 0x0001 /not
    then
      ssVarSet #0 0x0063
      ssCmd08 #4 0x0001
      ssGeneratorEnable #0
      ssGeneratorEnable #64
      ssGeneratorEnable #65
      ssBoxDisable #65
      ssBoxEnable 0x00AC
    endif
    end
  endevent
  event 10 0x00A1
    ssGobjDamage #2 0x03E8
    ssBoxEnable 0x00AC
    end
  endevent
  event 10 0x0142
    ssCmd4B #0
    ssXAPlay 0x0138
    ssCmd08 #4 0x0002
    end
  endevent
  event 10 0x00F3
    ssCmd4B #0
    ssGobjHide 0x015A
    ssGobjShow 0x015C
    ssVarSet 0x8002 #1
    ssCmd08 #4 0x0004
    ssBoxDisable #122
    ssBoxDisable #123
    ssBoxDisable #124
    ssBoxDisable #125
    ssBoxDisable #126
    ssBoxDisable #127
    ssBoxDisable 0x0080
    ssBoxDisable 0x0081
    ssBoxDisable 0x0082
    ssBoxDisable 0x0083
    ssBoxDisable 0x0084
    ssBoxDisable 0x0085
    ssBoxDisable 0x0086
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssScriptEnable #6
    endif
    if
      cond ssVarIsEqual 0x8004 0x0002
    then
      ssScriptEnable #7
    endif
    if
      cond ssVarIsEqual 0x8004 0x0003
    then
      ssScriptEnable #8
    endif
    if
      cond ssVarIsEqual 0x8004 0x0004
    then
      ssScriptEnable #9
    endif
    end
  endevent
  event 3 0x0075
    ssBoxDisable #117
    ssGobjEnable #7
    end
  endevent
  event 40 0x00FE
    ssBoxDisable #57
    ssBoxDisable #58
    ssCmd08 #2 0x0005
    end
  endevent
  event 40 0x0100
    ssBoxDisable #57
    ssBoxDisable #58
    ssCmd08 #2 0x0005
    end
  endevent
  event 40 0x00A2
    ssXAStop #0
    ssCmd1E #2 0x0000
    end
  endevent
  event 40 0x00A3
    ssXAStop #0
    ssCmd1E #2 0x0000
    end
  endevent
  event 3 0x0009
    ssXARadio 0x00E3 #0
    ssBoxDisable #9
    end
  endevent
  event 3 0x0007
    ssBoxDisable #7
    ssCmd08 #2 0x0000
    end
  endevent
  event 3 0x000A
    ssBoxDisable #10
    end
  endevent
  event 3 0x0008
    ssBoxDisable #8
    ssCmd08 #2 0x0000
    end
  endevent
  event 13 0x002E
    ssVarSet 0x8009 #1
    end
  endevent
  event 13 0x002F
    ssVarSet 0x800A #1
    ssCheckpoint #0
    end
  endevent
  event 13 0x0030
    ssBoxDisable #61
    ssBoxDisable #60
    ssVarSet 0x800B #1
    ssCheckpoint #0
    end
  endevent
  event 3 0x00BD
    ssNpcFakeSetFireMode #46 0x0003
    ssNpcFakeSetTarget #46 0x00EA
    end
  endevent
  event 4 0x00BD
    ssNpcFakeSetFireMode #46 0x0000
    ssNpcFakeSetTargetNormal #46
    end
  endevent
  event 3 0x00C0
    ssNpcFakeSetFireMode #47 0x0003
    ssNpcFakeSetTarget #47 0x00EA
    end
  endevent
  event 4 0x00C0
    ssNpcFakeSetFireMode #47 0x0000
    ssNpcFakeSetTargetNormal #47
    end
  endevent
  leftover 0xFF003CAE
endscript

script ACTIVATION
  flags 0x00FF0201
  data 0x00AB 0x00AC
  start event 1 +23
  event 1 0x0000
    ssNpcEnable 0x8200
    ssGobjSetActivationDist 0x00AC
    end
  endevent
  event 25 0x00AB
    ssXAPlayGobjLow 0x01C1 0x00AB
    subtitle_wait "Guardia:\"Attenzione! Un intruso!\"" 18
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget 0x8200 0x00EA
    ssNpcRun 0x8200 #1
    end
  endevent
  event 25 0x00AC
    ssNpcSetAwareness 0x8200 #2
    ssNpcSetTarget 0x8200 0x00EA
    ssNpcRun 0x8200 #1
    end
  endevent
  event 40 0x00AB
    ssXAStop #0
    end
  endevent
  event 3 0x00B4
    ssGobjSetActivationDist 0x00AC
    if
      cond ssNpcIsDown 0x00AB /not
    then
      ssNpcEnable 0x00AB
    endif
    if
      cond ssNpcIsDown 0x00AC /not
    then
      ssNpcEnable 0x00AC
    endif
    if
      cond ssNpcIsDead 0x8200 /all
    then
      ssBoxDisable 0x00B3
      ssBoxDisable 0x00B4
    endif
    end
  endevent
  event 3 0x00B3
    ssNpcDisable 0x00AB
    ssNpcDisable 0x00AC
    end
  endevent
  event 3 0x006E
    ssNpcEnable 0x00B9
    end
  endevent
  event 4 0x006E
    ssNpcDisable 0x00B9
    end
  endevent
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0001
      cond ssObjectiveIsCompleted 0x0002 /and
      cond ssObjectiveIsCompleted 0x0003 /and
      cond ssObjectiveIsCompleted 0x0004 /and
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssVarSet 0x8007 #1
      ssBoxEnable 0x00C5
    endif
    end
  endevent
  event 3 0x00C5
    ssBoxDisable 0x00C5
    ssXARadio #45 0x0000
    end
  endevent
  tail 0x006E
  leftover 0x00B90700
endscript

script FAKEFIREBOXES
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssBoxDisable #11
    ssBoxDisable #12
    ssBoxDisable #13
    ssBoxDisable #14
    ssBoxDisable #15
    ssBoxDisable #16
    ssBoxDisable #17
    ssBoxDisable #18
    ssBoxDisable #19
    ssBoxDisable #20
    ssBoxDisable #21
    ssBoxDisable #22
    ssBoxDisable #23
    ssBoxDisable #24
    ssBoxDisable #25
    ssBoxDisable #26
    ssBoxDisable #27
    ssBoxDisable #28
    ssBoxDisable #29
    ssBoxDisable #30
    ssBoxDisable #31
    ssBoxDisable #32
    ssBoxDisable #33
    ssBoxDisable #34
    ssBoxDisable #35
    ssBoxDisable #36
    ssBoxDisable #37
    ssBoxDisable #41
    ssBoxDisable #42
    ssBoxDisable #43
    ssBoxDisable #44
    ssBoxDisable #45
    ssBoxDisable #46
    ssBoxDisable #47
    ssBoxDisable #48
    ssBoxDisable #49
    end
  endevent
  event 11 0x0000
    ssGobjDamage 0x00EA 0x03E8
    ssGobjDamage 0x00EA 0x03E8
    ssNpcSetOnFire 0x00EA
    end
  endevent
  event 3 0x000B
    ssDo #0
    end
  endevent
  event 3 0x000C
    ssDo #0
    end
  endevent
  event 3 0x000D
    ssDo #0
    end
  endevent
  event 3 0x000E
    ssDo #0
    end
  endevent
  event 3 0x000F
    ssDo #0
    end
  endevent
  event 3 0x0010
    ssDo #0
    end
  endevent
  event 3 0x0011
    ssDo #0
    end
  endevent
  event 3 0x0012
    ssDo #0
    end
  endevent
  event 3 0x0013
    ssDo #0
    end
  endevent
  event 3 0x0014
    ssDo #0
    end
  endevent
  event 3 0x0015
    ssDo #0
    end
  endevent
  event 3 0x0016
    ssDo #0
    end
  endevent
  event 3 0x0017
    ssDo #0
    end
  endevent
  event 3 0x0018
    ssDo #0
    end
  endevent
  event 3 0x0019
    ssDo #0
    end
  endevent
  event 3 0x001A
    ssDo #0
    end
  endevent
  event 3 0x001B
    ssDo #0
    end
  endevent
  event 3 0x001C
    ssDo #0
    end
  endevent
  event 3 0x001D
    ssDo #0
    end
  endevent
  event 3 0x001E
    ssDo #0
    end
  endevent
  event 3 0x001F
    ssDo #0
    end
  endevent
  event 3 0x0020
    ssDo #0
    end
  endevent
  event 3 0x0021
    ssDo #0
    end
  endevent
  event 3 0x0022
    ssDo #0
    end
  endevent
  event 3 0x0023
    ssDo #0
    end
  endevent
  event 3 0x0024
    ssDo #0
    end
  endevent
  event 3 0x0025
    ssDo #0
    end
  endevent
  event 3 0x0026
    ssDo #0
    end
  endevent
  event 3 0x0027
    ssDo #0
    end
  endevent
  event 3 0x0028
    ssDo #0
    end
  endevent
  event 3 0x0029
    ssDo #0
    end
  endevent
  event 3 0x002A
    ssDo #0
    end
  endevent
  event 3 0x002B
    ssDo #0
    end
  endevent
  event 3 0x002C
    ssDo #0
    end
  endevent
  event 3 0x002D
    ssDo #0
    end
  endevent
  event 3 0x002E
    ssDo #0
    end
  endevent
  event 3 0x002F
    ssDo #0
    end
  endevent
  event 3 0x0030
    ssDo #0
    end
  endevent
  event 3 0x0031
    ssDo #0
    end
  endevent
  leftover 0x00000000
endscript

script LEVELSTARTBUSINESS
  flags 0x01FF5B01
  data 0x004C 0x004D 0x004E 0x011F 0x0120 0x0121 0x0049 0x004A 0x004B 0x011C 0x011D 0x011E 0x004F 0x0050 0x0051 0x0122 0x0123 0x0124 0x0043 0x0044 0x0045 0x0116 0x0119 0x011B 0x0046 0x0047 0x0048 0x0117 0x0118 0x011A 0x0031 0x0032 0x0033 0x0104 0x0105 0x0106 0x0052 0x0053 0x0054 0x0125 0x0126 0x0127 0x0034 0x0035 0x0036 0x0107 0x0108 0x0109 0x0037 0x0038 0x0039 0x010A 0x010B 0x010C 0x0055 0x0056 0x0057 0x0128 0x0129 0x012A 0x003D 0x003E 0x003F 0x010D 0x010F 0x0111 0x003A 0x003B 0x003C 0x010E 0x0110 0x0112 0x0040 0x0041 0x0042 0x0113 0x0114 0x0115 0x00DD 0x00DE 0x00DF 0x00E0 0x00E1 0x00E2 0x00E3 0x00E4 0x00E5 0x00E6 0x00E7 0x00E8 0x00E9 0x0000
  timers 0
  timerpad 0x424F
  start 0xC54
  event 1 0x0000
    ssGobjHide 0x8600
    ssGobjHide 0x8606
    ssGobjHide 0x860C
    ssGobjHide 0x8612
    ssGobjHide 0x8618
    ssGobjHide 0x861E
    ssGobjHide 0x8624
    ssGobjHide 0x862A
    ssGobjHide 0x8630
    ssGobjHide 0x8636
    ssGobjHide 0x863C
    ssGobjHide 0x8642
    ssGobjHide 0x8648
    ssGobjHide 0x8D4E
    ssBoxDisable #117
    ssBoxDisable #60
    ssBoxDisable 0x0087
    ssBoxDisable 0x0088
    ssBoxDisable 0x0089
    ssBoxDisable 0x008A
    ssBoxDisable 0x008B
    ssBoxDisable 0x008C
    ssBoxDisable 0x008D
    ssBoxDisable 0x008E
    ssBoxDisable 0x008F
    ssBoxDisable 0x0090
    ssBoxDisable 0x0091
    ssBoxDisable 0x0092
    ssBoxDisable 0x0093
    ssBoxDisable #122
    ssBoxDisable #123
    ssBoxDisable #124
    ssBoxDisable #125
    ssBoxDisable #126
    ssBoxDisable #127
    ssBoxDisable 0x0080
    ssBoxDisable 0x0081
    ssBoxDisable 0x0082
    ssBoxDisable 0x0083
    ssBoxDisable 0x0084
    ssBoxDisable 0x0085
    ssBoxDisable 0x0086
    ssTimerSet #0 0x0064
    end
  endevent
  event 8 0x0000
    ssScriptDisable #19
    end
  endevent
  leftover 0x00000000
endscript

script INVULNERABLETURRETS
  flags 0x00FF0001
  start events +0
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8009 0x0000
    then
      ssNpcSetHitpoints #46 0x01F4
    endif
    if
      cond ssVarIsEqual 0x800A 0x0000
    then
      ssNpcSetHitpoints #47 0x01F4
    endif
    if
      cond ssVarIsEqual 0x800B 0x0000
    then
      ssNpcSetHitpoints #48 0x01F4
    endif
    if
      cond ssVarIsEqual 0x8009 0x0001
      cond ssVarIsEqual 0x800A 0x0001 /and
      cond ssVarIsEqual 0x800B 0x0001 /and
    then
      ssScriptDisable #20
    endif
    end
  endevent
  leftover 0x00000000
endscript

script CROUCHINGSNIPER
  flags 0x00000301
  data 0x0000 0x0000 0x0000 0x0000
  start event 0 +46
  event 1 0x0000
    ssNpcCrouch 0x00B5 #1
    ssNpcCrouch 0x00B9 #1
    ssNpcSetTexture 0x00A2 #9
    ssNpcSetTexture 0x00A3 #9
    ssNpcSetTexture 0x00FE #10
    ssNpcSetTexture 0x0100 #11
    ssNpcSetTexture #40 0x0002
    ssNpcSetTexture 0x00F2 #1
    ssNpcSetTexture 0x00AB #0
    ssNpcSetTexture 0x00AC #1
    ssNpcSetTexture 0x00AD #3
    ssNpcSetTexture 0x00AE #4
    ssNpcSetTexture 0x00AF #5
    ssNpcSetTexture 0x00B0 #6
    ssNpcSetTexture 0x00B1 #7
    ssNpcSetTexture 0x00B2 #8
    ssNpcSetTexture 0x00B3 #4
    ssNpcSetTexture 0x00B4 #0
    ssNpcSetTexture 0x00B5 #1
    ssNpcSetTexture 0x00B6 #3
    ssNpcSetTexture 0x00B7 #4
    ssNpcSetTexture 0x00B8 #5
    ssNpcSetTexture 0x00B9 #6
    end
  endevent
  event 16 0x0000
    ssNpcSetTexture 0x00A2 #9
    ssNpcSetTexture 0x00A3 #9
    ssNpcSetTexture 0x00FE #10
    ssNpcSetTexture 0x0100 #11
    ssNpcSetTexture #40 0x0002
    ssNpcSetTexture 0x00F2 #1
    ssNpcSetTexture 0x00AB #0
    ssNpcSetTexture 0x00AC #1
    ssNpcSetTexture 0x00AD #3
    ssNpcSetTexture 0x00AE #4
    ssNpcSetTexture 0x00AF #5
    ssNpcSetTexture 0x00B0 #6
    ssNpcSetTexture 0x00B1 #7
    ssNpcSetTexture 0x00B2 #8
    ssNpcSetTexture 0x00B3 #4
    ssNpcSetTexture 0x00B4 #0
    ssNpcSetTexture 0x00B5 #1
    ssNpcSetTexture 0x00B6 #3
    ssNpcSetTexture 0x00B7 #4
    ssNpcSetTexture 0x00B8 #5
    ssNpcSetTexture 0x00B9 #6
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0001
      cond ssGabeIsNear 0x2000 0x0064 /and
      cond ssNpcIsDown 0x2000 /not,and
      cond ssVarIsEqual 0x0001 0x0000 /and
    then
      ssNpcSetAwareness 0x2000 #2
      ssVarSet #1 0x0001
    endif
    end
  endevent
  event 6 0x0000
    ssVarSet #0 THIS
    ssVarSet #2 0x0001
    ssNpcSetAwareness THIS #2
    ssNpcSetTexture THIS #0
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #5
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
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0009
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x000A
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x000B
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x000C
    ssNpcSetTexture THIS #4
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x000D
    ssNpcSetTexture THIS #5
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
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #3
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
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0015
    ssNpcSetTexture THIS #4
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0016
    ssNpcSetTexture THIS #5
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
    ssNpcSetTexture THIS #8
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x001A
    ssNpcSetTexture THIS #4
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x001B
    ssNpcSetTexture THIS #0
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x001C
    ssNpcSetTexture THIS #1
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x001D
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x001E
    ssNpcSetTexture THIS #4
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x001F
    ssNpcSetTexture THIS #5
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0020
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0021
    ssNpcSetTexture THIS #7
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0022
    ssNpcSetTexture THIS #8
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0023
    ssNpcSetTexture THIS #3
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0024
    ssNpcSetTexture THIS #0
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0025
    ssNpcSetTexture THIS #1
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0026
    ssNpcSetTexture THIS #3
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0027
    ssNpcSetTexture THIS #4
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0028
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0029
    ssNpcSetTexture THIS #6
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x002A
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x002B
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x002C
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x002D
    ssNpcSetTexture THIS #0
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x002E
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x002F
    ssNpcSetTexture THIS #3
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0030
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0031
    ssNpcSetTexture THIS #5
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0032
    ssNpcSetTexture THIS #6
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0033
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0034
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0035
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0036
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0037
    ssNpcSetTexture THIS #1
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0038
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0039
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x003A
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x003B
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x003C
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x003D
    ssNpcSetTexture THIS #8
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x003E
    ssNpcSetTexture THIS #7
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x003F
    ssNpcSetTexture THIS #0
    ssNpcCrouch THIS #1
    end
  endevent
  event 6 0x0040
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0041
    ssNpcSetTexture THIS #3
    end
  endevent
  tail 0xFF00
  leftover 0x003AC605
endscript

script FIRSTTURRET
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcSetHitpoints 0x009A 0x0320
    ssNpcSetHitpoints #45 0x0320
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8008 0x0001
    then
      ssVarSet 0x8008 0x0063
      ssNpcSetHitpoints 0x009A 0x0064
      ssNpcSetHitpoints #45 0x0064
    endif
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable #5
    end
  endevent
  event 33 0x0005
    ssXARadio #36 0x0000
    end
  endevent
  event 34 0x0005
    ssXAStop #0
    ssNpcTeleportToPoint 0x00AB #7
    ssNpcMoveNormal 0x00AB
    ssScriptEnable #2
    ssScriptDisable #23
    end
  endevent
  leftover 0x00000000
endscript

script LEVEL
  flags 0x01001201
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x494C
  start 0x294
  event 1 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssGabeAddAmmo #21 0x0002
    ssBoxDisable 0x00AC
    ssBoxDisable 0x00C5
    ssScriptEnable #18
    ssScriptEnable #19
    ssScriptEnable #21
    ssScriptEnable #20
    ssScriptEnable #17
    ssScriptEnable #16
    ssScriptEnable #15
    ssScriptEnable #5
    ssScriptEnable #0
    ssGobjHide 0x015B
    ssGobjHide 0x015C
    ssNpcSetHitpoints #2 0x01F4
    ssNpcCASAction 0x00A2 0x005A
    ssNpcCASAction 0x00A3 0x005A
    ssNpcCASAction 0x00FE 0x005A
    ssNpcCASAction 0x0100 0x005A
    ssNpcCASAction 0x00A9 0x005A
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0010 0x0000
    then
      ssScriptEnable #23
      ssVarSet #16 0x0001
    endif
    end
  endevent
  event 16 0x0000
    ssNpcCASAction 0x00A2 0x005A
    ssNpcCASAction 0x00A3 0x005A
    ssNpcCASAction 0x00FE 0x005A
    ssNpcCASAction 0x0100 0x005A
    ssNpcCASAction 0x00A9 0x005A
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0001
    then
      ssScriptDisable #15
      ssVarSet #3 0x0063
    endif
    end
  endevent
  event 3 0x00AC
    ssBoxDisable 0x00AC
    ssGeneratorEnable #3
    end
  endevent
  event 3 0x00BB
    ssBoxDisable 0x00BB
    ssGeneratorEnable #14
    ssGeneratorEnable #15
    ssGeneratorEnable #16
    end
  endevent
  event 10 0x00CC
    ssCmd4B #0
    ssGobjHide 0x0159
    ssGobjShow 0x015B
    ssGabeAddAmmo #38 0x0001
    ssScriptDisable #5
    ssScriptEnable #4
    end
  endevent
  event 3 0x0070
    if
      cond ssVarIsEqual 0x0007 0x0000
      cond ssVarIsEqual 0x0011 0x0000 /and
    then
      ssVarSet #17 0x0001
      ssXARadio 0x00D2 #0
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssVarIsEqual 0x0011 0x0000 /and
    then
      ssVarSet #17 0x0063
      ssXARadio 0x00D2 #0
      ssBoxDisable #112
      ssCheckpoint #0
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssVarIsEqual 0x0011 0x0001 /and
    then
      ssVarSet #17 0x0063
      ssBoxDisable #112
      ssCheckpoint #0
    endif
    end
  endevent
  tail 0x004E
  leftover 0x00000000
endscript
