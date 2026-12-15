"""Bank-local storage and symbol views for standalone link closures."""

import struct

import title_save_fields
import menu_bindings
from title_card_start import _caller, _relocs

# MAIN startup clears the whole multiplayer record, including the first
# player's flags word that was previously allocated as its own runtime slot.
MAIN_MP_RUNTIME = {"gMpGameInfo": (0x8012D6AC, 0xC4)}
MAIN_MP_FIELDS = {"gMpGameInfo": {
    "gGameOptionFlags": 8, "D_8012D6F8": 0x4C, "mpOptionIndex_8012D738": 140,
    # iLoadSettingsComplete copies ten five-byte rows at +8 from this view.
    "gControllerSettings": 0x88,
    "D_8012D6F0": 0x44, "D_8012D739": 0x8D, "D_8012D73A": 0x8E,
    "D_8012D73B": 0x8F, "D_8012D73C": 0x90,
}}

RUNTIME = {
    "MENU": {**menu_bindings.runtime("MENU"), "D_8014FBB0": (0x8014FBB0, 4),
             "D_8014FC68": (0x8014FC68, 6 * 4)},
    "MENU2": {**menu_bindings.runtime("MENU2"), "D_8014F758": (0x8014F758, 6 * 4)},
    "TITLE": {
        "D_80158DC0": (0x80158DC0, 1), "mNumSyphonFiles": (0x80158DC1, 1),
        "D_80158DC2": (0x80158DC2, 2), "mSettingsExist": (0x80158DC4, 1),
        "D_80158DC8": (0x80158DC8, 4), "D_80158F30": (0x80158F30, 15 * 40),
        "mStartLevel": (0x80158DD0, 4),
        "D_80158E00": (0x80158E00, 19 * 12),
        "mMovieInterruptTime": (0x80158DCC, 4),
        "mFilenameLetters": (0x80158DE0, 8 * 4),
        "mTitleSelectionCorners": (0x80158EF0, 2 * 32),
        "D_80157650": (0x80157650, 2400),
        "D_80157FB0": (0x80157FB0, 2400),
        "D_80158910": (0x80158910, 1200),
    },
    "TITLE2": {
        "D_8015E5F8": (0x8015E5F8, 1), "mNumSyphonFiles": (0x8015E318, 1),
        "D_8015E588": (0x8015E588, 2), "mSettingsExist": (0x8015E5B8, 1),
        "D_8015E320": (0x8015E320, 4), "D_8015E328": (0x8015E328, 15 * 40),
        "titleSelectedLevel": (0x8015E0B0, 4),
        "mNewMenu": (0x8015E580, 4),
        # The cold save path pushes modes 0, 8, 13 and 2.
        "mTitleModeStack": (0x8015E590, 4 * 4),
        "mFilenameLetters": (0x8015E0B8, 8 * 4),
        "D_8015E0D8": (0x8015E0D8, 19 * 12),
        **{f"D_{a:08X}": (a, 32) for a in range(0x8015E1C8, 0x8015E268, 32)},
        "D_8015E268": (0x8015E268, 2 * 50),
        "D_8015E700": (0x8015E700, 4),
        # Two player/controller handle banks, followed by shared option handles.
        "D_8015E600": (0x8015E600, 2 * 0x58 + 0x50),
        "mTitleSelectionCorners": (0x8015E2D8, 2 * 32),
        "mTitleSelection": (0x8015E5C0, 6 * 8),
        "D_8015D228": (0x8015D228, 1296),
        "D_8015D738": (0x8015D738, 1296),
        "D_8015DC48": (0x8015DC48, 1128),
        "D_8015E708": (0x8015E708, 156 * 4),
    },
    "MOVIE": {
        "gMovieFileFake": (0x8014BF10, 16),
        "gPartlyDecodedDataSize_LongWords": (0x8014BF24, 4),
        "gDecodedDataSize_LongWords": (0x8014BF28, 4),
        "gMovieDrawArea": (0x8014BF30, 8),
        "gStripOfMovieDrawArea": (0x8014BF38, 8),
    },
}

# TITLE initializes these in the shared TITLE/TITLE2 allocation, beyond TITLE's
# file bytes. Their upper bound is the linked INIT/heap origin, not the file end.
TITLE_RUNTIME_TAIL = {
    **title_save_fields.TAIL,
    "mTitleSelection": (0x8015E5C0, 6 * 8),
    "mData": (0x8015E5F0, 4),
    "D_8015E708": (0x8015E708, 156 * 4),
}

def title_fields(runtime, bank="TITLE"):
    views = {}
    second = bank == "TITLE2"
    letters, directory = (0x8015E0B8, 0x8015E328) if second else (0x80158DE0, 0x80158F30)
    for name, base, count, stride, first in (
            ("mFilenameLetters", letters, 8, 4, 0),
            (f"D_{directory:08X}", directory, 15, 40, 1),
            ("mTitleSelection", 0x8015E5C0, 12, 4, 8)):
        if runtime.get(name) != (base, count * stride):
            raise ValueError(f"Incorrect TITLE array: {name}")
        views[name] = {f"D_{base + i * stride:08X}": i * stride for i in range(first, count)}
    if second:
        if runtime.get("D_8015E268") != (0x8015E268, 100) or runtime.get("D_8015E600") != (0x8015E600, 256):
            raise ValueError("Invalid TITLE2 player text storage")
        views["D_8015E268"] = {"D_8015E29A": 50}
        views["D_8015E600"] = {f"D_{0x8015E600 + i:08X}": i for i in range(4, 256, 4)}
    return views


def query_text_fields(bank, runtime):
    """The query choices start at string 9. Both prompt wrappers use 133 and 134."""
    table = "D_8015E708"
    if runtime.get(table) != (0x8015E708, 156 * 4):
        raise ValueError("Invalid title text pointer table")
    prefix = {"TITLE": "titleWindow", "TITLE2": "title2QueryText"}[bank]
    indices = (5, 7, 8, 10, 78, 85, 95, 106, 108, 116, 117, 118, 122, 123, 124, 128, 129, 153, 154, 155)
    indices += (121, 131)
    if bank == "TITLE2":
        indices += (4, 11, 12, 39, 51, 56, 62, 63, 67, 70, 74, 77, 84, 86, 87, 88, 89, 90,
                    92, 93, 94, 96, 97, 98, 99, 100, 101, 102, 103, 105, 144, 149, 152)
    return {table: {**{f"D_{0x8015E708 + i * 4:08X}": i * 4 for i in indices},
                    "D_8015E72C": 9 * 4, "mStrings": 27 * 4,
                    prefix + "_8015E8E8": 120 * 4, "D_8015E910": 130 * 4,
                    prefix + "_8015E91C": 133 * 4,
                    prefix + "_8015E920": 134 * 4}}


def check_queries(bank, objects):
    """Require the local text initializer and both ends of the query handoff."""
    start, pos, setup, query, execute, kind = {
        "TITLE": (0x80151D80, 0x198, 0x80151CEC, 0x80152408, 0x80154304, 0x80157374),
        "TITLE2": (0x80152DA8, 0xE0, 0x80152D14, 0x801533A8, 0x80155004, 0x8015CC24),
    }[bank]
    obj, elf = _caller(objects, "iTitleStart", start, (("D_8015E708", 0x8015E708, 5, pos),))
    text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    if (obj.exports.get("iSetupTextPointers", obj.imports.get("iSetupTextPointers")) != setup
            or _relocs(elf).count((pos + 8, 4, "iSetupTextPointers")) != 1
            or struct.unpack_from("<4I", text, pos) != (0x3C050000, 0x24A50000, 0x0C000000, 0x2404009C)):
        raise ValueError("Invalid title text initialization")
    _caller(objects, "iQuery", query, (
        ("mQueryCallback", kind + 4, 5, 0x104), ("mQueryType", kind, 5, 0x114),
        ("D_8015E72C", 0x8015E72C, 5, 0x150)))
    _caller(objects, "iExecuteQuery", execute, (
        ("mQueryType", kind, 5, 4), ("mQueryCallback", kind + 4, 5, 0x40),
        ("mQueryType", kind, 5, 0x48), ("mQueryCallback", kind + 4, 5, 0x58)))


# The two border passes build 12 and 15 elements of 48 bytes each.
TITLE2_FIELDS = {
    "D_8015D228": {"D_8015D478": 0x250, "D_8015D480": 0x258, "D_8015D728": 0x500, "D_8015D730": 0x508},
    "D_8015D738": {"D_8015D8B0": 0x178, "D_8015D8B4": 0x17C, "D_8015D970": 0x238, "D_8015D974": 0x23C},
}


def title2_fields(runtime):
    result = {}
    for owner, views in TITLE2_FIELDS.items():
        base, size = runtime[owner]
        for symbol, delta in views.items():
            if (size != 27 * 48 or delta % 4 or not 0 <= delta <= size - 4
                    or symbol != f"D_{base + delta:08X}" or symbol in runtime):
                raise ValueError(f"Invalid TITLE2 border field: {symbol}")
            result[symbol] = base + delta
    return result


def menu_fields(bank, runtime):
    return menu_bindings.views(bank, runtime)


def check_selection(bank, group):
    """The index is a word, but centering saves and restores its two halves."""
    start = {"MENU": 0x8014F6C0, "MENU2": 0x8014F1E8}[bank]
    for address in (start, start + 2):
        owner, = [o for o in group if o.exports.get(f"D_{address:08X}") == address]
        if owner.section != ".data" or not owner.start <= address <= owner.start + owner.size - 2:
            raise ValueError("Incomplete menu selection storage")


MENU_VIEWS = {
    "MenuGlobal_80123666": "D_80123666", "iSetStandardTargetRect": "MenuFunction_00EEC",
    "MenuInstructionFormat_80146C28": "D_80146C28",
    "menuNames": "gWeaponInfo", "menuCopyName": "strcpy",
    "MenuCallee_8008FFC4": "SysPauseSound", "MenuCallee_8008FCD8": "SysStopSong",
    "MenuCallee_80090028": "SysSoundIsXAPlaying", "MenuCallee_800907A4": "SysStopXA",
    "MenuCallee_80090408": "SysPlayXA", "MenuCallee_800681E0": "WeaponGetFireRate",
    "MenuNative_800681E0": "WeaponGetFireRate", "MenuNative_800907A4": "SysStopXA",
}

CARD_CALLS = {
    "bcmp": "memcmp", "titleBeginLevel": "iTitlePushMode",
    "func_801495A8": "MemCardCreateFile", "func_80148FC4": "MemCardWriteFile",
    "func_801482F0": "MemCardExist", "func_80148674": "MemCardAccept",
    "func_80148D6C": "MemCardReadFile",
}

ALIASES = {
    "MENU": {
        **MENU_VIEWS,
        **menu_bindings.aliases("MENU"),
        "mCurItem": "D_8014F6C0", "mapTextHandles": "D_8014FC68",
        "menuLevelInfo_80146AF8": "D_80146AF8",
        "mMenuWindowB8": "D_8014F6B8", "MenuMapSection_04E8": "MenuFunction_00B80",
        "MenuGlobal_8014FB60": "D_8014FB60", "MenuGlobal_8014FB64": "D_8014FB64",
        "menuExtension": "D_80146D04", "menuTicks_801223B8": "gSystemTick",
        "iMenuVolumeXA": "MenuPauseAudio_3E1C", "iMenuVolumeMusic": "MenuFunction_03A6C",
        "MenuGlobal_8014F6C4": "D_8014F6C4",
        "MenuGlobal_80122720": "gTextCamera",
        "MenuCallee_800A6BA0": "FlushAllStreamRequests",
        "MenuCallee_80012918": "EGSDisplayDeleteSprite",
        "MenuFormat_80146D98": "D_80146D98",
        "MenuCallee_800F3170": "sprintf",
        "menuCandidates": "mPresetControllerConfiguration",
        "menuReference": "controllerAssignments",
        "menuByteTable_4014": "controllerAssignments",
        "menuPendingState": "D_8014F9E4",
        "menuActive": "gCheatInfo",
        "menuState_80117688": "D_80117688",
    },
    "MENU2": {
        **MENU_VIEWS,
        **menu_bindings.aliases("MENU2"),
        "mCurItem": "D_8014F1E8", "menuSelection_8014F1E8": "D_8014F1E8",
        "menuLevelInfo_80146AF8": "D_80146AF8", "menu2_00DF0": "Menu2MapSection_0DF0",
        "MenuCallee_80148520": "iMenuChangeSlider", "MenuCallee_8014A70C": "MenuFunction_03DBC",
        "MenuCallee_8014A590": "iMenuVolumeSfx", "MenuCallee_8014A664": "MenuFunction_03A6C",
        "mapTextHandles": "D_8014F758", "MenuGlobal_8014F1EC": "D_8014F1EC",
        "MenuGlobal_8014F1E0": "D_8014F1E0", "MenuGlobal_8014F654": "D_8014F654",
        "MenuGlobal_8014F658": "D_8014F658", "menuExtension": "D_80146CBC",
        "menuTime_801223B8": "gSystemTick", "MenuCallee_800908E4": "SysPauseXA",
        "MenuCallee_8008F4F4": "SysSoundGetMasterVolume", "MenuCallee_8008F4AC": "SysSoundSetMasterVolume",
        "MenuCallee_8008F478": "SysSoundSetStereoFlag", "TitleCallee_800AAC44": "TextSetStringIntensity",
        "MenuCallee_800AA2B4": "TextStringRect", "MenuCallee_80147A78": "MenuFunction_00EEC",
        "MenuCallee_80147988": "iSetSelection", "menuSprites_8014F45C": "D_8014F45C",
        "menuCount_8014F460": "D_8014F460", "MenuCallee_8014A6AC": "MenuFunction_03D5C",
        "MenuCallee_801481B0": "MenuFunction_01860", "iMenuSetOnOffItem": "MenuFunction_01860",
        "MenuGlobal_8014AC44": "D_8014F1EC",
        "MenuGlobal_8011F9C4": "gTextCamera",
        "MenuCallee_800A40C0": "FlushAllStreamRequests",
        "MenuCallee_8001285C": "EGSDisplayDeleteSprite",
        "MenuFormat_80142578": "D_80146D50",
        "MenuCallee_800F045C": "sprintf",
        "menuCandidates": "mPresetControllerConfiguration",
        "menuReference": "controllerAssignments",
        "menuByteTable_4014": "controllerAssignments",
        "menuMode_8014F4E0": "D_8014F4E0",
        "menuFlags_801223F4": "gCheatInfo",
        "menuByte_80122358": "gLanguage",
        "menuBase_80114920": "D_80117688",
    },
    "TITLE": {
        "TitleCallee_80151AF4": "iTitlePushMode",
        "TitleCallee_80151B64": "iTitlePopMode",
        "TitleCallee_801522D0": "iOperationFlush",
        "TitleCallee_80152408": "iQuery",
        "titlePopMode": "iTitlePopMode",
        "titleGetTextRectangle": "TextStringRect",
        "mUsesMemCard": "D_80150B5C",
        # The shared iQuery source names TITLE2 slots. These are their
        # single-player equivalents in the query row and reply state.
        "D_8015CC08": "D_80157358",
        "D_8015CC18": "D_80157368",
        "D_8015CC1C": "D_8015736C",
        "mQueryType": "D_80157374",
        "mQueryCallback": "D_80157378",
        "title_055E8": "iLeaveQuery",
        "title_03A30": "TitleFunction_03A30", "title_03BBC": "TitleFunction_03BBC",
        "title_03D30": "TitleFunction_03D30", "title_03EC0": "iExecuteNamer",
        "title_04028": "iExecuteNewGame", "title_04408": "iChangeChooser",
        "title_045FC": "iChangeNamer", "title_04880": "iSetupChooser",
        "title_04B28": "iSetupLevel", "title_04BFC": "iInitializeTitle",
        "title_04F20": "iInitializeVideo", "title_050C0": "iUpdateTitle",
        "title_05348": "iUpdateVideo", "title_05350": "iUpdateNewGame",
        "title_05590": "iUpdateLevel", "titleContinueSaveInitialization": "iTitleSetupYesNo",
        "mModes": "D_80157434", "titleItemCount_80157574": "D_80157574",
        "titleSaveEntries_801573AC": "D_801573AC", "titleWord_80157374": "D_80157374",
        "mNamerSprites": "D_801573A8", "mNamerLetters": "D_80150E48",
        "TitleCallee_800AAC44": "TextSetStringIntensity", "TitleCallee_801540FC": "iSetTextRect",
        "gCheatModeFlags": "gCheatInfo", "gCheatAvailableFlag": "D_801223A4",
        "EGSMenuSetItem": "SysPlaySong", "iPrepareCheat": "TitleScreenDone",
        "func_80156328": "TitleFunction_059D8", "func_80156548": "iTitleJoystick",
        "func_800C54EC": "PlasmaRun", "func_80153ABC": "TitleFunction_0316C",
        **title_save_fields.VIEWS,
        "titleMode_8015741C": "D_8015741C",
        "TitleCallee_80064664": "InterfaceSetupBorder",
        "TitleCallee_80064858": "InterfaceSetupGrid",
        "TitleCallee_80150EB0": "AnimateMemCardScreen",
        "TitleCallee_80151098": "AnimateLevel",
        "MenuFormat_80142578": "D_80150E74",
        "MenuCallee_800F045C": "sprintf",
        "titleModeWord": "D_80157424",
        "mFilenameLettersDefault": "D_80150E70",
        "mCurItem": "D_80157424",
        "mTitleModeDepth": "D_80157420",
        "titleByte_80122358": "gLanguage",
        "TitleCallee_80148240": "MemCardStart",
        "mCardSuccessCallback": "D_8015742C",
        "mCardFailedCallback": "D_80157430",
        **CARD_CALLS,
        "mQueryData": "D_80156DE8", "mCursorPoly": "mTitleSelectionCorners",
        "titleCardFileTemplate": "D_80150BBC", "titleCardGameFileTemplate": "D_80150BD4",
        "D_80156F38": "mFileHeader", "iCardDo": "TitleFunction_02D98",
        "func_801532A4": "TitleFunction_02954",
        "TitleCallee_80101E50": "memcmp", "TitleCallee_8015236C": "iTitleRestart",
        "TitleCallee_801525B8": "iCardDoRetry", "titleVerifyFileBuffers": "iCardDoRetry",
        "titleLevelStartState": "gSaveContinueFlag", "titleLevelIndex": "gSysInfo",
        "titleData_80152144": "iSaveReallyComplete", "titleSaveCheats": "iSaveCheats",
        "gSaveBufferSize": "D_80122024", "iLoadGameComplete": "iTitleLoadComplete",
        "iTitleQueryString106": "iTitleOpenWindowA", "titleLevel_80158DD0": "mStartLevel",
        "TitleCallee_800B0B88": "SaveVerifyData", "TitleCallee_800B0BE0": "SaveMemoryCardLoaded",
        "TitleCallee_80058EE4": "InterfaceForceOff", "titleQueryCallback_8015236C": "iTitleRestart",
        "titleQueryWindow_8015E91C": "titleWindow_8015E91C",
        "sf3_title_screen_done_role": "TitleScreenDone", "sf3_title_push_mode_role": "iTitlePushMode",
        "TitleCallee_801520AC": "iTitleStop", "TitleCallee_80062D10": "InterfaceSetMode",
        "TitleCallee_800A6C8C": "SwapExec",
        "movieOpenFlag": "D_8014AF10", "gMovieOpenFlag": "D_8014AF10",
        "gMovieFrameNumber": "D_8014AF14", "func_801478A8": "MovieResync",
        "iExecuteIntro": "TitleFunction_03BBC", "titleExecuteIntro": "TitleFunction_03BBC",
        "mStartupMovies": "D_80156EEC", "mTitleScreenMovie": "D_80156EF4",
        "mTitleDemoMovies": "D_80156EF8", "titleDemoMovieIndex": "D_8015763C",
        "titleLetterSprites_801573A8": "D_801573A8", "titleLetters_80158DE0": "mFilenameLetters",
        "TitleCallee_800AAC9C": "TextReplaceString",
        "titleSelectedLevel": "mStartLevel", "titleFinishLevelSelection": "iKillCursor",
        "TitleCallee_80154060": "TitleScreenDone", "TitleCallee_800A86B4": "TextSpriteInitialize",
        "TitleCallee_800A8700": "TextAddWindow", "TitleCallee_800A8B48": "TextSetWindowColor",
        "TitleCallee_800A8A40": "TextSetWindowJustification", "TitleCallee_800A6E9C": "SwapStart",
        "TitleCallee_801521EC": "iOperationPush", "TitleCallee_80152E3C": "iLoadGame",
        "titleWindow_8011747C": "Sf3InterfaceGlobal1", "MenuSource_8013C3B8": "D_8013C3B8",
        "D_8012D734": "gControllerSettings", "D_8012D6B4": "gGameOptionFlags",
        "sf_func_80153DD0": "iLoadTitleSprites", "titleTime_801223B8": "gSystemTick",
        "titleWord_8012236C": "gSaveContinueFlag", "titleByte_80122374": "gMultiPlayerFlag",
        "TitleCallee_8002C728": "SysStatePop", "TitleCallee_8002ACBC": "SysChangeLevel",
        "TitleCallee_8002C888": "SysHalt",
    },
    "TITLE2": {
        "titlePopMode": "iTitlePopMode",
        "titleGetTextRectangle": "TextStringRect",
        "Title2Native_800AA4AC": "TextWindowRect",
        "sf3_text_set_string_intensity_role": "TextSetStringIntensity",
        "mUsesMemCard": "D_80150E44",
        "mQueryType": "D_8015CC24",
        "mQueryCallback": "D_8015CC28",
        "mMpPositions": "D_8015D12C",
        "mMpArenasLoaded": "D_8015C790", "mMpPlayersLoaded": "D_8015C798",
        "title2Word_8015C790": "D_8015C790", "title2Word_8015C798": "D_8015C798",
        "Title2Callee_B654": "Title2Function_0B654",
        "Title2Callee_B6E4": "Title2Function_0B6E4",
        "MenuCallee_800A6BA0": "FlushAllStreamRequests",
        "Title2Native_80026E94": "EGSFileClose",
        "Title2InterfaceBuffer": "gInterface",
        "Title2Native_80064664": "InterfaceSetupBorder",
        "TitleCallee_80064664": "InterfaceSetupBorder",
        "Title2Native_80064858": "InterfaceSetupGrid",
        "TitleCallee_80064858": "InterfaceSetupGrid",
        "Title2Function_01410": "AnimateLevel",
        "mTitleMode": "D_8015CCCC",
        "MenuFormat_8015124C": "D_8015124C",
        "MenuCallee_800F3170": "sprintf",
        "titleModeWord": "D_8015CCD4",
        "mFilenameLettersDefault": "D_8015117C",
        "mCurItem": "D_8015CCD4",
        "mTitleModeStackDepth": "D_8015CCD0",
        "TitleCallee_80148240": "MemCardStart",
        "mNameChars": "mFilenameLetters",
        "mNameText": "D_8015CC58",
        "mCardSuccessCallback": "D_8015CCDC",
        "mCardFailedCallback": "D_8015CCE0",
        **CARD_CALLS, "Title2Native_801482B0": "MemCardStop",
        "mQueryData": "D_8015C6B8", "titleCardFileTemplate": "D_80150ED4",
        "titleCardGameFileTemplate": "D_80150EEC", "D_8015C7E8": "mFileHeader",
        "iCardDo": "Title2Function_03D3C", "iTitleOpenWindowB": "Title2ShowQuery_2D04",
        "title2Pool_80122720": "gTextCamera", "title2Entries_8015E2D8": "mTitleSelectionCorners",
        "Title2Native_800129C8": "EGSDisplayDeletePoly", "Title2Callee_1F7C": "iRemoveWindows",
        "Title2Native_80015D50": "EGSDisplayPacketAreaFree", "mMpArenasUnlocked": "D_8015C794",
        "title2OperationFail_8015CCE0": "D_8015CCE0", "title2OperationDone_8015CCDC": "D_8015CCDC",
        "title2SaveName_80150ED4": "D_80150ED4",
        "D_8012D734": "gControllerSettings", "D_8012D6B4": "gGameOptionFlags",
        "D_8015E5B8": "mSettingsExist", "MenuSource_8013C3B8": "D_8013C3B8",
        "titleLevelStartState": "gSaveContinueFlag", "titleFinishLevelSelection": "iKillCursor",
        "title2Silent_8015E580": "mNewMenu", "title2Byte_80122374": "gMultiPlayerFlag",
        "title2Byte_80122388": "gDifficultyHard", "title2Byte_80121B76": "titleHalf_80121B76",
        "MenuCallee_8008F4F4": "SysSoundGetMasterVolume", "D_801223B8": "gSystemTick",
        "storedLayout": "D_8015C76C", "previousCheats": "D_8015C7A0",
        "gSettings": "D_8012D6F0", "gSettings_8012D6F8": "D_8012D6F8",
        "title2Option_8012D739": "D_8012D739", "title2Option_8012D73A": "D_8012D73A",
        "title2Option_8012D73B": "D_8012D73B",
        "selectedController": "D_80121B70", "selectedLayout": "D_80121B72",
        "applyLayout": "D_80121B74", "title2ContextWord_8015D1FC": "D_8015D1FC",
        "Title2Callee_5A98": "Title2Function_05A98", "title_01718": "Title2Function_01C0C",
        "sf_elevator_door_info_npc": "gControllerSettings", "mTitleMpMode": "D_8015D110",
        "Title2Native_800128E4": "EGSDisplayAddSprite", "TitleCallee_8002ACBC": "SysChangeLevel",
        "TitleCallee_8002C728": "SysStatePop", "TitleCallee_8002C888": "SysHalt",
        "func_800C54EC": "PlasmaRun", "titleMpPlayerCopy": "sprintf", "D_80116E84": "gButtonStrings",
        "title2Window_8011747C": "Sf3InterfaceGlobal1", "titleByte_80121B7B": "gEOLMultiPlayerDone",
        "title2Word_80121BC0": "gLoadHogFile", "tallyElapsedTicks": "gSaveTimer",
        "titleWord_8012236C": "gSaveContinueFlag", "titleByte_80122374": "gMultiPlayerFlag",
        "tallyPlayers": "gMpGameInfo", "tallyArena": "gControllerSettings",
        "mNamerLetters": "D_80151154", "titleMpHogName": "D_80151180",
        "tallyTimeFormat": "D_80151200", "tallyBreak": "D_80151210", "tallyNoBreak": "D_80151214",
        "tallyRoundFormat": "D_80151218", "tallyTotalFormat": "D_80151230",
        "Title2ClearMpPlayerStats_0978": "iReinitMpInfo", "Title2Callee_2760": "Title2Shutdown_2760",
        "func_80154A74": "Title2Function_04124", "TitleCallee_80154E20": "iSetTextRect",
        "titleContinueSaveInitialization": "iTitleSetupYesNo", "func_80158A54": "Title2Function_08104",
        "func_80158DEC": "Title2Function_0849C", "func_80159768": "iTitleJoystick",
        "iLeaveMpOptions": "Title2Function_0B6DC", "titleMpProgramController": "iProgramMpController",
        "tallyArenaNames": "D_8015C770", "mMpArenaNames": "D_8015C770", "mMpModelNames": "D_8015C778",
        "mNamerSprites": "D_8015CC58", "title2SaveEntries_8015CC5C": "D_8015CC5C",
        "titleSaveEntries_8015CC5C": "D_8015CC5C", "titleMpCurrentItem": "D_8015CCD4",
        "mModes": "D_8015CCE4", "title2ItemCount_8015CE24": "D_8015CE24",
        "tallyHeaderText": "D_8015CF04", "mMpMainEntries": "D_8015CF0C", "mMpOptionsEntries": "D_8015CF3C",
        "controllerAssignments": "D_8015D100", "title2Word_8015D110": "D_8015D110",
        "mMpModes": "D_8015D134", "titleLevel_8015E0B0": "titleSelectedLevel",
        "tallyLabels": "D_8015E0D8", "tallyArenaText": "D_8015E1C8", "mMpScoreString": "D_8015E1C8",
        "tallyElapsedText": "D_8015E1E8", "mMpTimeString": "D_8015E1E8",
        "mMpSfxString": "D_8015E208", "mMpMusicString": "D_8015E228", "mMpVoiceString": "D_8015E248",
        "titleMpPlayerEntries": "D_8015E268", "mMpPlayerHandicapString": "D_8015E268",
        "mCursors": "mTitleSelection", "mMpOffString": "D_8015E718", "mMpLockedString": "D_8015E734",
        "titleMpPlayerSource": "D_8015E868", "mMpPlayerHStrings": "D_8015E87C",
        "tallyShortLabels": "D_8015E948", "tallyStatsHeading": "D_8015E95C",
        "Title2Native_80101E50": "memcmp", "Title2Check_2C08": "Title2CardCheck_2C08",
        "Title2QueryCallback_27E0": "Title2SaveFinished_27E0", "title2Word_8015CCC8": "D_8015CCC8",
        "Title2Native_800B0B88": "SaveVerifyData", "Title2Native_800B0BE0": "SaveMemoryCardLoaded",
        "title2CardSize_80122024": "D_80122024", "Title2Callee_35C4": "Title2StartCardLoad_35C4",
        "Title2Native_800A86B4": "TextSpriteInitialize", "Title2Native_80062D10": "InterfaceSetMode",
        "D_8012D6AC": "gMpGameInfo",
    },
    "MOVIE": {
        "gDecodedDataBufferIndex": "D_8014AF0C",
        "gMovieColorMode": "D_8014AF20",
        "gDecodedDataBuffer": "D_8014AEFC",
        "gRingBufferNumSectors": "D_8014AF04",
        "gRingBuffer": "D_8014AEF0",
        "gMustStartStreamingFlag": "D_8014AF1E",
        "gPauseFlag": "D_8014AF1C",
        "gLoopFlag": "D_8014AF1D",
        "gEndOfMovieFlag": "D_8014AF1B",
        "gStartOfMovieFlag": "D_8014AF19",
        "gMovieJustOpenedFlag": "D_8014AF18",
        "gPartlyDecodedDataBufferIndex": "D_8014AF08",
        "gUserSpecifiedBufferSizeRemaining": "D_8014AEE8",
        "gUserSpecifiedBufferRemaining": "D_8014AEE4",
        "gEndOfMovieCallbackFunction": "D_8014AEE0",
        "gEndFrameNumber": "D_8014AEDC",
        "gMovieMinYOnScreen": "D_8014AED8",
        "gMovieMinXOnScreen": "D_8014AED4",
        "gMovieOpenFlag": "D_8014AF10",
        "gMovieFile": "D_8014AED0",
        "movieStreamWord": "D_8014AEDC",
        "movieCdErrorText": "D_80146978",
        "moviePausedFlag": "D_8014AF1C",
        "moviePauseDisplay": "EGSFileStreamPause",
        "moviePauseStream": "StSetMask",
        "movieSyncStream": "StClearRing",
        "movieStopInput": "MoviePause",
        "movieStopStream": "StUnSetRing",
        "movieClearDecoder": "DecDCTReset",
        "movieClearOutput": "DecDCToutCallback",
        "movieState": "D_8014AED0",
        "movieFreeState": "EGSFileClose",
        "movieResyncStream": "StClearRing",
        "movieStateWord": "D_8014AED0",
        "movieFlag1E": "D_8014AF1E",
        "movieFlag1C": "D_8014AF1C",
        "movieFlag1B": "D_8014AF1B",
        "movieFlag1A": "D_8014AF1A",
        "movieFlag19": "D_8014AF19",
        "movieRewindStream": "movieResetStreaming",
        "movieRewindComplete": "MovieClose",
        "gMovieFrameNumber": "D_8014AF14",
        "gPartlyDecodedDataBuffer": "D_8014AEF4",
    },
}

for bank in ("MENU", "MENU2"):
    ALIASES[bank].update(dict.fromkeys(("MenuGlobal_80117688", "menuBase_80117688", "menuPacketBase",
                                        "MenuGlobal_80114920", "menuHeap_30C8"), "D_80117688"))
