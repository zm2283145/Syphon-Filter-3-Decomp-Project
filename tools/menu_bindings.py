"""Bank-local MENU and MENU2 runtime storage and legacy source names."""


def runtime(bank):
    base = {"MENU": 0x8014FBB8, "MENU2": 0x8014F6A8}[bank]
    # The push loop shifts ten two-byte records, including a read of record 10.
    spans = ((0, 35 * 4), (0x8C, 4), (0xD0, 12 * 12), (0x160, 19 * 12),
             (0x250, 11 * 2), (0x270, 80), (0x2C0, 160), (0x360, 72))
    return {f"D_{base + delta:08X}": (base + delta, size) for delta, size in spans}


def views(bank, storage):
    first = bank == "MENU"
    start = 0x8014FF60 if first else 0x8014FA50
    handles = 0x8014FC68 if first else 0x8014F758
    # MENU2 skips slot 1 in the main menu but its last entry still uses slot 5.
    count = 6
    name = f"D_{handles:08X}"
    if storage.get("mMenuStringTable") != (start, 120 * 4) or storage.get(name) != (handles, count * 4):
        raise ValueError("Invalid menu text storage")
    result = {
        "mMenuStringTable": {f"D_{start + i * 4:08X}": i * 4 for i in range(120)},
        name: {f"D_{handles + i * 4:08X}": i * 4 for i in range(1, count)},
    }
    result["mMenuStringTable"][f"MenuInstructionText_{start + 62 * 4:08X}"] = 62 * 4
    if first:
        result["mSelectionRect"] = {"D_8014FC50": 8, "D_8014FC58": 16, "mCursorStep": 16}
    return result


COMMON = {
    "MenuCallee_800137C8": "EGSDisplayQueueInterrupt", "MenuCallee_14D4_F": "SysChangeLevel",
    "MenuCallee_8002ACBC": "SysChangeLevel", "MenuCallee_14D4_D": "GameSysLevelStop",
    "MenuCallee_8002D364": "GameSysLevelStop", "MenuCallback_8002E24C": "LevelDoEOL",
    "MenuCallee_8005DC60": "InterfaceUpdate", "MenuCallee_80062D10": "InterfaceSetMode",
    "MenuCallee_14D4_C": "InterfaceSetMode", "MenuCallee_14D4_E": "SysStopXA",
    "menuApplyOption": "SwapStart", "MenuCallee_14D4_A": "SaveReturnToSOL",
    "MenuPlasmaCallee_800C5168": "InterfaceBuildBorderPackets", "MenuCallee_800C54EC": "PlasmaRun",
    "MenuCallee_800F4098": "DrawSync", "mButtonNames": "gButtonStrings",
    "menuSavedWord": "Sf3InterfaceGlobal1", "menuWord_8012238C": "mSaveEOLLock",
    "menuId_14D4": "gSysInfo", "MenuShort_8012E2C4": "gSysInfo",
    "D_801423FC": "D_80146C34", "mEmpty": "D_80146C34", "menuBeginMode": "iDrawInstructions",
    "menuQueryPrepare": "iMenuPopMenu", "MenuCallee_80147F24": "iMenuPopMenu",
    "MenuCallee_801480DC": "iMenuQueryDirect", "MenuCallee_801481E0": "MenuFunction_01634",
    "iMenuQuery": "MenuFunction_01634", "MenuCallee_801492B4": "iChangeBriefing",
    "iGetControllerConfig": "MenuFunction_03FB0", "mapLoadingDone": "MenuFunction_05500",
    "MenuCallee_14D4_B": "iMenuStop", "MenuCallee_8014EBEC": "iMenuStop",
    "mButtonMap": "controllerAssignments", "mDefaultButtonMaps": "mPresetControllerConfiguration",
}

MENU = {
    "MenuNative_80012918": "EGSDisplayDeleteSprite", "MenuCallee_80022BCC": "EGSDeviceControllerVibrate",
    "MenuCallee_80026460": "EGSListAdd", "MenuNative_8002C888": "SysHalt",
    "MenuCallee_8002E3B8": "LevelDoRestart", "MenuNative_80062D10": "InterfaceSetMode",
    "MenuNative_8006606C": "WeaponSelect", "MenuCallee_8008F4A0": "SysSoundGetStereoFlag",
    "MenuCallee_8008F4F4": "SysSoundGetMasterVolume", "MenuNative_800A6998": "StreamSynchronous",
    "menuPending_80122374": "gMultiPlayerFlag", "title2Byte_80122388": "gDifficultyHard",
    "MenuGlobal_801223B8": "gSystemTick", "menuTime_801223B8": "gSystemTick",
    "menuActivated_801223E4": "gSuperAmmo", "menuOptionFlags_801223F4": "gCheatInfo",
    "gCheatModeFlags": "gCheatInfo", "menuPool_80122720": "gTextCamera",
    "menuFlags_80123666": "D_80123666", "menuLevel_8012E2C4": "gSysInfo",
    "MenuSource_8013C3B8": "D_8013C3B8", "mapFilenameFormat": "D_80146D24",
    "MenuResumeAudio_0478": "MenuFunction_00458", "MenuCallee_0E9C": "iDrawInstructions",
    "MenuFunction_00F2C": "iMenuSetupTextPointers", "MenuCallee_80147E20": "iMenuPushMenu",
    "MenuFunction_01418": "MenuSetPaused_1674", "iMenuAbortGame": "MenuSetPaused_1674",
    "MenuCallee_178C": "iMenuQueryDirect", "MenuCallee_1890": "MenuFunction_01634",
    "MenuCallee_80148210": "iMenuSetOnOffItem", "MenuCallee_8014833C": "MenuFunction_019EC",
    "MenuCallee_1E50": "MenuFunction_01BF4", "MenuCallee_204C": "iWeaponChangeAllowed",
    "MenuCallee_2168": "MenuFunction_01F44", "MenuCallee_21C8": "MenuApplySelection_21C8",
    "MenuCallee_80148E54": "iChangeGeneric", "MenuCallee_80149520": "iChangeMap",
    "func_8014ACFC": "iMenuDoController", "MenuCallee_8014C01C": "MenuFunction_05500",
    "mapSpriteCallback": "MenuSetupSpritePair", "MenuCallee_829C": "iMenuStop",
    "func_8014F0C8": "iMenuGenericStart", "D_8014AEEC": "mMainLinks", "D_8014F974": "mMainLinks",
    "D_8014FB68": "controllerAssignments",
}

MENU2 = {
    "MenuCallee_80022428": "EGSDeviceControllerVibrate", "MenuCallee_80025EAC": "EGSTextureCreate",
    "MenuCallee_80025F10": "EGSTextureLoad", "MenuCallee_80025FE4": "EGSTextureCreateSprite",
    "MenuCallee_80025C3C": "EGSListAdd", "MenuCallee_8002BDC0": "SysHalt",
    "MenuCallee_800609A8": "InterfaceSetMode", "MenuCallee_80065494": "WeaponNumAvailable",
    "MenuCallee_8006606C": "WeaponSelect", "MenuCallee_8008CC64": "SysSoundGetStereoFlag",
    "MenuCallee_8008CCB8": "SysSoundGetMasterVolume", "InitCallee_8008D21C": "SysPlaySong",
    "MenuCallee_8008D7A0": "SysPauseSound", "MenuCallee_8008DF60": "SysStopXA",
    "MenuCallee_800A6998": "StreamSynchronous", "menuByte_80121B78": "D_80121B78",
    "menuValues_80122318": "gBriefings", "MenuGlobal_8011F624": "gMultiPlayerFlag",
    "menuByte_80122388": "gDifficultyHard", "MenuGlobal_8011F668": "gSystemTick",
    "menuByte_801223E4": "gSuperAmmo", "menuEnabled_8011F694": "gSuperAmmo",
    "menuPool_8011F9C4": "gTextCamera", "MenuGlobal_80122720": "gTextCamera",
    "MenuGlobal_80120906": "D_80123666", "menuIndex_8012E2C4": "gSysInfo",
    "MenuShort_8012B02C": "gSysInfo", "MenuSource_801385D4": "D_8013C3B8",
    "menuChecks_80146AF8": "D_80146AF8", "mapFilenameFormat": "D_80146CDC",
    "MenuCallee_80146D80": "MenuFunction_00458", "MenuCallee_801477CC": "iDrawInstructions",
    "MenuCallee_80147B18": "iMenuSetMenu", "iMenuPushMenu": "MenuFunction_014B0",
    "MenuCallee_80147E00": "MenuFunction_014B0", "MenuCallee_80147E20": "MenuFunction_014B0",
    "iMenuAbortGame": "MenuFunction_01418", "MenuCallee_8014807C": "iMenuQueryDirect",
    "MenuCallee_80148180": "MenuFunction_01634", "MenuCallee_801437B4": "MenuFunction_01860",
    "MenuCallee_801438E0": "MenuFunction_0198C", "MenuCallee_80148778": "MenuFunction_01BF4",
    "MenuCallee_80148904": "iWeaponChangeAllowed", "MenuCallee_80148A20": "MenuFunction_01F44",
    "MenuCallee_80148DBC": "iChangeGeneric", "MenuCallee_80144AFC": "iChangeMap",
    "MenuCallee_8014A110": "MenuFunction_037C0", "MenuCallee_801455E0": "MenuFunction_037C0",
    "func_8014AC3C": "iMenuDoController", "MenuCallee_8014BC70": "MenuFunction_05500",
    "mapSpriteCallback": "MenuFunction_053B8", "MenuCallee_8014D33C": "iMenuMoveCursor",
    "MenuCallee_8014D66C": "iMenuJoystickHandle", "MenuCallee_8014E2D4": "iMenuAllocate",
    "MenuCallee_8014E684": "iMenuStart", "MenuCallee_8014A1AC": "iMenuStop",
    "MenuCallee_8014E74C": "iMenuStop", "func_8014EC28": "iMenuGenericStart",
    "MenuCallee_8014EC28": "iMenuGenericStart", "D_8014F65C": "controllerAssignments",
    "mSelectionRect": "mCursorTarget", "D_8014F740": "mCursorCurrent", "D_8014F748": "mCursorStep",
}


def aliases(bank):
    first = bank == "MENU"
    labels = {
        (0xF6B0, 0xF1D8): "MenuGlobal_8014AC30 menuSelectedWord mMenuWindowB0",
        (0xF6B4, 0xF1DC): "mMainMenuWindow",
        (0xF6BC, 0xF1E4): "MenuGlobal_8014AC3C mMenuWindowBC",
        (0xF6C0, 0xF1E8): "menuWord_8014F6C0 menuQuerySaved menuDestinationPair_8014F6C0",
        (0xF6C4, 0xF1EC): "mapFlags", (0xF6C8, 0xF1F0): "mapStreamingFlags",
        (0xF6D4, 0xF1F4): "mGenericMenuEntries", (0xF794, 0xF2B4): "mMainMenuEntries",
        (0xF7DC, 0xF2F0): "mOptionMenuEntries", (0xF884, 0xF380): "mapMarkers",
        (0xF894, 0xF390): "mControllerItems", (0xF964, 0xF460): "MenuGlobal_8014AEDC menuQueryMode",
        (0xF968, 0xF464): "menuQueryCallback", (0xF970, 0xF46C): "mMenuChangeTime",
        (0xF97C, 0xF478): "mMenuMode", (0xF980, 0xF47C): "mPrevMenuDepth",
        (0xF984, 0xF480): "mMenuModes", (0xFB88, 0xF67C): "mChoice",
        (0xFC44, 0xF734): "MenuGlobal_8014B1B4", (0xFE08, 0xF8F8): "D_8014B388 mPrevMenuModes",
    }
    extra = {
        0xF6B0: "MenuGlobal_8014F6B0", 0xF6B4: "MenuGlobal_8014F6B4", 0xF6B8: "MenuGlobal_8014F6B8",
        0xF6BC: "MenuGlobal_8014F6BC", 0xF6C0: "MenuGlobal_8014F6C0 menuCurrent_8014F6C0",
        0xF6C4: "menuFlags_8014F6C4", 0xF830: "MenuGlobal_8014F830", 0xF88C: "menuString_8014F88C",
        0xF94C: "mQueryMenuEntries", 0xF964: "MenuGlobal_8014F964 mQueryType", 0xF968: "MenuGlobal_8014F968",
        0xF96C: "MenuGlobal_8014F96C menuNextUpdate_8014F96C", 0xF970: "menuEndTime_8014F970",
        0xF97C: "MenuGlobal_8014F97C menuWord_8014F97C",
        0xF980: "menuSelection_8014F980 menuIndex_8014F980 MenuGlobal_8014F980",
        0xF988: "menuTables_8014F988", 0xF9A4: "menuCount_8014F9A4", 0xF9C4: "MenuGlobal_8014F9C4",
        0xFBB8: "MenuSource_8014FBB8", 0xFC44: "MenuGlobal_8014FC44", 0xFC88: "menuEntries_8014FC88",
        0xFD18: "MenuTable_8014FD18", 0xFE08: "menuLevelTable_8014FE08 menuTable_8014FE08",
        0x100B0: "menuStringA_801500B0", 0x100B4: "menuStringB_801500B4", 0x100C8: "mConfigNames",
    } if first else {
        0xF1D8: "MenuGlobal_8014F1D8", 0xF1DC: "MenuGlobal_8014AC34 MenuGlobal_8014F1DC",
        0xF1E0: "MenuGlobal_8014AC38 mMenuWindowB8", 0xF1E4: "MenuGlobal_8014F1E4",
        0xF1E8: "menuSelection_8014AC40 MenuGlobal_8014AC40", 0xF1EC: "menuFlags_8014AC44",
        0xF2F0: "menuOptions_8014F2F0", 0xF32C: "MenuGlobal_8014ADA8", 0xF388: "menuText_8014F388",
        0xF460: "MenuGlobal_8014F460", 0xF464: "MenuGlobal_8014F464",
        0xF468: "MenuGlobal_8014AEE4 MenuGlobal_8014F468 menuNextUpdate_8014F468",
        0xF46C: "menuEndTime_8014F46C", 0xF470: "D_8014AEEC menuModes_8014F470",
        0xF478: "menuWord_8014F478 MenuGlobal_8014AEF4",
        0xF47C: "menuIndex_8014F47C MenuGlobal_8014AEF8 MenuGlobal_8014F47C",
        0xF484: "menuTables_8014F484", 0xF4A0: "menuCount_8014F4A0", 0xF654: "MenuGlobal_8014B0D8",
        0xF658: "MenuGlobal_8014B0DC", 0xF6A8: "MenuSource_8014F6A8 MenuSource_8014B128",
        0xF734: "MenuGlobal_8014F734", 0xF778: "menuItems_8014F778 menuItems_8014B1F8 menuItem_8014F778",
        0xF808: "MenuTable_8014B288", 0xF8F8: "menuTable_8014F8F8",
        0xFBA0: "menuYes_8014FBA0", 0xFBA4: "menuNo_8014FBA4", 0xFBB8: "mConfigNames",
        0xFBD0: "menuTextA_8014FBD0", 0xFBD8: "menuTextB_8014FBD8",
    }
    result = {**COMMON, **(MENU if first else MENU2)}
    for pair, names in labels.items():
        for name in names.split():
            result[name] = f"D_{0x80140000 + pair[0 if first else 1]:08X}"
    for offset, names in extra.items():
        for name in names.split():
            result[name] = f"D_{0x80140000 + offset:08X}"
    return result
