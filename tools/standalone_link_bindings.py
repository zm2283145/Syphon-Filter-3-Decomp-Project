"""Bank-local storage and symbol views for standalone link closures."""

import title_save_fields

# MAIN startup clears the whole multiplayer record, including the first
# player's flags word that was previously allocated as its own runtime slot.
MAIN_MP_RUNTIME = {"gMpGameInfo": (0x8012D6AC, 0xC4)}
MAIN_MP_FIELDS = {"gMpGameInfo": {"gGameOptionFlags": 8, "mpOptionIndex_8012D738": 140}}

RUNTIME = {
    "TITLE": {
        "mFilenameLetters": (0x80158DE0, 8 * 4),
        "mTitleSelectionCorners": (0x80158EF0, 2 * 32),
        "D_80157650": (0x80157650, 2400),
        "D_80157FB0": (0x80157FB0, 2400),
        "D_80158910": (0x80158910, 1200),
    },
    "TITLE2": {
        "mNewMenu": (0x8015E580, 4),
        # The cold save path pushes modes 0, 8, 13 and 2.
        "mTitleModeStack": (0x8015E590, 4 * 4),
        "mFilenameLetters": (0x8015E0B8, 8 * 4),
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


ALIASES = {
    "MENU": {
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
        "title_055E8": "iLeaveQuery",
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
    },
    "TITLE2": {
        "mMpPositions": "D_8015D12C",
        "title2_07DAC": "iLeaveQuery",
        "title2_07F44": "iLeaveTally",
        "title2_07E3C": "Title2Function_07E3C",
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
