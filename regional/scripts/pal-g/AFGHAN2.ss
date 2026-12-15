; AFGHAN2.SS: 25 level scripts (format: docs/LEVEL_SCRIPTS.md)

script CHECKOBJECTIVES
  flags 0x00FF0001
  start events +0
  event 0 0x0000
    if
      cond ssObjectiveIsCompleted 0x0000
      cond ssObjectiveIsCompleted 0x0001 /and
      cond ssObjectiveIsCompleted 0x0004 /and
    then
      ssVarSet 0x8004 #1
      ssCmd08 #0 0x0005
      ssScriptDisable #0
    endif
    end
  endevent
  leftover 0x00000000
endscript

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
      ssModelOp #3 0x0063
      ssModelOp #1 0x0083
      ssVarSet #0 0x0001
      ssVarSet #1 0x0000
    endif
    if
      cond ssVarIsEqual 0x8005 0x0002
    then
      ssVarSet 0x8005 #0
      ssModelOp #3 0x0083
      ssModelOp #1 0x0063
      ssVarSet #1 0x0001
      ssVarSet #0 0x0000
    endif
    end
  endevent
  leftover 0x0005FE0F
endscript

script XAQUIPS
  flags 0x02003101
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0
  start 0x6B4
  event 25 0x8000
    ssDo #0
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
    then
      ssVarSetRandom #0 0x0003
      ssVarInc #0
      ssVarSet #2 0x0000
      ssDo #1
      ssVarSet #3 0x0063
    endif
    end
  endevent
  event 11 0x0001
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0001 /not,and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssXAPlayLow 0x01FB
      ssVarSet #1 0x2000
      ssVarSet #2 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0001
      cond ssVarIsEqual 0x0001 0x0001 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSetRandom #0 0x0003
      ssVarInc #0
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
      cond ssVarIsEqual 0x0001 0x0002 /not,and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssXAPlayLow 0x0230
      ssVarSet #1 0x2000
      ssVarSet #2 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0002
      cond ssVarIsEqual 0x0001 0x0002 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSetRandom #0 0x0003
      ssVarInc #0
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
      cond ssVarIsEqual 0x0001 0x0003 /not,and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssXAPlayLow 0x016F
      ssVarSet #1 0x2000
      ssVarSet #2 0x0001
    endif
    if
      cond ssVarIsEqual 0x0000 0x0003
      cond ssVarIsEqual 0x0001 0x0003 /and
      cond ssVarIsEqual 0x0002 0x0000 /and
    then
      ssVarSetRandom #0 0x0003
      ssVarInc #0
      ssDo #1
    endif
    ssTimerSet #0 0x0190
    end
  endevent
  event 8 0x0000
    ssVarSet #3 0x0000
    end
  endevent
  event 25 0x2004
    ssDo #0
    end
  endevent
  event 25 0x2015
    ssDo #0
    end
  endevent
  event 25 0x2026
    ssDo #0
    end
  endevent
  event 6 0x0000
    ssVarSet #5 THIS
    end
  endevent
  event 6 0x0001
    ssVarSet #6 THIS
    end
  endevent
  event 6 0x0002
    ssVarSet #7 THIS
    end
  endevent
  event 6 0x0003
    ssVarSet #8 THIS
    end
  endevent
  event 6 0x0004
    ssVarSet #9 THIS
    end
  endevent
  event 6 0x0005
    ssVarSet #10 THIS
    end
  endevent
  event 6 0x0006
    ssVarSet #11 THIS
    end
  endevent
  event 6 0x0007
    ssVarSet #12 THIS
    end
  endevent
  event 6 0x0008
    ssVarSet #13 THIS
    end
  endevent
  event 6 0x0009
    ssVarSet #14 THIS
    end
  endevent
  event 6 0x000A
    ssVarSet #15 THIS
    end
  endevent
  event 6 0x000B
    ssVarSet #16 THIS
    end
  endevent
  event 6 0x000C
    ssVarSet #17 THIS
    end
  endevent
  event 6 0x000D
    ssVarSet #18 THIS
    end
  endevent
  event 6 0x000E
    ssVarSet #19 THIS
    end
  endevent
  event 6 0x000F
    ssVarSet #20 THIS
    end
  endevent
  event 6 0x0010
    ssVarSet #22 THIS
    end
  endevent
  event 6 0x0011
    ssVarSet #23 THIS
    end
  endevent
  event 6 0x0012
    ssVarSet #24 THIS
    end
  endevent
  event 6 0x0013
    ssVarSet #25 THIS
    end
  endevent
  event 6 0x0014
    ssVarSet #26 THIS
    end
  endevent
  event 6 0x0015
    ssVarSet #27 THIS
    end
  endevent
  event 6 0x0016
    ssVarSet #28 THIS
    end
  endevent
  event 6 0x0017
    ssVarSet #28 THIS
    end
  endevent
  event 6 0x0018
    ssVarSet #29 THIS
    end
  endevent
  event 6 0x0019
    ssVarSet #30 THIS
    end
  endevent
  event 6 0x001A
    ssVarSet #31 THIS
    end
  endevent
  event 6 0x001B
    ssVarSet #32 THIS
    end
  endevent
  event 6 0x001C
    ssVarSet #33 THIS
    end
  endevent
  event 6 0x001D
    ssVarSet #34 THIS
    end
  endevent
  event 6 0x001E
    ssVarSet #35 THIS
    end
  endevent
  event 6 0x001F
    ssVarSet #36 THIS
    end
  endevent
  event 6 0x0020
    ssVarSet #37 THIS
    end
  endevent
  event 6 0x0021
    ssVarSet #39 THIS
    end
  endevent
  event 6 0x0022
    ssVarSet #40 THIS
    end
  endevent
  event 6 0x0023
    ssVarSet #41 THIS
    end
  endevent
  event 6 0x0024
    ssVarSet #42 THIS
    end
  endevent
  event 6 0x0025
    ssVarSet #43 THIS
    end
  endevent
  event 6 0x0026
    ssVarSet #44 THIS
    end
  endevent
  event 6 0x0027
    ssVarSet #45 THIS
    end
  endevent
  event 6 0x0028
    ssVarSet #46 THIS
    end
  endevent
  event 6 0x0029
    ssVarSet #47 THIS
    end
  endevent
  event 6 0x002A
    ssVarSet #48 THIS
    end
  endevent
  leftover 0x00000000
endscript

script DISABLECRAP
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorDeactivate #0
    ssGeneratorDeactivate #1
    ssGeneratorDeactivate #2
    ssGeneratorDeactivate #3
    ssGeneratorDeactivate #4
    ssGeneratorDeactivate #5
    ssGeneratorDeactivate #6
    ssGeneratorDeactivate #7
    ssGeneratorDeactivate #8
    ssGeneratorDeactivate #9
    ssGeneratorDeactivate #10
    ssGeneratorDeactivate #11
    ssGeneratorDeactivate #12
    ssGeneratorDeactivate #13
    ssGeneratorDeactivate #14
    ssGeneratorDeactivate #15
    ssGeneratorDeactivate #16
    ssGeneratorDeactivate #17
    ssGeneratorDeactivate #18
    ssGeneratorDeactivate #19
    ssGeneratorDeactivate #20
    ssGeneratorDeactivate #21
    ssGeneratorDeactivate #22
    ssGeneratorDeactivate #23
    ssGeneratorDeactivate #24
    ssGeneratorDeactivate #25
    ssGeneratorDeactivate #26
    ssGeneratorDeactivate #27
    ssGeneratorDeactivate #28
    ssGeneratorDeactivate #29
    ssGeneratorDeactivate #30
    ssGeneratorDeactivate #31
    ssGeneratorDeactivate #32
    ssGeneratorDeactivate #33
    ssGeneratorDeactivate #34
    ssGeneratorDeactivate #35
    ssGeneratorDeactivate #36
    ssGeneratorDeactivate #37
    ssGeneratorDeactivate #38
    ssGeneratorDeactivate #39
    ssGeneratorDeactivate #40
    ssGeneratorDeactivate #41
    ssGeneratorBegone #0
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
    ssGeneratorBegone #16
    ssGeneratorBegone #17
    ssGeneratorBegone #18
    ssGeneratorBegone #19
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
    ssGeneratorBegone #31
    ssGeneratorBegone #32
    ssGeneratorBegone #33
    ssGeneratorBegone #34
    ssGeneratorBegone #35
    ssGeneratorBegone #36
    ssGeneratorBegone #37
    ssGeneratorBegone #38
    ssGeneratorBegone #39
    ssGeneratorBegone #40
    ssGeneratorBegone #41
    ssScriptDisable #3
    end
  endevent
  leftover 0x00000000
endscript

script MISSIONPASSED
  flags 0x02FF0001
  timers 0 0
  start events +0
  event 1 0x0000
    ssTimerSet #0 0x0014
    end
  endevent
  event 8 0x0000
    ssXARadio 0x009F #0
    subtitle_wait .words 0x694C 0x6E61 0x223A 0x6546 0x6E69 0x6564 0x7320 0x6E69 0x2064 0x7265 0x656C 0x6964 0x7467 0x202E 0x614C 0x646E 0x7A65 0x6E6F 0x2065 0x7369 0x2074 0x6C6B 0x7261 0x2F22 0x3334 0x482F 0x6C65 0x6B69 0x706F 0x6574 0x2D72 0x6950 0x6F6C 0x3A74 0x2022 0x6542 0x6572 0x7469 0x6E65 0x4120 0x6675 0x616E 0x6D68 0x2065 0x6F76 0x2C72 0x6720 0x7475 0x2065 0x7241 0x6562 0x7469 0x222E 0x6C00
    end
  endevent
  event 5 0x009F
    ssTimerSet #1 0x001E
    end
  endevent
  event 8 0x0001
    ssGobjEnable #40
    end
  endevent
  tail 0x3A74
  leftover 0x65422022
endscript

script MISSIONFAILED
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssXARadio 0x00F6 #0
    subtitle_wait "Helikopter-Pilot:\"Wir brechen die Rettungsaktion ab. Unsere Treibstoffreserven sind aufgebraucht.\""
    end
  endevent
  event 5 0x00F6
    ssCmd08 #2 0x0006
    end
  endevent
  leftover 0x00000000
endscript

script LASTLEG
  flags 0x04040901
  data 0x0063 0x0064 0x0065 0x0066 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start events +144
  event 1 0x0000
    ssVarSet 0x8003 #1
    ssDo #0
    end
  endevent
  event 16 0x0000
    ssDo #0
    end
  endevent
  event 11 0x0000
    ssLevelDisableNPCs #0
    ssLevelDisableGenerators #0
    ssXARadio #65 0x0000
    subtitle_wait "Helikopter-Pilot:\"Wir sehen nur vier feindliche Soldaten, die die Landezone patrouillieren./60/Sie m\xFCssen sie ausschalten, sonst kann ich nicht landen./60/Ich bleibe auf dieser H\xF6he, aber ich habe nur noch zwei Minuten Reserve-Treibstoff \xFCbrig.\"" 124
    ssScriptEnable #3
    ssBoxDisable #59
    end
  endevent
  event 5 0x0041
    ssVarSet 0x8006 #1
    ssCmd08 #0 0x0006
    ssGobjSetActivationDist 0x8400
    ssGobjSetDisableNever 0x8400 #1
    ssNpcEnable 0x8400
    ssNpcTeleportToPoint #99 0x0000
    ssNpcTeleportToPoint #100 0x0000
    ssNpcTeleportToPoint #101 0x0000
    ssNpcTeleportToPoint #102 0x0000
    ssNpcCrouch 0x8400 #1
    ssNpcSetTarget #99 0x002B
    ssNpcSetTarget #100 0x002D
    ssNpcSetTarget #101 0x002A
    ssNpcSetTarget #102 0x002C
    ssNpcSetHeadAimingTarget #99 0x002B
    ssNpcSetHeadAimingTarget #100 0x002D
    ssNpcSetHeadAimingTarget #101 0x002A
    ssNpcSetHeadAimingTarget #102 0x002C
    ssNpcRadarVisible #99 0x0001
    ssNpcRadarVisible #100 0x0001
    ssNpcRadarVisible #101 0x0001
    ssNpcRadarVisible #102 0x0001
    ssNpcSetAwareness 0x8400 #2
    ssNpcSetFireMode 0x8400 #3
    ssNpcSetTargetHitProbability 0x8400 #3
    ssTimerSet #2 0x02BC
    ssTimerSet #3 0x0578
    ssTimerSet #1 0x0898
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8400 /all
      cond ssVarIsEqual 0x0008 0x0000 /and
    then
      ssVarSet #8 0x0063
      ssCmd08 #4 0x0006
      ssScriptEnable #4
      ssScriptDisable #6
    endif
    if
      cond ssGabeIsNear 0x0063 0x0018
      cond ssVarIsEqual 0x0004 0x0000 /and
      cond ssBoxIsInUse 0x003C /and
    then
      ssVarSet #4 0x0001
      ssNpcChangeWeapon #99 0x0001
      ssNpcSetTarget #99 0x007C
      ssNpcSetHeadAimingTarget #99 0x007C
      ssNpcCrouch #99 0x0000
    endif
    if
      cond ssGabeIsNear 0x0063 0x0018 /not
      cond ssVarIsEqual 0x0004 0x0001 /and
    then
      ssVarSet #4 0x0000
      ssNpcChangeWeapon #99 0x0018
      ssNpcSetTarget #99 0x002B
      ssNpcSetHeadAimingTarget #99 0x002B
      ssNpcCrouch #99 0x0001
    endif
    if
      cond ssGabeIsNear 0x0064 0x0018
      cond ssVarIsEqual 0x0005 0x0000 /and
      cond ssBoxIsInUse 0x003D /and
    then
      ssVarSet #5 0x0001
      ssNpcChangeWeapon #100 0x0001
      ssNpcSetTarget #100 0x007C
      ssNpcSetHeadAimingTarget #100 0x007C
      ssNpcCrouch #100 0x0000
    endif
    if
      cond ssGabeIsNear 0x0064 0x0018 /not
      cond ssVarIsEqual 0x0005 0x0001 /and
    then
      ssVarSet #5 0x0000
      ssNpcChangeWeapon #100 0x0018
      ssNpcSetTarget #100 0x002D
      ssNpcSetHeadAimingTarget #100 0x002D
      ssNpcCrouch #100 0x0001
    endif
    if
      cond ssGabeIsNear 0x0065 0x0018
      cond ssVarIsEqual 0x0006 0x0000 /and
      cond ssBoxIsInUse 0x003E /and
    then
      ssVarSet #6 0x0001
      ssNpcChangeWeapon #101 0x0001
      ssNpcSetTarget #101 0x007C
      ssNpcSetHeadAimingTarget #101 0x007C
      ssNpcCrouch #101 0x0000
    endif
    if
      cond ssGabeIsNear 0x0065 0x0018 /not
      cond ssVarIsEqual 0x0006 0x0001 /and
    then
      ssVarSet #6 0x0000
      ssNpcChangeWeapon #101 0x0018
      ssNpcSetTarget #101 0x002A
      ssNpcSetHeadAimingTarget #101 0x002A
      ssNpcCrouch #101 0x0001
    endif
    if
      cond ssGabeIsNear 0x0066 0x0018
      cond ssVarIsEqual 0x0007 0x0000 /and
      cond ssBoxIsInUse 0x003F /and
    then
      ssVarSet #7 0x0001
      ssNpcChangeWeapon #102 0x0001
      ssNpcSetTarget #102 0x007C
      ssNpcSetHeadAimingTarget #102 0x007C
      ssNpcCrouch #102 0x0000
    endif
    if
      cond ssGabeIsNear 0x0066 0x0018 /not
      cond ssVarIsEqual 0x0007 0x0001 /and
    then
      ssVarSet #7 0x0000
      ssNpcChangeWeapon #102 0x0018
      ssNpcSetTarget #102 0x002C
      ssNpcSetHeadAimingTarget #102 0x002C
      ssNpcCrouch #102 0x0001
    endif
    end
  endevent
  event 8 0x0002
    ssXARadio 0x011C #0
    subtitle_wait .words 0x6548 0x696C 0x6F6B 0x7470 0x7265 0x502D 0x6C69 0x746F 0x223A 0x6957 0x2072 0x7473 0x6865 0x6E65 0x7520 0x746E 0x7265 0x7320 0x6863 0x6577 0x6572 0x206D 0x6542 0x6373 0x7568 0x7373 0x202C 0x6177 0x2073 0xF66B 0x6E6E 0x6E65 0x5320 0x6569 0x6420 0x6761 0x6765 0x6E65 0x7420 0x6E75 0x223F 0x8400
    end
  endevent
  event 8 0x0003
    ssXARadio 0x01A1 #0
    subtitle_wait .words 0x6548 0x696C 0x6F6B 0x7470 0x7265 0x502D 0x6C69 0x746F 0x223A 0x654C 0x7A74 0x6574 0x5720 0x7261 0x756E 0x676E 0x202E 0x6944 0x2065 0x7254 0x6965 0x7362 0x6F74 0x6666 0x6572 0x6573 0x7672 0x6E65 0x6520 0x7272 0x6965 0x6863 0x6E65 0x6420 0x6E65 0x6B20 0x6972 0x6974 0x6373 0x6568 0x206E 0x6542 0x6572 0x6369 0x2E68 0x0022 0x0005
    end
  endevent
  event 8 0x0001
    ssScriptEnable #5
    ssScriptDisable #6
    end
  endevent
  leftover 0x007C13E4
endscript

script FIRESTORM
  flags 0x01000201
  data 0x0000 0x0000
  timers 0
  timerpad 0x4D5F
  start event 0 +30
  event 3 0x0044
    if
      cond ssVarIsEqual 0x8004 0x0000
    then
      ssVarSet #0 0x0001
      ssXARadio 0x016D #0
      subtitle_wait "Helikopter-Pilot:\"Sie m\xFCssen zuerst Ihre Prim\xE4rziele erf\xFCllen.\"" 33
    endif
    if
      cond ssVarIsEqual 0x8004 0x0001
    then
      ssXARadio 0x0092 #0
      subtitle_wait .words 0x6548 0x696C 0x6F6B 0x7470 0x7265 0x502D 0x6C69 0x746F 0x223A 0x6548 0x696C 0x6F6B 0x7470 0x7265 0x6920 0x7473 0x7520 0x746E 0x7265 0x6577 0x7367 0x202C 0x6261 0x7265 0x5320 0x6569 0x6D20 0x73FC 0x6573 0x206E 0x6973 0x6863 0x7A20 0x6575 0x7372 0x2074 0x6D75 0x6420 0x6569 0x5220 0x6B61 0x7465 0x6E65 0x6577 0x6672 0x7265 0x6B20 0x6DFC 0x656D 0x6E72 0x7520 0x646E 0x6420 0x6569 0x4C20 0x6E61 0x6564 0x6F7A 0x656E 0x7320 0x6369 0x6568 0x6E72 0x222E 0x7500
      ssBoxDisable #68
      ssDo #0
    endif
    end
  endevent
  event 5 0x016D
    ssXAPlay 0x023C
    end
  endevent
  event 5 0x0092
    ssXAPlay 0x0238
    end
  endevent
  event 3 0x003B
    if
      cond ssVarIsEqual 0x0000 0x0002
    then
      ssVarSet #0 0x0063
      ssDo #0
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8004 0x0001
      cond ssVarIsEqual 0x0000 0x0001 /and
    then
      ssVarSet #0 0x0002
    endif
    if
      cond ssBoxIsInUse 0x003B
      cond ssVarIsEqual 0x0000 0x0002 /and
    then
      ssVarSet #0 0x0063
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssVarSet #1 0x0063
      ssVarSet 0x8005 #2
      ssTimerSet #0 0x0028
    endif
    end
  endevent
  event 8 0x0000
    ssCmd08 #4 0x0005
    ssScriptEnable #6
    end
  endevent
  leftover 0x00630180
endscript

script FIREZONEPRE
  flags 0x00FF1001
  data 0x003C 0x003F 0x007E 0x0081 0x0082 0x009B 0x003D 0x0040 0x007F 0x0080 0x009C 0x009D 0x003B 0x009E 0x003E 0x009F
  start 0x250
  event 1 0x0000
    ssGobjHide 0x8600
    ssGobjHide 0x8606
    ssGobjHide 0x820C
    ssGobjHide 0x820E
    end
  endevent
  leftover 0x00000000
endscript

script FIREZONE
  flags 0x00FF1001
  data 0x003C 0x003F 0x007E 0x0081 0x0082 0x009B 0x003D 0x0040 0x007F 0x0080 0x009C 0x009D 0x003B 0x009E 0x003E 0x009F
  start 0x250
  event 1 0x0000
    if
      cond ssVarIsEqual 0x8001 0x0001
    then
      ssDo #0
    endif
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x8000 0x0000
    then
    endif
    if
      cond ssVarIsEqual 0x8000 0x0001
    then
      ssGobjShow 0x8600
    endif
    if
      cond ssVarIsEqual 0x8000 0x0002
    then
      ssGobjShow 0x8606
    endif
    if
      cond ssVarIsEqual 0x8000 0x0003
    then
      ssGobjShow 0x820C
    endif
    if
      cond ssVarIsEqual 0x8000 0x0004
    then
      ssGobjShow 0x820E
    endif
    end
  endevent
  event 3 0x0033
    ssGobjShow 0x8600
    end
  endevent
  event 3 0x0032
    ssGobjHide 0x8600
    end
  endevent
  event 3 0x0035
    ssGobjShow 0x8606
    end
  endevent
  event 3 0x0034
    ssGobjHide 0x8606
    end
  endevent
  event 3 0x0037
    ssGobjShow 0x820C
    end
  endevent
  event 3 0x0036
    ssGobjHide 0x820C
    end
  endevent
  event 3 0x0039
    ssGobjShow 0x820E
    end
  endevent
  event 3 0x0038
    ssGobjHide 0x820E
    end
  endevent
  event 3 0x002E
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  event 3 0x002F
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  event 3 0x0030
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  event 3 0x0031
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  leftover 0x0000264A
endscript

script UNDERGROUND
  flags 0x00050601
  data 0x0096 0x0097 0x0098 0x0099 0x009A 0x0000
  start event 6 +6
  event 1 0x0000
    ssNpcDisable 0x8500
    ssXAPlayLow 0x016E
    if
      cond ssVarIsEqual 0x8002 0x0001
    then
      ssDo #0
    endif
    if
      cond ssVarIsEqual 0x8002 0x0002
    then
      ssDo #1
    endif
    if
      cond ssVarIsEqual 0x8002 0x0003
    then
      ssDo #2
    endif
    if
      cond ssVarIsEqual 0x8002 0x0004
    then
      ssDo #2
    endif
    end
  endevent
  event 11 0x0000
    ssNpcEnable 0x0096
    ssNpcEnable 0x009A
    ssNpcRun 0x0096 #1
    ssNpcRun 0x009A #1
    end
  endevent
  event 11 0x0001
    ssNpcEnable 0x0098
    ssNpcEnable 0x0099
    ssNpcRun 0x0098 #1
    ssNpcRun 0x0099 #1
    end
  endevent
  event 11 0x0002
    ssNpcEnable 0x0097
    ssNpcEnable 0x009A
    ssNpcRun 0x0097 #1
    ssNpcRun 0x009A #1
    end
  endevent
  event 14 0x0096
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcIsDown 0x0096 /not,and
    then
      ssVarSet #5 0x0063
    endif
    end
  endevent
  event 14 0x0097
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcIsDown 0x0097 /not,and
    then
      ssVarSet #5 0x0063
    endif
    end
  endevent
  event 14 0x0098
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcIsDown 0x0098 /not,and
    then
      ssVarSet #5 0x0063
    endif
    end
  endevent
  event 14 0x0099
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcIsDown 0x0099 /not,and
    then
      ssVarSet #5 0x0063
    endif
    end
  endevent
  event 14 0x009A
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcIsDown 0x009A /not,and
    then
      ssVarSet #5 0x0063
    endif
    end
  endevent
  tail 0x2882
  leftover 0xCB0BFF00
endscript

script DISTRACTIONHELL
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGeneratorEnable #0
    ssGeneratorEnable #1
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
    ssGeneratorEnable #16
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
    end
  endevent
  leftover 0x00000000
endscript

script GROUNDTROOPS
  flags 0x01000601
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4444
  start event 8 +13
  event 1 0x0000
    ssNpcCrouch #3 0x0001
    ssNpcCrouch #8 0x0001
    end
  endevent
  event 25 0x0008
    if
      cond ssVarIsEqual 0x0000 0x0000
    then
      ssVarSet #0 0x0001
      ssNpcCrouch #8 0x0000
      ssNpcDestinationPoint #8 0x0002
      ssNpcSetTarget #8 0x007C
    endif
    end
  endevent
  event 9 0x0008
    if
      cond ssDATAIsEqual 0x0002
    then
      ssNpcSetFireMode #8 0x0000
      ssTimerSet #0 0x003C
    endif
    if
      cond ssDATAIsEqual 0x0005
      cond ssVarIsEqual 0x0002 0x0001 /and
    then
      ssDo #0
    endif
    if
      cond ssDATAIsEqual 0x0006
    then
      ssNpcCrouch #8 0x0000
      ssNpcMoveNormal #8
    endif
    if
      cond ssDATAIsEqual 0x0008
    then
      ssNpcMoveNormal #8
    endif
    end
  endevent
  event 8 0x0000
    ssNpcCrouch #8 0x0001
    ssNpcForcePath #8 0x0005
    end
  endevent
  event 3 0x0000
    ssVarSet #2 0x0001
    end
  endevent
  event 4 0x0000
    ssVarSet #2 0x0000
    end
  endevent
  event 3 0x0001
    ssVarSet #1 0x0001
    end
  endevent
  event 4 0x0001
    ssVarSet #1 0x0000
    end
  endevent
  event 11 0x0000
    if
      cond ssVarIsEqual 0x0002 0x0001
    then
      ssNpcCrouch #8 0x0000
      ssNpcRun #8 0x0001
      ssNpcForcePath #8 0x0008
    endif
    if
      cond ssVarIsEqual 0x0001 0x0001
    then
      ssNpcForcePath #8 0x0006
    endif
    if
      cond ssVarIsEqual 0x0002 0x0000
    then
      ssNpcCrouch #8 0x0000
      ssNpcMoveNormal #8
    endif
    if
      cond ssVarIsEqual 0x0001 0x0000
    then
      ssNpcCrouch #8 0x0000
      ssNpcMoveNormal #8
    endif
    end
  endevent
  event 3 0x0002
    ssBoxDisable #2
    ssNpcSetAwareness #0 0x0002
    ssNpcSetTarget #0 0x007C
    end
  endevent
  event 3 0x000C
    ssBoxDisable #12
    ssNpcSetAwareness #2 0x0002
    ssNpcSetTarget #2 0x007C
    ssNpcDestinationPoint #2 0x0003
    end
  endevent
  event 3 0x000E
    ssBoxDisable #14
    ssNpcSetAwareness #3 0x0002
    ssNpcSetTarget #3 0x007C
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
      cond ssNpcTargetIsLOS 0x0000 /and
    then
      ssVarSet #3 0x0001
      ssNpcSetFireMode #0 0x0003
    endif
    if
      cond ssVarIsEqual 0x0004 0x0000
      cond ssNpcTargetIsLOS 0x0002 /and
    then
      ssVarSet #4 0x0001
      ssNpcSetFireMode #2 0x0003
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcTargetIsLOS 0x0003 /and
    then
      ssVarSet #5 0x0001
      ssNpcSetFireMode #3 0x0003
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssNpcTargetIsLOS 0x0000 /not,and
    then
      ssVarSet #3 0x0000
      ssNpcSetFireMode #0 0x0000
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssNpcTargetIsLOS 0x0002 /not,and
    then
      ssVarSet #4 0x0000
      ssNpcSetFireMode #2 0x0000
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssNpcTargetIsLOS 0x0003 /not,and
    then
      ssVarSet #5 0x0000
      ssNpcSetFireMode #3 0x0000
    endif
    end
  endevent
  leftover 0x84000005
endscript

script SNIPERSCRIPT
  flags 0x00FF0601
  data 0x0083 0x0084 0x0085 0x0086 0x0087 0x0088
  start 0x100
  event 1 0x0000
    ssNpcSetTarget 0x8600 0x007C
    ssNpcCrouch 0x0083 #1
    ssNpcCrouch 0x0089 #1
    end
  endevent
  event 25 0x8600
    ssVarSet 0x8008 0x0063
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8600 /all
    then
      if
        cond ssVarIsEqual 0x8008 0x0000
      then
        ssCmd00 #12
        ssXAPlay 0x0239
      endif
      ssScriptDisable #13
    endif
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script ACTIVATION
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssLevelDisableGenerators #0
    ssLevelDisableNPCs #0
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssScriptDisable #14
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
    if
      cond ssNpcIsDown 0x0006
      cond ssNpcIsInViewCone 0x0006 /not,and
      cond ssNpcIsActive 0x0006 /and
    then
      ssNpcDisable #6
    endif
    if
      cond ssNpcIsDown 0x0007
      cond ssNpcIsInViewCone 0x0007 /not,and
      cond ssNpcIsActive 0x0007 /and
    then
      ssNpcDisable #7
    endif
    if
      cond ssNpcIsDown 0x0008
      cond ssNpcIsInViewCone 0x0008 /not,and
      cond ssNpcIsActive 0x0008 /and
    then
      ssNpcDisable #8
    endif
    if
      cond ssNpcIsDown 0x0096
      cond ssNpcIsInViewCone 0x0096 /not,and
      cond ssNpcIsActive 0x0096 /and
    then
      ssNpcDisable 0x0096
    endif
    if
      cond ssNpcIsDown 0x0097
      cond ssNpcIsInViewCone 0x0097 /not,and
      cond ssNpcIsActive 0x0097 /and
    then
      ssNpcDisable 0x0097
    endif
    if
      cond ssNpcIsDown 0x0098
      cond ssNpcIsInViewCone 0x0098 /not,and
      cond ssNpcIsActive 0x0098 /and
    then
      ssNpcDisable 0x0098
    endif
    if
      cond ssNpcIsDown 0x0099
      cond ssNpcIsInViewCone 0x0099 /not,and
      cond ssNpcIsActive 0x0099 /and
    then
      ssNpcDisable 0x0099
    endif
    if
      cond ssNpcIsDown 0x009A
      cond ssNpcIsInViewCone 0x009A /not,and
      cond ssNpcIsActive 0x009A /and
    then
      ssNpcDisable 0x009A
    endif
    end
  endevent
  event 3 0x0003
    if
      cond ssNpcIsDown 0x0000 /not
    then
      ssNpcEnable #0
    endif
    end
  endevent
  event 3 0x0003
    ssNpcDisable #0
    end
  endevent
  event 3 0x0009
    if
      cond ssNpcIsDown 0x0001 /not
    then
      ssNpcEnable #1
    endif
    end
  endevent
  event 3 0x0004
    ssNpcDisable #1
    end
  endevent
  event 3 0x0005
    ssNpcDisable #1
    end
  endevent
  event 3 0x0006
    ssNpcDisable #1
    end
  endevent
  event 3 0x000A
    if
      cond ssNpcIsDown 0x0001 /not
    then
      ssNpcEnable #1
    endif
    end
  endevent
  event 3 0x0007
    ssNpcDisable #1
    end
  endevent
  event 3 0x000B
    if
      cond ssNpcIsDown 0x0001 /not
    then
      ssNpcEnable #1
    endif
    end
  endevent
  event 3 0x0008
    ssNpcDisable #1
    end
  endevent
  event 3 0x000D
    if
      cond ssNpcIsDown 0x0002 /not
    then
      ssNpcEnable #2
    endif
    end
  endevent
  event 4 0x000D
    ssNpcDisable #2
    end
  endevent
  event 3 0x0011
    if
      cond ssNpcIsDown 0x0003 /not
    then
      ssNpcEnable #3
    endif
    end
  endevent
  event 3 0x000F
    ssNpcDisable #3
    end
  endevent
  event 3 0x0012
    if
      cond ssNpcIsDown 0x0003 /not
    then
      ssNpcEnable #3
    endif
    end
  endevent
  event 3 0x0010
    ssNpcDisable #3
    end
  endevent
  event 3 0x0016
    if
      cond ssNpcIsDown 0x0004 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #4
    endif
    end
  endevent
  event 3 0x0013
    ssNpcDisable #4
    end
  endevent
  event 3 0x0017
    if
      cond ssNpcIsDown 0x0004 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #4
    endif
    end
  endevent
  event 3 0x0014
    ssNpcDisable #4
    end
  endevent
  event 3 0x0015
    ssNpcDisable #4
    end
  endevent
  event 3 0x001B
    if
      cond ssNpcIsDown 0x0005 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #5
    endif
    end
  endevent
  event 3 0x0018
    ssNpcDisable #5
    end
  endevent
  event 3 0x001C
    if
      cond ssNpcIsDown 0x0005 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #5
    endif
    end
  endevent
  event 3 0x0019
    ssNpcDisable #5
    end
  endevent
  event 3 0x001D
    if
      cond ssNpcIsDown 0x0005 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #5
    endif
    end
  endevent
  event 3 0x001A
    ssNpcDisable #5
    end
  endevent
  event 3 0x0021
    if
      cond ssNpcIsDown 0x0006 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #6
    endif
    end
  endevent
  event 3 0x001E
    ssNpcDisable #6
    end
  endevent
  event 3 0x0022
    if
      cond ssNpcIsDown 0x0006 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #6
    endif
    end
  endevent
  event 3 0x001F
    ssNpcDisable #6
    end
  endevent
  event 3 0x0023
    if
      cond ssNpcIsDown 0x0006 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #6
    endif
    end
  endevent
  event 3 0x0020
    ssNpcDisable #6
    end
  endevent
  event 3 0x0027
    if
      cond ssNpcIsDown 0x0007 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #7
    endif
    end
  endevent
  event 3 0x0024
    ssNpcDisable #7
    end
  endevent
  event 3 0x0028
    if
      cond ssNpcIsDown 0x0007 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #7
    endif
    end
  endevent
  event 3 0x0025
    ssNpcDisable #7
    end
  endevent
  event 3 0x0029
    if
      cond ssNpcIsDown 0x0007 /not
      cond ssVarIsEqual 0x8007 0x0000 /and
    then
      ssNpcEnable #7
    endif
    end
  endevent
  event 3 0x0026
    ssNpcDisable #7
    end
  endevent
  event 3 0x002A
    if
      cond ssNpcIsDown 0x0008 /not
    then
      ssNpcEnable #8
    endif
    end
  endevent
  event 4 0x002A
    ssNpcDisable #8
    end
  endevent
  leftover 0x00000000
endscript

script SNIPERACTIVATION
  flags 0x00000101
  data 0x0000 0x0000
  start event 0 +14
  event 0 0x0000
    if
      cond ssNpcIsDown 0x0083
      cond ssNpcIsInViewCone 0x0083 /not,and
      cond ssNpcIsActive 0x0083 /and
    then
      ssNpcDisable 0x0083
      ssVarInc #0
    endif
    if
      cond ssNpcIsDown 0x0084
      cond ssNpcIsInViewCone 0x0084 /not,and
      cond ssNpcIsActive 0x0084 /and
    then
      ssNpcDisable 0x0084
      ssVarInc #0
    endif
    if
      cond ssNpcIsDown 0x0085
      cond ssNpcIsInViewCone 0x0085 /not,and
      cond ssNpcIsActive 0x0085 /and
    then
      ssNpcDisable 0x0085
      ssVarInc #0
    endif
    if
      cond ssNpcIsDown 0x0086
      cond ssNpcIsInViewCone 0x0086 /not,and
      cond ssNpcIsActive 0x0086 /and
    then
      ssNpcDisable 0x0086
      ssVarInc #0
    endif
    if
      cond ssNpcIsDown 0x0087
      cond ssNpcIsInViewCone 0x0087 /not,and
      cond ssNpcIsActive 0x0087 /and
    then
      ssNpcDisable 0x0087
      ssVarInc #0
    endif
    if
      cond ssNpcIsDown 0x0088
      cond ssNpcIsInViewCone 0x0088 /not,and
      cond ssNpcIsActive 0x0088 /and
    then
      ssNpcDisable 0x0088
      ssVarInc #0
    endif
    if
      cond ssNpcIsDown 0x0089
      cond ssNpcIsInViewCone 0x0089 /not,and
      cond ssNpcIsActive 0x0089 /and
    then
      ssNpcDisable 0x0089
      ssVarInc #0
    endif
    if
      cond ssVarIsEqual 0x0000 0x000B
    then
      ssScriptDisable #15
    endif
    if
      cond ssVarIsEqual 0x8003 0x0001
    then
      ssScriptDisable #15
    endif
    end
  endevent
  event 3 0x005A
    if
      cond ssNpcIsDown 0x0083 /not
    then
      ssNpcEnable 0x0083
    endif
    end
  endevent
  event 3 0x0056
    ssNpcDisable 0x0083
    end
  endevent
  event 3 0x005B
    if
      cond ssNpcIsDown 0x0083 /not
    then
      ssNpcEnable 0x0083
    endif
    end
  endevent
  event 3 0x0057
    ssNpcDisable 0x0083
    end
  endevent
  event 3 0x005C
    if
      cond ssNpcIsDown 0x0083 /not
    then
      ssNpcEnable 0x0083
    endif
    end
  endevent
  event 3 0x0058
    ssNpcDisable 0x0083
    end
  endevent
  event 3 0x0059
    ssNpcDisable 0x0083
    end
  endevent
  event 3 0x005D
    if
      cond ssNpcIsDown 0x0084 /not
    then
      ssNpcEnable 0x0084
    endif
    end
  endevent
  event 4 0x005D
    ssNpcDisable 0x0084
    end
  endevent
  event 3 0x005E
    if
      cond ssNpcIsDown 0x0085 /not
    then
      ssNpcEnable 0x0085
    endif
    end
  endevent
  event 4 0x005E
    ssNpcEnable 0x0085
    end
  endevent
  event 25 0x0085
    ssNpcSetTarget 0x0085 0x007C
    ssNpcSetFireMode 0x0085 #0
    end
  endevent
  event 3 0x005F
    if
      cond ssNpcIsDown 0x0086 /not
    then
      ssNpcEnable 0x0086
    endif
    end
  endevent
  event 4 0x005F
    ssNpcDisable 0x0086
    end
  endevent
  event 3 0x0060
    if
      cond ssNpcIsDown 0x0087 /not
    then
      ssNpcEnable 0x0087
    endif
    end
  endevent
  event 4 0x0060
    ssNpcDisable 0x0087
    end
  endevent
  event 3 0x0061
    if
      cond ssNpcIsDown 0x0088 /not
    then
      ssNpcEnable 0x0088
    endif
    end
  endevent
  event 4 0x0061
    ssNpcDisable 0x0088
    end
  endevent
  event 3 0x0062
    if
      cond ssNpcIsDown 0x0089 /not
    then
      ssNpcEnable 0x0089
    endif
    end
  endevent
  event 4 0x0062
    ssNpcDisable 0x0089
    end
  endevent
  leftover 0xC309FF00
endscript

script BREAKME
  flags 0x00FF0801
  data 0x006A 0x0075 0x006F 0x0070 0x0071 0x0072 0x0073 0x0074
  start 0x13C
  event 1 0x0000
    ssGobjDamage 0x8800 0x03E8
    ssGobjDamage 0x8800 0x03E8
    end
  endevent
  event 0 0x0000
    if
      cond ssNpcIsDead 0x8800 /not,all
    then
      ssGobjDamage 0x8800 0x03E8
      ssGobjDamage 0x8800 0x03E8
    endif
    if
      cond ssNpcIsDead 0x8800 /all
    then
      ssScriptDisable #16
    endif
    end
  endevent
  leftover 0x00000000
endscript

script BUSINESS
  flags 0x03232701
  data 0x0009 0x000A 0x000B 0x000C 0x001B 0x001C 0x001D 0x001E 0x001F 0x0020 0x0021 0x0022 0x0023 0x0024 0x0096 0x0097 0x0098 0x0099 0x009A 0x000D 0x000E 0x0010 0x0011 0x0014 0x0015 0x002F 0x0030 0x0031 0x0032 0x0033 0x0034 0x0035 0x0036 0x0037 0x0038 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start 0x568
  event 1 0x0000
    ssGobjHide 0x8A04
    ssGobjHide 0x8A19
    ssGobjHide 0x8400
    ssBoxDisable #68
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x0025 0x0001
    then
      ssOnScreenTimerStart #20
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0023 0x0001
    then
      ssVarSet #35 0x0063
      ssVarSet #37 0x0001
      ssOnScreenTimerStart #20
      ssScriptEnable #10
      ssBoxDisable #81
      ssBoxDisable #84
      ssBoxDisable #85
      ssBoxDisable #71
      ssBoxDisable #83
    endif
    end
  endevent
  event 10 0x0076
    ssVarInc #35
    end
  endevent
  event 10 0x0077
    ssVarInc #35
    end
  endevent
  event 10 0x007A
    ssVarInc #35
    end
  endevent
  event 10 0x007B
    ssVarInc #35
    end
  endevent
  event 13 0x000D
    ssGobjShow 0x8A19
    ssDo #2
    end
  endevent
  event 13 0x000E
    ssGobjShow 0x8A19
    ssDo #2
    end
  endevent
  event 13 0x0010
    ssGobjShow 0x8A19
    ssDo #2
    end
  endevent
  event 13 0x0011
    ssGobjShow 0x8A19
    ssDo #2
    end
  endevent
  event 13 0x0014
    ssGobjShow 0x8A19
    ssDo #2
    end
  endevent
  event 13 0x0015
    ssGobjShow 0x8A19
    ssDo #2
    end
  endevent
  event 11 0x0002
    if
      cond ssVarIsEqual 0x0026 0x0000
    then
      ssGobjDamage 0x8A19 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0001
    then
      ssGobjDamage #47 0x03E8
      ssGobjDamage #55 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0002
    then
      ssGobjDamage #48 0x03E8
      ssGobjDamage #55 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0003
    then
      ssGobjDamage #48 0x03E8
      ssGobjDamage #53 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0004
    then
      ssGobjDamage #52 0x03E8
      ssGobjDamage #56 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0005
    then
      ssGobjDamage #51 0x03E8
      ssGobjDamage #56 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0006
    then
      ssGobjDamage #48 0x03E8
      ssGobjDamage #54 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0007
    then
      ssGobjDamage #50 0x03E8
      ssGobjDamage #54 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0008
    then
      ssGobjDamage #49 0x03E8
    endif
    if
      cond ssVarIsEqual 0x0026 0x0009
    then
      ssGobjDamage #50 0x03E8
    endif
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  event 27 0x0000
    if
      cond ssBoxIsInUse 0x0045
      cond ssBoxIsInUse 0x0046 /or
    then
      ssVarSet 0x8007 #1
      ssGobjHide 0x8613
      ssGobjShow 0x8400
      ssNpcDisable 0x850E
      ssVarSet #36 0x0000
      ssVarSet #37 0x0063
      ssBoxEnable #68
      ssTimerSet #1 0x0004
      ssDo #1
      if
        cond ssObjectiveIsCompleted 0x0001 /not
      then
        ssBoxEnable #83
      endif
    else
      ssGobjHide 0x8613
      ssGobjSetActivationDist 0x8A19
      ssGobjShow 0x8A19
      ssGobjSetDisableNever 0x8A19 #1
      ssTimerSet #0 0x0004
      ssDo #0
    endif
    ssOnScreenTimerStop #0
    end
  endevent
  event 11 0x0000
    ssGobjDamage #13 0x03E8
    ssGobjDamage #14 0x03E8
    ssGobjDamage #16 0x03E8
    ssGobjDamage #17 0x03E8
    ssGobjDamage #20 0x03E8
    ssGobjDamage #21 0x03E8
    ssGobjDamage #13 0x03E8
    ssGobjDamage #14 0x03E8
    ssGobjDamage #16 0x03E8
    ssGobjDamage #17 0x03E8
    ssGobjDamage #20 0x03E8
    ssGobjDamage #21 0x03E8
    end
  endevent
  event 11 0x0001
    ssGobjHide #13
    ssGobjHide #14
    ssGobjHide #16
    ssGobjHide #17
    ssGobjHide #20
    ssGobjHide #21
    ssGobjHide #13
    ssGobjHide #14
    ssGobjHide #16
    ssGobjHide #17
    ssGobjHide #20
    ssGobjHide #21
    end
  endevent
  event 8 0x0001
    ssGobjDamage 0x8400 0x03E8
    ssTimerSet #2 0x003C
    end
  endevent
  event 8 0x0000
    ssVarSet #36 0x0001
    ssDo #2
    end
  endevent
  event 8 0x0002
    ssXARadio #109 0x0000
    end
  endevent
  event 5 0x006D
    ssCmd08 #4 0x0003
    ssGobjHide 0x8400
    ssScriptEnable #0
    ssScriptEnable #11
    ssScriptEnable #16
    ssScriptEnable #7
    ssScriptDisable #8
    end
  endevent
  event 3 0x0040
    ssVarSet 0x8000 #1
    end
  endevent
  event 3 0x0041
    ssVarSet 0x8000 #2
    end
  endevent
  event 3 0x0042
    ssVarSet 0x8000 #3
    end
  endevent
  event 3 0x0043
    ssVarSet 0x8000 #4
    end
  endevent
  event 3 0x0033
    ssVarSet 0x8001 #0
    end
  endevent
  event 3 0x0032
    ssVarSet 0x8001 #1
    end
  endevent
  event 3 0x0035
    ssVarSet 0x8001 #0
    end
  endevent
  event 3 0x0034
    ssVarSet 0x8001 #1
    end
  endevent
  event 3 0x0037
    ssVarSet 0x8001 #0
    end
  endevent
  event 3 0x0036
    ssVarSet 0x8001 #1
    end
  endevent
  event 3 0x0039
    ssVarSet 0x8001 #0
    end
  endevent
  event 3 0x0038
    ssVarSet 0x8001 #1
    end
  endevent
  event 3 0x0067
    ssVarSet 0x8002 #1
    end
  endevent
  event 3 0x0068
    ssVarSet 0x8002 #2
    end
  endevent
  event 3 0x0069
    ssVarSet 0x8002 #3
    end
  endevent
  event 3 0x006A
    ssVarSet 0x8002 #4
    end
  endevent
  event 3 0x0048
    ssVarSet #38 0x0001
    end
  endevent
  event 3 0x0049
    ssVarSet #38 0x0002
    end
  endevent
  event 3 0x004A
    ssVarSet #38 0x0003
    end
  endevent
  event 3 0x004B
    ssVarSet #38 0x0004
    end
  endevent
  event 3 0x004C
    ssVarSet #38 0x0005
    end
  endevent
  event 3 0x004D
    ssVarSet #38 0x0006
    end
  endevent
  event 3 0x004E
    ssVarSet #38 0x0007
    end
  endevent
  event 3 0x004F
    ssVarSet #38 0x0008
    end
  endevent
  event 3 0x0050
    ssVarSet #38 0x0009
    end
  endevent
  event 10 0x0095
    ssCmd08 #4 0x0001
    end
  endevent
  tail 0x424F
  leftover 0x0000264A
endscript

script HEADSHOTCONTROLA
  flags 0x04040901
  data 0x0083 0x0084 0x0085 0x0086 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0 0
  start 0x174
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0004 0x0000
      cond ssNpcTargetIsLOS 0x0083 /and
    then
      ssVarSet #4 0x0001
      ssTimerSet #0 0x0064
    endif
    if
      cond ssVarIsEqual 0x0004 0x0001
      cond ssNpcTargetIsLOS 0x0083 /not,and
    then
      ssVarSet #4 0x0000
      ssTimerSet #0 0x0000
      ssNpcSetHeadShot 0x0083 #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcTargetIsLOS 0x0084 /and
    then
      ssVarSet #5 0x0001
      ssTimerSet #1 0x0064
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssNpcTargetIsLOS 0x0084 /not,and
    then
      ssVarSet #5 0x0000
      ssTimerSet #1 0x0000
      ssNpcSetHeadShot 0x0084 #0
    endif
    if
      cond ssVarIsEqual 0x0006 0x0000
      cond ssNpcTargetIsLOS 0x0085 /and
    then
      ssVarSet #6 0x0001
      ssTimerSet #2 0x0064
    endif
    if
      cond ssVarIsEqual 0x0006 0x0001
      cond ssNpcTargetIsLOS 0x0085 /not,and
    then
      ssVarSet #6 0x0000
      ssTimerSet #2 0x0000
      ssNpcSetHeadShot 0x0085 #0
    endif
    if
      cond ssVarIsEqual 0x0007 0x0000
      cond ssNpcTargetIsLOS 0x0086 /and
    then
      ssVarSet #7 0x0001
      ssTimerSet #3 0x0064
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssNpcTargetIsLOS 0x0086 /not,and
    then
      ssVarSet #7 0x0000
      ssTimerSet #3 0x0000
      ssNpcSetHeadShot 0x0086 #0
    endif
    if
      cond ssNpcIsDead 0x8400 /all
    then
      ssScriptDisable #18
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetHeadShot 0x0083 #1
    end
  endevent
  event 8 0x0001
    ssNpcSetHeadShot 0x0084 #1
    end
  endevent
  event 8 0x0002
    ssNpcSetHeadShot 0x0085 #1
    end
  endevent
  event 8 0x0003
    ssNpcSetHeadShot 0x0086 #1
    end
  endevent
  tail 0x4C36
  leftover 0x0000534F
endscript

script HEADSHOTCONTROLB
  flags 0x03030801
  data 0x0087 0x0088 0x0089 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0 0 0
  start 0x150
  event 0 0x0000
    if
      cond ssVarIsEqual 0x0003 0x0000
      cond ssNpcTargetIsLOS 0x0087 /and
    then
      ssVarSet #3 0x0001
      ssTimerSet #0 0x0064
    endif
    if
      cond ssVarIsEqual 0x0003 0x0001
      cond ssNpcTargetIsLOS 0x0087 /not,and
    then
      ssVarSet #3 0x0000
      ssTimerSet #0 0x0000
      ssNpcSetHeadShot 0x0087 #0
    endif
    if
      cond ssVarIsEqual 0x0005 0x0000
      cond ssNpcTargetIsLOS 0x0088 /and
    then
      ssVarSet #5 0x0001
      ssTimerSet #1 0x0104
    endif
    if
      cond ssVarIsEqual 0x0005 0x0001
      cond ssNpcTargetIsLOS 0x0088 /not,and
    then
      ssVarSet #5 0x0000
      ssTimerSet #1 0x0000
      ssNpcSetHeadShot 0x0088 #0
    endif
    if
      cond ssVarIsEqual 0x0007 0x0000
      cond ssNpcTargetIsLOS 0x0089 /and
    then
      ssVarSet #7 0x0001
      ssTimerSet #2 0x0064
    endif
    if
      cond ssVarIsEqual 0x0007 0x0001
      cond ssNpcTargetIsLOS 0x0089 /not,and
    then
      ssVarSet #7 0x0000
      ssTimerSet #2 0x0000
      ssNpcSetHeadShot 0x0089 #0
    endif
    if
      cond ssNpcIsDead 0x8300 /all
    then
      ssScriptDisable #19
    endif
    end
  endevent
  event 8 0x0000
    ssNpcSetHeadShot 0x0087 #1
    end
  endevent
  event 8 0x0001
    ssNpcSetHeadShot 0x0088 #1
    end
  endevent
  event 8 0x0002
    ssNpcSetHeadShot 0x0089 #1
    end
  endevent
  leftover 0x00000000
endscript

script MISCSUPPORT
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
    ssNpcCASAction 0x0083 0x005A
    ssNpcCASAction 0x0084 0x005A
    ssNpcCASAction 0x0085 0x005A
    ssNpcCASAction 0x0086 0x005A
    ssNpcCASAction 0x0087 0x005A
    ssNpcCASAction 0x0088 0x005A
    ssNpcCASAction 0x0089 0x005A
    end
  endevent
  event 3 0x003A
    ssGeneratorEnable #42
    end
  endevent
  event 4 0x003A
    ssGeneratorDisable #42
    end
  endevent
  event 6 0x002A
    ssNpcSetTarget THIS 0x007C
    ssNpcSetAwareness THIS #2
    ssNpcRun THIS #1
    end
  endevent
  event 3 0x002B
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  event 3 0x002C
    ssGobjDamage #124 0x03E8
    ssGobjDamage #124 0x03E8
    end
  endevent
  leftover 0x00000000
endscript

script FACESWAPPING
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssNpcSetTexture #0 0x0000
    ssNpcSetTexture #1 0x0001
    ssNpcSetTexture #2 0x0002
    ssNpcSetTexture #3 0x0003
    ssNpcSetTexture #4 0x0004
    ssNpcSetTexture #5 0x0005
    ssNpcSetTexture #6 0x0006
    ssNpcSetTexture #7 0x0007
    ssNpcSetTexture #8 0x0008
    end
  endevent
  event 6 0x0000
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0001
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0002
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0003
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0004
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0005
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0006
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0007
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0008
    ssNpcSetTexture THIS #5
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
    ssNpcSetTexture THIS #8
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
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x000F
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0010
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0011
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x0012
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x0013
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x0014
    ssNpcSetTexture THIS #8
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
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0018
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0019
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x001A
    ssNpcSetTexture THIS #5
    end
  endevent
  event 6 0x001B
    ssNpcSetTexture THIS #6
    end
  endevent
  event 6 0x001C
    ssNpcSetTexture THIS #7
    end
  endevent
  event 6 0x001D
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x001E
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x001F
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0020
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x0021
    ssNpcSetTexture THIS #3
    end
  endevent
  event 6 0x0022
    ssNpcSetTexture THIS #4
    end
  endevent
  event 6 0x0023
    ssNpcSetTexture THIS #5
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
    ssNpcSetTexture THIS #8
    end
  endevent
  event 6 0x0027
    ssNpcSetTexture THIS #0
    end
  endevent
  event 6 0x0028
    ssNpcSetTexture THIS #1
    end
  endevent
  event 6 0x0029
    ssNpcSetTexture THIS #2
    end
  endevent
  event 6 0x002A
    ssNpcSetTexture THIS #3
    end
  endevent
  leftover 0x00000000
endscript

script TRUELEVELSTART
  flags 0x00FF0001
  start events +0
  event 1 0x0000
    ssGobjEnable 0x008A
    end
  endevent
  event 33 0x008A
    ssXAPlay #64
    end
  endevent
  event 34 0x008A
    ssXAStop #0
    ssScriptDisable #22
    end
  endevent
  leftover 0x00000000
endscript

script SOUNDSTUFF
  flags 0x00000901
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  start 0x164
  event 1 0x0000
    end
  endevent
  event 16 0x0000
    if
      cond ssVarIsEqual 0x8006 0x0063
    then
      ssVarSet 0x8006 #1
    endif
    end
  endevent
  event 0 0x0000
    if
      cond ssVarIsEqual 0x8006 0x0001
    then
      ssCmd4C #36 0x002E
      ssCmd4C #37 0x002E
      ssCmd4C #38 0x002E
      ssVarSet 0x8006 0x0063
    endif
    end
  endevent
  leftover 0x414C5F56
endscript

script LEVEL
  flags 0x01000A01
  data 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000 0x0000
  timers 0
  timerpad 0x4946
  start 0x184
  event 1 0x0000
    ssScriptEnable #1
    ssScriptEnable #18
    ssScriptEnable #19
    ssScriptEnable #20
    ssScriptEnable #17
    ssScriptEnable #14
    ssScriptEnable #15
    ssScriptEnable #13
    ssScriptEnable #12
    ssScriptEnable #8
    ssScriptEnable #21
    ssScriptEnable #2
    ssScriptEnable #23
    ssGobjHide #41
    end
  endevent
  event 28 0x0000
    if
      cond ssVarIsEqual 0x0009 0x0000
    then
      ssScriptEnable #22
      ssVarSet #9 0x0001
    endif
    end
  endevent
  event 10 0x00A3
    ssCmd08 #4 0x0004
    end
  endevent
  event 3 0x002D
    ssGobjShow #41
    if
      cond ssVarIsEqual 0x0004 0x0001
    then
      ssTimerSet #0 0x003C
      ssBoxDisable #45
    endif
    end
  endevent
  event 4 0x002D
    ssGobjHide #41
    end
  endevent
  event 8 0x0000
    ssGobjHide #41
    end
  endevent
  leftover 0x00000000
endscript
