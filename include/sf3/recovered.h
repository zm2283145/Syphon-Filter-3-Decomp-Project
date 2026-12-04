#ifndef SF3_RECOVERED_H
#define SF3_RECOVERED_H

#include <stddef.h>
#include <stdint.h>

/* Bounded field views for the confirmed shared routines. Field and local
 * names are authored descriptions; the original source names are unknown. */
typedef uint32_t SfAddress;

typedef struct SfCameraDisplayView {
    SfAddress display;
} SfCameraDisplayView;

typedef struct SfCameraDisplayPacketView {
    uint8_t unknown_00[6];
    uint16_t flags;
} SfCameraDisplayPacketView;

typedef struct SfCameraPathPoint {
    int16_t x, y, z, w;
} SfCameraPathPoint;

typedef struct SfHogHandleView4 SfHogHandleView4;
typedef struct SfSpriteRecord44 { uint32_t word[11]; } SfSpriteRecord44;

int32_t CameraDisplay(const SfCameraDisplayView *camera, uint32_t enabled);
void GameCameraDisplay(const SfCameraDisplayView *camera, uint32_t flags);
void SF3FOG_GenericNoOp(void);
void SF3FOG_Africa2ClearState(void);
void SF3FOG_Africa1GatedCall(void);
void SF3FOG_Jungle3SetFlagIfZero(const uint8_t *input);
void SF3FOG_Jungle3GatedVectorCall(uint8_t *input);
uint32_t EGSHogGetBlockByName(SfHogHandleView4 *handle, const char *name,
                              uint32_t *output);
uint32_t EGSTextureCreate(SfSpriteRecord44 *texture);

void a_prim(uint32_t *primitive, uint32_t *head);
void AddPrim(uint32_t *primitive, uint32_t *head);
void EGSDisplayBuildPoly3F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2);
void EGSDisplayBuildPoly3G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t color1,
                           uint32_t color2);
void EGSDisplayBuildLineG(uint8_t *packet, uint32_t color0, uint32_t xy0,
                          uint32_t color1, uint32_t xy1);
void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0,
                          uint32_t xy1);
void EGSDisplayBuildTile1(uint8_t *packet, uint32_t color, uint32_t xy);
void EGSDisplayBuildPoly3FT(uint8_t *packet, uint32_t color, uint32_t xy0,
                            uint32_t uv0, uint32_t xy1, uint32_t uv1,
                            uint32_t xy2, uint32_t uv2);
void EGSDisplayBuildPoly4F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3);
void EGSDisplayBuildPoly4FTrans(uint8_t *packet, uint32_t color, uint32_t xy0,
                                uint32_t xy1, uint32_t xy2, uint32_t xy3,
                                uint32_t blend_mode);
void EGSDisplayBuildPoly4G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3,
                           uint32_t color1, uint32_t color2, uint32_t color3);
void EGSMiscMemset(uint32_t *dest, uint32_t value, uint32_t size);
void EGSMiscBitCopy(uint8_t *destination, const uint8_t *source, int32_t bits);
int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *left,
                                                const int32_t *right,
                                                int32_t *output);
uint32_t EGSGeometry_GetDistancePoint2Plane(const uint32_t *point,
                                           const uint32_t *plane,
                                           uint32_t *output);
uint32_t SaveVerifyData(const uint32_t *data);
int32_t GetHighestSetState(const uint8_t *flags, int32_t count);
int32_t iJoystickGobjIsInRegularOrFallingRunAnimation(uint8_t *object);
int32_t JoystickGobjIsStrafeKeyPressedAndInPureStrafe(const uint8_t *object);
int32_t JoystickGobjIsInRetreat(const uint8_t *object);
int32_t JoystickGobjIsInFullRetreat(const uint8_t *object);
int32_t JoystickGobjIsInFastWalkBack(const uint8_t *object);
int32_t iJoystickGobjShouldAllowTurning(const uint8_t *object);
int32_t JoystickIsDirInputDeactivated(const uint8_t *object);
void iGameCameraScriptedCamCollapsePathToSinglePoint(uint8_t *path,
                                                     int32_t count);
void getClosestEquivalentAngle(int32_t angle, int32_t reference, int32_t *output);
uint32_t ssDATAIsEqual(uint16_t value);
uint32_t ssTHISIsEqual(uint16_t value);
void ssGobjSetActivationDist(int16_t index, uint32_t distance);
extern uint32_t sf3_script_data_word;
extern uint32_t sf3_script_this_word;
void iTextAnimateStringOff(uint8_t *node);
void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x,
                           uint16_t *y);
int32_t GTEMath_VectorNormal(const uint32_t *input, uint32_t *output);
int32_t EGSMathFIXMul(int32_t left, int32_t right);
int32_t EGSMathFIXDiv(int32_t numerator, int32_t denominator);
int32_t rsin(int32_t value);
int32_t rcos(int32_t value);
uint32_t EGSMath_ValueTan(int32_t value, int32_t *output);
int32_t EGSMathArccos(int32_t value);
uint32_t EGSMemAvail(void);
typedef struct SfDebugFlagView {
    uint8_t unknown_00[2], flag_02;
} SfDebugFlagView;
uint32_t EGSDebugInit(uint32_t value);
extern SfDebugFlagView sf3_debug_flags;
uint32_t EGSDeviceCounterInitSystemClock(void);
extern uint32_t sf3_clock_counter_word;
extern SfAddress gCounterCallbackList;
extern uint8_t gIsCounterCallbackCodeInProgress;
extern uint8_t sf3_clock_callback_entry[];
SfAddress VSyncCallback(SfAddress callback);
SfAddress FindFreeCallback(void);
extern uint8_t sf3_callbacks_initialized;
extern uint32_t gCallbackArray[][4];
uint32_t EGSDeviceCounterSetPeriodicCallback(SfAddress callback, uint32_t value,
                                           SfAddress *output);
uint32_t EGSDeviceGraphicsGetDrawingEnvironment(SfAddress *output);
extern uint8_t GsDRAWENV[];
uint32_t EGSDeviceCdInit(void);
typedef struct SfGraphicsDimensionsView {
    uint8_t unknown[2];
    uint16_t width;
    uint16_t height;
} SfGraphicsDimensionsView;
extern SfGraphicsDimensionsView sf3_graphics_dimensions;
extern uint32_t sf3_graphics_color_mode;
int32_t EGSDeviceGraphicsReInit(int32_t width, int32_t height, uint32_t mode);
int32_t EGSDeviceGraphicsSetColorMode(uint32_t mode);
uint32_t EGSDeviceGraphicsGetColorMode(uint32_t *output);
int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height);
uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width, uint16_t *height);
void EGSMemInit(SfAddress top);
void EGSMemRegisterVariableOverlayEnd(SfAddress end);
SfAddress EGSMemMalloc(int32_t request);
void EGSMemFree(SfAddress cursor);
void EGSMemSetHeap(SfAddress address);
SfAddress EGSMemGetHeap(void);
void FileCloseFog(void);
uint32_t EGSFileGetBufferSize(const uint8_t *file, uint32_t *size);
int32_t EGSFileClose(SfAddress *file);
SfAddress FindFreeFile(void);
int32_t EGSFileStreamPause(int32_t mode);
void snd_SetGlobalExcite(int32_t value);
int32_t snd_GetGlobalExcite(void);
void SysSetMusicExciteLevel(uint8_t value);
void SysUpdateMusicExciteLevel(int32_t target);
void UnpauseTerrainStream(void);
uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output);
void iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output);
uint32_t *TransMatrix(uint32_t *matrix, const uint32_t *translation);
uint8_t *TransposeMatrix(const uint8_t *source, uint8_t *output);
uint32_t *ApplyMatrixLV(const uint8_t *matrix, const uint32_t *input,
                        uint32_t *output);
typedef struct SfGsMatrixWords32 {
    uint32_t words[8];
} SfGsMatrixWords32;
typedef struct SfGsCoordinate80 {
    uint32_t flags00;
    SfGsMatrixWords32 matrix04;
    uint32_t opaque36[9];
    SfAddress parent72;
    SfAddress child76;
} SfGsCoordinate80;
extern SfGsMatrixWords32 GsIDMATRIX;
void GsInitCoordinate2(SfAddress parent, SfAddress output_word);
int32_t NPCDeltaToPathPoint(const uint8_t *path, const uint8_t *object,
                            uint32_t index, uint32_t *output);
int32_t NPCPathDeltaToAction(uint32_t unused, const uint8_t *object,
                             const uint32_t *target, uint32_t *output);
int32_t npcIsPosInThisDirection(const int32_t *position,
                                const int32_t *direction,
                                const int32_t *origin);
void iMovementGobjUpdateMovement(uint8_t *object, uint8_t translate,
                                  uint8_t rotate);
int32_t EGSDisplayDeleteMovie(uint8_t *movie);
void EGSDisplayTextOverMovies(uint8_t *display, uint8_t enabled);
void EGSDisplayNoSort(void);
int32_t EGSDisplayFogOn(uint8_t *display);
SfAddress EGSDisplayGetPointSector(const uint8_t *display,
                                   const int32_t *position);
SfAddress EGSDisplayGetHMDSector(const uint8_t *display, const uint8_t *hmd);
void EGSDisplaySetScreenWashOutBrightness(uint8_t *display, uint8_t brightness);
void EGSDisplayPointSourceInit(uint8_t *light);
void EGSDisplayPointSourceFrame(uint32_t *light, SfAddress frame);
void EGSDisplayPointSourceParams(uint8_t *light, int16_t scale, uint32_t color);
uint32_t EGSDisplayPointSourceOn(uint32_t *light);
uint32_t EGSDisplayPointSourceOff(uint32_t *light);
extern SfAddress sf3_point_source_head;
void EGSDisplayFlashlightParams(uint32_t *light, uint32_t red,
                                uint32_t green, uint32_t blue);
void EGSDisplayFlashlightFrame(uint32_t *light, SfAddress frame,
                               uint8_t enabled);
void EGSDisplaySetCollideXZ(uint32_t collide, uint32_t fine);
void EGSDisplaySetCollideY(uint16_t collide);
SfAddress GameCameraGetPrimaryGobj(const uint8_t *camera);
uint8_t *iGameCameraFindFixedCamListEntry(const uint8_t *camera, uint32_t mode,
                                          const uint8_t *frame, SfAddress wanted);
void GameCameraRequestCut(uint8_t *camera);
void GameCameraSetCollision(uint8_t *camera, uint8_t collision);
void PhysicsGobjDampenRotation(const uint8_t *object, uint32_t coefficient);
uint32_t iInterpColor(uint32_t from_color, uint32_t to_color,
                      int32_t duration, int32_t phase);
void iUseUpdateStringData(uint8_t *data, int32_t index);
void iPickupUpdateData(uint8_t *data, int32_t index);
int32_t snd_RegisterXABlockWithLoc(uint8_t *state, SfAddress block);
uint8_t *CdIntToPos(int32_t sector, uint8_t *position);
int32_t CdPosToInt(const uint8_t *position);
uint8_t *snd_CDLongToPos(uint32_t sector, uint8_t *position);
int32_t snd_CDPosToLong(const uint8_t *position);
void snd_MuteMIDIChannel(uint8_t *state, uint32_t channel);
void snd_UnmuteMIDIChannel(uint8_t *state, uint32_t channel);
void iGameCameraScriptedCamGetMidPoint(const int16_t *left,
                                       const int16_t *right, int16_t *output);
void iGameCameraScriptedCamCreateSplineFromPath(const SfCameraPathPoint *points,
                                               int32_t count,
                                               SfCameraPathPoint *out,
                                               int32_t *out_count);

typedef struct SfOffset4 {
    uint32_t word[4];
} SfOffset4;

typedef struct SfFileSlot {
    uint32_t word[5];
} SfFileSlot;

typedef struct SfCdLocation {
    uint8_t byte[4];
} SfCdLocation;

typedef struct SfCdFileInfo {
    SfCdLocation location;
    uint32_t size;
    uint8_t unknown_08[16];
} SfCdFileInfo;

int32_t fileSetCdLocation(SfFileSlot *file);
int32_t EGSFileRewind(SfFileSlot *file);
void fileCallErrorCallback(int32_t error);
int32_t CdInit(void);
int32_t CdControl(uint8_t command, const SfCdLocation *parameters, uint8_t *result);
int32_t CdRead(int32_t sectors, void *buffer, int32_t mode);
int32_t CdReadSync(int32_t mode, uint8_t *result);
int32_t EGSFileOpen(const char *name, SfAddress *file);
int32_t EGSFileRead(SfFileSlot *file, void *buffer, uint32_t size, uint32_t *read);
SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);

uint32_t EGSMath_VectorGetModulusAndNormalize(const SfOffset4 *vector,
                                             uint32_t *normal);

typedef struct SfAnim {
    uint8_t unknown_00[0x0c];
    SfAddress frame;
    SfAddress bounds;
} SfAnim;

typedef struct SfBounds {
    uint32_t word[8];
} SfBounds;

typedef struct SfFrame {
    uint8_t unknown_00[0x20];
    SfAddress node;
} SfFrame;

typedef struct SfMatrixView32 {
    uint16_t rotation[9];
    uint16_t unknown_12;
    uint32_t translation[3];
} SfMatrixView32;

typedef struct SfVectorWords12 {
    uint32_t word[3];
} SfVectorWords12;

typedef struct SfFrameNode {
    uint8_t unknown_00[0x20];
    SfAddress parent;
    SfAddress next_sibling;
    SfAddress first_child;
} SfFrameNode;

typedef struct SfHog {
    SfAddress header;
} SfHog;

typedef struct SfHogHeader {
    uint8_t unknown_00[4];
    uint32_t block_count;
    uint32_t offsets_offset;
    uint32_t names_offset;
    uint32_t data_offset;
} SfHogHeader;

typedef struct SfHogSectorHeaderView {
    SfHogHeader prefix;
    uint8_t unknown_14[2020];
    int32_t cd_start_sector;
    uint32_t tail_size_word;
} SfHogSectorHeaderView;

int32_t EGSHogOpen_Common(SfAddress file, uint32_t parameter, SfAddress *hog,
                         uint8_t *buffer, uint32_t reserved);
int32_t EGSHogOpenDirectoryOnly(const char *name, uint32_t parameter,
                               SfAddress *header);
int32_t EGSHogOpen(const char *name, uint32_t parameter, SfAddress *hog);
int32_t sf3_hog_open_with_buffer(const char *name, uint32_t parameter,
                                 SfAddress *hog, uint8_t *buffer,
                                 uint32_t reserved);
int32_t sf3_hog_close(SfAddress *hog);
int32_t EGSFileReadHogDirectory(SfFileSlot *file, SfHogSectorHeaderView *header);
extern const char sf3_hog_name_sentinel;
extern uint8_t sf3_hog_store_cd_footer;

typedef struct SfMidiNode {
    uint8_t unknown_00[8];
    uint32_t id;
    SfAddress next;
} SfMidiNode;

void snd_InitLoader(void);
SfAddress snd_FindMIDIBlock(uint32_t id);
SfAddress snd_GetVoiceStatusPtr(uint32_t voice);
void snd_InitVoiceAllocator(void);
uint32_t snd_GetTick(void);
uint32_t snd_GetXAPos(void);
uint32_t snd_IsCurrentTransferComplete(void);
uint32_t snd_PlayingXA(void);
uint32_t SysSoundIsXAPlaying(void);
int32_t SysXAGetQuipID(void);
extern int16_t sf3_xa_quip_id_halfword;
void snd_PauseAllMIDIStreams(void);
void snd_UnpauseAllMIDIStreams(void);
extern uint32_t gPauseMIDIPlayback;
void snd_UnlockEventProcessing(void);
void snd_PauseAllSoundEvents(void);
void snd_UnpauseAllSoundEvents(void);
extern uint32_t sf3_event_processing_lock_word;
extern uint32_t gSEventsPaused;
void snd_SetXACallbackFunction(uint32_t callback, uint32_t argument, uint32_t context);
void SysXASetFrameCB(uint32_t argument);
extern uint32_t sf3_xa_callback_word;
extern uint32_t sf3_xa_callback_argument_word;
extern uint32_t sf3_xa_callback_context_word;
void snd_XAFunctionsNeeded(void);
extern uint8_t sf3_xa_process_tick_entry[];
extern SfAddress sf3_xa_tick_handler_word;
int32_t SysSoundIsXAQueued(void);
extern int32_t sf3_xa_queue_word;
int32_t SysSoundGetMasterVolume(uint32_t index);
extern int8_t sf3_master_volume_bytes[];
void SysFlushXA(void);
void sf3_unprepare_xa_call_view(void);
void SysSoundSetReverbDepth(uint32_t depth, uint32_t value);
void ssSndSetReverb(uint32_t depth, uint32_t value);
void sf3_auto_reverb_call_view(int32_t first, int32_t second, uint32_t third);
void SysSoundSetShootingExciteLevel(void);
void iSndExciteShootCB(void);
void SysSoundSetExciteConstant(uint32_t value);
extern uint8_t sf3_shooting_excite_byte;
extern uint8_t sf3_shooting_excite_clear_entry[];
extern uint32_t gTransfering;
extern SfAddress sf3_sound_transfer_callback;
extern SfAddress sf3_sound_bank_head;
extern SfAddress gMIDIListHead;

typedef struct SfStreamRequestView {
    SfAddress destination;
    uint32_t sector, sectors;
    uint8_t kind, unknown_0d[3];
    SfAddress dispatch;
    SfAddress completion;
    uint32_t context;
    int32_t marker_1c;
} SfStreamRequestView;

typedef struct SfStreamPoolSlotView {
    SfStreamRequestView request;
    int32_t index_20;
} SfStreamPoolSlotView;

void InitStreamRequests(void);
extern SfStreamPoolSlotView sf3_stream_requests[];
extern SfAddress sf3_stream_texture_cache[];
extern uint8_t sf3_stream_texture_cache_base[];
SfStreamRequestView *StreamRequest(SfAddress destination, uint32_t sector,
                                    uint32_t sectors, uint32_t kind,
                                    void (*done)(SfStreamRequestView *),
                                    uint32_t context);
void DataStreamCallback(SfStreamRequestView *request);
SfStreamRequestView *DataStream(SfAddress destination, uint32_t sector,
                                uint32_t sectors, uint32_t context,
                                SfAddress completion);
int32_t StreamOverlay(const char *name, SfAddress destination, uint32_t capacity,
                      uint32_t context, SfAddress completion);
int32_t OpenHogForStreaming(const char *name, SfHogSectorHeaderView *header);
int32_t StreamHogBlock(const char *name, SfAddress destination, uint32_t capacity,
                       uint32_t context, SfAddress completion);
extern uint8_t sf3_stream_overlay;
extern SfAddress sf3_stream_hog_header;
extern uint32_t sf3_stream_hog_sector;

typedef struct SfListNode {
    uint32_t value;
    uint32_t unknown_04;
    SfAddress next;
} SfListNode;

typedef struct SfTextGlyphView {
    uint8_t unknown_00[8];
    int16_t x, y;
    uint8_t unknown_0c[2], width, unknown_0f;
} SfTextGlyphView;

typedef struct SfTextStringView {
    SfAddress glyphs;
    uint32_t unknown_04, deadline_08;
    uint16_t count;
    int16_t anchor_x;
    uint8_t unknown_10[4], flags, unknown_15[3];
    SfAddress next;
} SfTextStringView;

typedef struct SfTextWindowView {
    uint32_t flags;
    uint8_t color[3], unknown_07;
    int16_t x, y, width, height;
    SfAddress background, strings;
} SfTextWindowView;

void FlushStreamReqList(SfAddress *list);
void FlushAllStreamRequests(void);
void iStopCD(void);
void PauseTerrainStream(void);
int32_t StreamLock(void);
void FlushStreamRequests(uint32_t context);
void CheckStreamRequests(int32_t mode);
void FlushedStreamCallback(SfStreamRequestView *request);
int32_t CdControlF(uint8_t command, const uint8_t *parameters);
int32_t CdControlB(uint8_t command, const uint8_t *parameters, uint8_t *result);
int32_t CdSync(int32_t mode, uint8_t *result);
extern int32_t sf3_stream_state[];
extern SfAddress sf3_stream_run_head, sf3_stream_pause_head;
extern SfAddress sf3_current_stream_request;
extern uint8_t sf3_terrain_stream_pause;
extern uint8_t sf3_stream_cd_result[8], sf3_stream_ack_identity[];


typedef struct SfCollisionBoxOwner12 {
    uint32_t opaque_00[2];
    uint32_t pointer_08;
} SfCollisionBoxOwner12;

typedef struct SfCollisionBoxFlags12 {
    uint8_t opaque_00[11];
    uint8_t flags_0b;
} SfCollisionBoxFlags12;

typedef struct SfNpcSlot {
    uint8_t unknown_00[0x0c];
    uint32_t word_0c;
    uint8_t unknown_10[4];
    uint32_t word_14;
    uint8_t unknown_18[4];
    SfAddress flags_owner_1c;
} SfNpcSlot;

typedef struct SfNpcFlags {
    uint8_t unknown_00[0x0c];
    uint32_t flags_0c;
} SfNpcFlags;

typedef struct SfCollisionGobj {
    uint8_t unknown_00[0x0c];
    SfAddress collision_0c;
} SfCollisionGobj;

typedef struct SfCollisionModeRoot {
    uint8_t unknown_00[0x160];
    SfAddress mode_pointer_160;
} SfCollisionModeRoot;

typedef union SfMultiRecord44 {
    uint32_t word[11];
    struct { uint32_t opaque_00; int16_t x,y; uint32_t opaque_08[8],link; } field;
} SfMultiRecord44;

typedef struct SfSprite {
    uint32_t flags;
    uint8_t unknown_04[4];
    uint16_t width;
    uint16_t height;
} SfSprite;

typedef struct SfSpriteMulti {
    int16_t x,y;
    int32_t count;
    uint32_t sprites;
} SfSpriteMulti;

#ifdef SF_PS1_MATCHING
typedef int32_t SfMultiDelta;
#define SF_MULTI_ACCESS(pointer) (pointer)
#define SF_MULTI_SPRITE(pointer) (pointer)
#else
typedef uint32_t SfMultiDelta;
#define SF_MULTI_ACCESS(pointer) ((volatile SfSpriteMulti *)(pointer))
#define SF_MULTI_SPRITE(pointer) ((volatile SfMultiRecord44 *)(pointer))
#endif

#define SF_COBJ_FLAGS(owner) ((SfCollisionBoxFlags12 *)(uintptr_t)((owner)->pointer_08))

typedef signed long long SfLinearWide;
#define SF_LINEAR_PRODUCT(a,b) ((uint32_t)((SfLinearWide)(a)*(SfLinearWide)(b)))
#define SF_LINEAR_READ(p,i) ((p)[i])
#define SF_LINEAR_WRITE(p,i,v) ((p)[i]=(v))

#ifndef SF_PS1_MATCHING
_Static_assert(offsetof(SfAnim, bounds) == 0x10, "animation bounds offset");
_Static_assert(offsetof(SfFrame, node) == 0x20, "frame node offset");
_Static_assert(sizeof(SfMatrixView32) == 32 && offsetof(SfMatrixView32, translation) == 20,
               "matrix view layout");
_Static_assert(sizeof(SfVectorWords12) == 12, "vector view size");
_Static_assert(offsetof(SfFrameNode, first_child) == 0x28, "frame first-child offset");
_Static_assert(offsetof(SfHogHeader, block_count) == 4, "archive block count offset");
_Static_assert(offsetof(SfHogSectorHeaderView, cd_start_sector) == 0x7f8, "archive CD sector offset");
_Static_assert(offsetof(SfHogSectorHeaderView, tail_size_word) == 0x7fc, "archive sector tail offset");
_Static_assert(sizeof(SfHogSectorHeaderView) == 2048, "archive sector view size");
_Static_assert(offsetof(SfMidiNode, id) == 8, "MIDI node ID offset");
_Static_assert(offsetof(SfMidiNode, next) == 12, "MIDI node next offset");
_Static_assert(offsetof(SfStreamRequestView, completion) == 0x14, "stream completion offset");
_Static_assert(offsetof(SfStreamRequestView, context) == 0x18, "stream context offset");
_Static_assert(offsetof(SfStreamRequestView, dispatch) == 0x10, "stream dispatch offset");
_Static_assert(offsetof(SfStreamRequestView, marker_1c) == 0x1c, "stream marker offset");
_Static_assert(offsetof(SfStreamPoolSlotView, index_20) == 0x20, "stream slot index offset");
_Static_assert(sizeof(SfStreamPoolSlotView) == 36, "stream slot stride");
_Static_assert(offsetof(SfListNode, next) == 8, "list next offset");
_Static_assert(sizeof(SfTextGlyphView) == 16, "text glyph stride");
_Static_assert(offsetof(SfTextGlyphView, width) == 0x0e, "text glyph width offset");
_Static_assert(offsetof(SfTextStringView, count) == 0x0c, "text count offset");
_Static_assert(offsetof(SfTextStringView, next) == 0x18, "text next offset");
_Static_assert(offsetof(SfTextStringView, deadline_08) == 8, "text deadline offset");
_Static_assert(sizeof(SfTextWindowView) == 24, "text window stride");
_Static_assert(offsetof(SfTextWindowView, strings) == 0x14, "window strings offset");
_Static_assert(offsetof(SfCollisionBoxOwner12, pointer_08) == 8, "collision pointer offset");
_Static_assert(offsetof(SfCollisionBoxFlags12, flags_0b) == 11, "collision flags offset");
_Static_assert(sizeof(SfMultiRecord44) == 44, "multi sprite record size");
_Static_assert(sizeof(SfSpriteMulti) == 12, "multi sprite header size");
_Static_assert(offsetof(SfNpcSlot, flags_owner_1c) == 0x1c, "NPC flags owner offset");
_Static_assert(offsetof(SfNpcFlags, flags_0c) == 0x0c, "NPC flags offset");
_Static_assert(offsetof(SfCollisionGobj, collision_0c) == 0x0c, "collision root offset");
_Static_assert(offsetof(SfCollisionModeRoot, mode_pointer_160) == 0x160, "collision mode offset");
#endif

int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output);
int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame);
int32_t EGSDisplayAddMovie(uint8_t *movie);
int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *output);
int32_t EGSMath_ValueModulus(int32_t value, int32_t period, int32_t *output);
int32_t EGSTextureSetSpriteTransparency(SfSprite *sprite, uint32_t mode);
uint32_t CheckCallback(void);
void GameCameraSetScrimFlag(void *camera, uint8_t flag);
void GameCameraSetScrimFR(void *camera, uint32_t fr);
int32_t EGSGeometry_ReverseTransformPoint(void *point);
int32_t EGSGeometry_ReverseTransformVector(SfOffset4 *input, uint32_t *matrix,
                                            SfOffset4 *output);
int32_t EGSGeometry_VectorGetXZAngleFromZAxis(SfOffset4 *input,
                                               uint32_t *output);
int32_t EGSGeometryFIX_VectorGetAngleFromXZPlane(SfOffset4 *input,
                                                  uint32_t *output);
int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input, int32_t *output);
int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent);
int32_t EGSFrameUpdateNode(SfFrame *frame);
int32_t iEGSFrameUpdateHierarchyAbove(SfFrame *frame);
int32_t EGSFrameRotateLocalYXZ(SfFrame *frame, const void *rotation);
int32_t EGSFrameRotateYXZ(SfFrame *frame, SfFrame *reference,
                          const void *rotation);
int32_t EGSFrameGetOrientation(const SfFrame *frame, const SfFrame *relative,
                                SfVectorWords12 *orientation);
int32_t EGSFrameGetLocalZ(const SfFrame *frame, const SfFrame *relative,
                           SfVectorWords12 *output);
int32_t EGSFrameGetPosition(const SfFrame *frame, const SfFrame *relative,
                            uint32_t *output);
int32_t EGSFrameSetPosition(SfFrame *frame, const SfFrame *relative,
                            const uint32_t *position);
int32_t EGSFrameGetLocalAxes(const SfFrame *frame, const SfFrame *relative,
                              SfVectorWords12 *x, SfVectorWords12 *y,
                              SfVectorWords12 *z);
int32_t EGSFrameGetRotationMatrix(const SfFrame *frame, const SfFrame *relative,
                                   SfMatrixView32 *output);
int32_t EGSFrameGetMatrix(const SfFrame *frame, const SfFrame *relative,
                           SfMatrixView32 *output);
int32_t EGSFrameTransformPoint(const uint32_t *vector, const SfFrame *frame,
                              const SfFrame *relative, uint32_t *output);
int32_t EGSFrameTransformVector(const uint32_t *vector, const SfFrame *frame,
                               const SfFrame *relative, uint32_t *output);
uint32_t EGSMath_MatrixInvert(const SfMatrixView32 *input,
                             SfMatrixView32 *output);
uint32_t EGSMath_VectorApplyReverseMatrix(const uint32_t *vector,
                                          const SfMatrixView32 *matrix,
                                          uint32_t *output);
uint32_t EGSHogGetBlockCount(const SfHog *hog);
int32_t EGSHogGetBlock(const SfHog *hog, int32_t index, SfAddress *block);
int32_t EGSHogGetBlockSize(const SfHog *hog, int32_t index, uint32_t *size);
int32_t EGSHogGetIdByName(SfHog *hog, const char *name);
int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name);
int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size);
uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output);
uint32_t TextComputeChecksum(const uint8_t *text);
int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner, uint32_t unused_1,
                                uint32_t unused_2, uint8_t enable_bit_1,
                                uint8_t enable_bit_2);
int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner);
void SpriteSetMultiXY(SfSpriteMulti *multi, int32_t x, int32_t y);
void SpriteDestroyMulti(SfSpriteMulti *multi);
int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input,
                                                    uint32_t *output);
int32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const int32_t *input, uint32_t *output);
uint32_t ObjectHelicopterPartsCheck(uint32_t unused, int32_t part);
void NPCUninitSlot(SfNpcSlot *slot);
uint32_t CollisionGobjSetMode(const SfCollisionGobj *gobj, const uint8_t *mode);
void ObjectSoundBlockInit(uint32_t *block);
uint32_t Textstrlen(const uint8_t *text);
uint32_t EndFlash(uint8_t *display);
void EGSCameraSetReferenceAnim(uint8_t *camera, uint8_t *animation);
int32_t EGSDisplaySetFogColor(uint8_t *state, const uint8_t *color);
void EGSDisplaySetTerrainFog(uint32_t first, uint32_t second);
extern uint32_t sf3_terrain_fog_word;
void EGSHAnimationInit(void);
extern uint8_t sf3_hanimation_records[];
void EGSDisplayRegisterLevel(uint32_t value);
extern uint32_t sf3_registered_level_word;
uint32_t EGSDisplayGetHAWithType(const uint8_t *owner, int32_t type);
uint32_t EGSDisplayGetHA(const uint8_t *owner, int32_t type);
uint8_t *EGSDisplayHAGetHipMotionArray(const uint8_t *owner);
int32_t EGSDisplayHAStop(uint8_t *owner, int32_t selector);
uint32_t ReadVarLen(const uint8_t *data, uint32_t *length);
void snd_ResetControllers(uint8_t *state);
void EGSDisplayFlashlightInit(uint32_t *light);
uint32_t GetTPage(int32_t texture_mode, int32_t blend_mode,
                  int32_t x, int32_t y);
void SpriteInit(uint8_t *sprite, int32_t count);
void snd_ToneOwnerProc(uint32_t tone, uint8_t *owner, int32_t event);
void iDamageGetDir(const int32_t *source, const uint8_t *object,
                   int32_t *output);
uint32_t DamageSetDamagedCallback(uint32_t callback_word);
uint32_t DamageSetDestroyedCallback(uint32_t callback_word);
extern uint32_t sf_damage_damaged_callback_word;
extern uint32_t sf_damage_destroyed_callback_word;
void DamageInit(void);
extern uint8_t sf3_damage_zero_byte;
extern uint8_t sf3_damage_sixteen_byte;
void TextSpriteInitialize(uint8_t *sprites, uint32_t count);
void ShadowCalculateProjectionMatrixTranslation(const uint8_t *shadow,
                                                 uint8_t *projection);
int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right);
int32_t GetFuzzyDistancePoint2Point(const int32_t *left,
                                    const int32_t *right);
int32_t InterfaceSetRadarWorldRadius(int32_t radius);
/* Minimum four-byte linked view; the full storage declaration is unknown. */
extern int16_t sf3_radar_scale[];
void iPlaceString(SfTextStringView *string);
void iMoveString(SfTextStringView *string, int32_t x, int32_t y);
void iMaybeTextUpdate(void);
extern uint32_t gSystemTick[], mNextUpdate;
extern uint8_t sf3_text_update_entry[];
int32_t SysIsPaused(void);
extern uint32_t sf3_system_state;
extern uint8_t gSysHaltState, gLevelReady;
void SysSaveScreen(uint32_t value);
void SysReallyHalt(void);
void SysHalt(uint32_t state);
void SysStartLevel(void);
void LevelDoRestart(void);
void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death);
extern SfAddress sf3_level_timer_target_word;
uint32_t LevelGetModel(uint32_t value, uint32_t *output);
extern SfAddress sf3_level_permanent_hog_word;
void LevelRemoveContactMeiXingMsgForRadio(void);
extern uint8_t sf3_level_contact_message_byte;
void iLevelAddingObjectiveMsgDelayedByXA(void);
extern uint8_t sf3_level_objective_delay_byte;
void SysStatePush(uint32_t state);
void SysStatePop(void);
extern uint32_t mSystemStateDepth, mSystemStateStack[];
void iSysStartState(uint32_t state, uint32_t entering);
void RestoreIRMode(void);
extern uint8_t gCameraArray[];
void EGSDisplayInfraredOn(uint8_t *display, uint32_t mode);
void EGSDisplayInfraredOff(uint8_t *display);
void EGSDisplayRegisterInfraredModel(uint32_t model);
extern uint32_t sf3_infrared_active, sf3_infrared_model;
void EGSHMDSetAnimationFinishedCallback(SfAddress callback);
extern SfAddress mEGSHMDAnimationFinishedCallback;
int32_t EGSDisplayHMDSortOffset(const uint8_t *camera, const uint8_t *display);
void ParticleInitLifeColorNoInfrared(uint32_t life, uint32_t color);
void ParticleInitLifeColor(uint32_t life, uint32_t color);
void ParticleInitDirectionZero(void);
extern uint32_t sf3_particle_life_color_word0, sf3_particle_life_color_word1;
extern uint32_t sf3_particle_life_color_word2, sf3_particle_life_color_word3;
extern uint32_t sf3_particle_direction_word0, sf3_particle_direction_word1;
extern uint32_t sf3_particle_direction_vector[];
typedef struct SfParticleAngleView {
    uint16_t half_00, half_02;
    uint32_t word_04;
} SfParticleAngleView;
extern SfParticleAngleView sf3_particle_angle;
void ParticleInitAngle(uint32_t first, uint32_t second, uint32_t third);
typedef struct SfHmdRequestStateView {
    uint8_t unknown_00[40];
    uint32_t flags_28;
} SfHmdRequestStateView;
typedef struct SfHmdRequestView {
    uint8_t unknown_00[8], flags_08, unknown_09[7];
    SfAddress state_10;
    uint32_t unknown_14;
    SfAddress pointer_18;
    uint32_t unknown_1c[2];
    SfAddress pointer_24;
} SfHmdRequestView;
void EGSDisplayRequestAnimateHMD(SfHmdRequestView *display);
void EGSDisplayAnimateHMD(SfHmdRequestView *display);
void EGSDisplayPacketAreaFree(void);
extern uint32_t sf3_packet_area_word0, sf3_packet_area_word1;
extern uint32_t sf3_packet_area_reserved, sf3_packet_area_base;
extern uint32_t sf3_packet_area_current;
int32_t DrawSync(int32_t mode);
void SysStall(const char *name, uint32_t unused, SfAddress callback);
void SysStallCheck(void);
void StallOverlayCallback(void);
void StallFadeCallback(void);
extern uint8_t gStallLoaded, gStallFaded;
extern int16_t gStallTicks;
extern SfAddress gStallCallback;
extern char gStallName[];
extern const char sf3_stall_name_format;
/* The selected address view aliases the streaming base in these builds. */
extern uint8_t sf3_stall_selected_texture_cache[];
uint32_t InterfaceSetMode(uint32_t first, uint32_t second);
void InterfaceSetDoneCallback(uint32_t first, SfAddress callback);
void SysPauseXA(uint32_t value);
int32_t sprintf(char *destination, const char *format, ...);
char *strcpy(char *destination, const char *source);
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback);
void SysLoadOverlay(const char *name, uint8_t *destination, uint32_t third);
void SysLoadTextureCacheOverlay(char *name, uint32_t flags);
extern char sf3_texture_overlay_name[];
typedef struct SfCameraFlagsView {
    uint8_t unknown_00[6];
    uint16_t flags;
} SfCameraFlagsView;
void iSysFinallyPause(void);
extern SfCameraFlagsView sf3_pause_camera, sf3_pause_second_camera;
extern uint8_t gMultiPlayerFlag;
extern SfAddress sf3_pause_title_display;
void InterfaceForceOff(uint32_t first, uint32_t second);
void sf3_pause_object_mode(SfAddress object, uint32_t mode);
void EGSDeviceControllerVibrate(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
void SysStopAllSongs(void);
void SysStopSound(void);
void iSysCloseWindows(void);
extern int32_t mDemoWin;
typedef struct SfSystemMessageView {
    uint8_t unknown_00[12];
    uint32_t event;
} SfSystemMessageView;
void SysScriptEvent(const SfSystemMessageView *message);
void ScriptEvent(uint32_t first, uint32_t second);
typedef struct SfSystemMessageQueueView {
    int32_t count;
} SfSystemMessageQueueView;
typedef struct SfSystemMessageCursorView {
    uint8_t unknown_00[4];
    uint16_t type, priority;
} SfSystemMessageCursorView;
typedef struct SfSystemMessageSlotView {
    uint16_t type, priority;
    uint32_t first, second;
    uint32_t argument0, argument1, argument2, argument3;
} SfSystemMessageSlotView;
typedef void (*SfSystemMessageDispatch)(SfSystemMessageSlotView *);
typedef void (*SfSystemMessagePrepare)(SfSystemMessageSlotView *, uint32_t,
                                       uint32_t, uint32_t, uint32_t);
typedef void (*SfSystemMessageObjectDispatch)(SfSystemMessageSlotView *,
                                              uint32_t, SfAddress, uint32_t);
typedef struct SfSystemDispatchView {
    uint32_t unknown_00;
    SfSystemMessageDispatch dispatch;
    SfSystemMessagePrepare prepare;
} SfSystemDispatchView;
typedef struct SfSystemTablePointerView {
    uint32_t unknown_00;
    SfAddress table;
} SfSystemTablePointerView;
extern uint8_t sysMsgQueue[];
/* This payload view aliases the queue address plus its four-byte header. */
extern SfSystemMessageSlotView sf3_sys_messages[];
extern SfSystemDispatchView sysTable[];
extern uint8_t *gameObjectsInfo;
extern int32_t gLevelGameObjCount;
int32_t LevelGetGameObjectMatrix(int32_t index, SfMatrixView32 *output);
void ResetProbTimers(void *state);
uint8_t *CdLastPos(void);
uint8_t *SpriteFootFxTextureGet(int index);
extern SfAddress *gGobjArray;
extern SfSystemMessageObjectDispatch gDispatchFunctions[];
typedef struct SfDispatchWord20View {
    uint8_t unknown_00[20];
    uint32_t word_14;
} SfDispatchWord20View;
void SYSRelocInit(void);
void SysCopyMsgQueue(uint8_t *input, uint8_t *output);
extern uint8_t gInEOLState;
void EGSMiscMemcpy(void *destination, const void *source, uint32_t words);
typedef struct SfRectangleView {
    int16_t x, y, width, height;
} SfRectangleView;
typedef union SfRectangleWords8View {
    SfRectangleView rectangle;
    uint32_t word[2];
} SfRectangleWords8View;
typedef struct SfDrawMove24View {
    uint8_t unknown_00[3], length;
    uint32_t word[5];
} SfDrawMove24View;
#ifndef SF_PS1_MATCHING
_Static_assert(sizeof(SfRectangleWords8View) == 8, "rectangle word view size");
_Static_assert(sizeof(SfDrawMove24View) == 24
               && offsetof(SfDrawMove24View, length) == 3
               && offsetof(SfDrawMove24View, word) == 4, "draw-move packet view");
#endif
void SetDrawMove(SfDrawMove24View *packet,
                 const SfRectangleWords8View *rectangle, int32_t x, int32_t y);
extern uint32_t sf_video_mode_word;
uint32_t GetVideoMode(void);
void SysChangeLevel(int32_t level, uint32_t no_continue, uint32_t pushing);
extern const SfRectangleView sf3_change_clear_rectangle;
extern uint32_t gContinueLevel[];
extern int16_t sf3_level_index[];
extern const SfAddress sf3_level_names[];
extern SfAddress gLevelStartHeap[], gLevelPostSoundHeap[];
extern uint8_t sf3_heap_origin[];
/* This incomplete address view reuses the canonical multiplayer byte. */
extern uint8_t sf3_change_multiplayer[];
extern const char sf3_change_fog_primary, sf3_change_fog_secondary;
extern const char sf3_change_fog_format[], sf3_change_sound_format[];
extern const char sf3_change_overlay_name[];
void ClearImage(const SfRectangleView *rectangle, uint32_t red,
                uint32_t green, uint32_t blue);
int EGSFileOpenFog(const char *name);
void sf3_change_init_sound(const char *name, uint32_t second,
                           uint8_t *opaque, uint32_t fourth);
void sf3_change_clear_heap(SfAddress heap);
void TextInitialize(uint32_t value);
extern const SfOffset4 sf3_text_camera_defaults;
extern uint8_t sf3_text_camera_parameter;
extern uint32_t mCurSpriteIndex, mCurStringIndex;
extern SfAddress mPersistentText;
extern SfTextStringView mStringCache[];
extern uint8_t mTextSpriteCache[];
void EGSCameraCreate(uint32_t first, const SfOffset4 *defaults, uint32_t third,
                     uint8_t *fourth, uint32_t fifth, uint32_t sixth,
                     uint32_t seventh, SfAddress *output);
uint32_t SysGetMovieStatus(void);
extern uint8_t sf3_movie_status_bytes[4];
void SysStopMovie(void);
/* Authored static call roles; no callback name or runtime image is recovered. */
void sf3_save_screen_selected(uint32_t value);
void sf3_save_screen_default(uint32_t value);
void EGSDisplayQueueInterrupt(SfAddress callback, uint32_t first, uint32_t second);
void SysPostMessage(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3,
                    uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7);
extern SfTextWindowView mWindowList[];
extern SfAddress gTextCamera;
static __inline__ SfTextWindowView *sf3_text_window_for_index(uint32_t index)
{
    if (index >= 8)
        return 0;
    return &mWindowList[index];
}
void TextSetWindowJustification(uint32_t index, int32_t justification);
void TextSetWindowMini(uint32_t index, uint32_t mini);
void TextSetWindowColor(uint32_t index, uint32_t color0, uint32_t color1,
                        uint32_t color2);
uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet);
uint32_t iTextRemoveWindow(SfTextWindowView *window);
uint32_t TextRemoveWindow(uint32_t index);
uint32_t TextRemoveWindowNow(uint32_t index);
void iTextRemoveString(SfTextStringView *string);
void iTextDeleteString(SfTextStringView *string);
int32_t EGSDisplayDeletePoly(SfAddress camera, uint8_t *packet);
int32_t EGSDisplayDeleteChar(uint8_t *display, uint8_t *object);
int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object);
int32_t EGSDisplayDeleteSprite(uint8_t *display, uint8_t *object);
uint32_t NPCGetGeneratorNumRemaining(uint32_t index);
void NPCDisableGenerator(uint32_t index);
void NPCSetGeneratorMaxActive(uint32_t index, uint32_t maximum);
void npcSetupHooks(int32_t index, SfAddress first, SfAddress second,
                   SfAddress third);
void npcCrouchRelease(const uint8_t *input);
void NPCFlashlightToggle(void);
SfAddress NPCSetDeactivateCallback(SfAddress callback);
SfAddress NPCCombatModeCallback(SfAddress callback);
void NPCDamagedByPC(void);
int32_t npcReturnFirstEnemyNPCID(SfAddress object);
void PlayerClearNoFallFlag(void);
void iCollisionGobjGetLowCeilingBox(void *gobj, void **out);
int32_t TextAddWindow(int32_t x, int32_t y, int32_t width, int32_t height);
void iTranslateString(uint8_t *node, int32_t dx, int32_t dy);
int32_t imovementGobjIsFrozen(const uint8_t *object, const uint8_t *movement);
int32_t iObjectRestorePosition(uint32_t unused, const uint8_t *saved,
                                int32_t *output);
void MovementGobjRegisterCharacterFacing(const uint8_t *object,
                                           const SfOffset4 *direction);
int32_t iSniperGetHighestSetMode(const uint8_t *state);
uint32_t SniperModeHasCursor(const uint8_t *owner);
uint32_t SniperModeHasZoomScope(const uint8_t *owner);
uint32_t SniperModeHasScope(const uint8_t *owner);
void JoystickDirInputDeactivate(const uint8_t *object, uint32_t value,
                                  uint8_t state);
void iJoystickUpdateLookState(const uint8_t *object);
uint32_t JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(
    const uint8_t *object);
uint32_t MovementGobjGetPivotPointHeightAboveLowestPoint(const uint8_t *object);
void PickupSetDataIDs(uint32_t packed, uint16_t *bit6, uint16_t *data_id);
uint32_t MovementBasicInfoReset(uint32_t *movement,
                                const SfOffset4 *initial);
uint32_t MovementBasicInfoUpdateCurrent(uint32_t *movement);
int32_t movementGobjIsStopMoving(uint8_t *object);
int32_t movementGobjIsStopMovingAndRotating(uint8_t *object);
uint32_t TextSetStringSpeed(uint32_t ticket, uint32_t speed);
uint32_t MovementBasicInfoUpdate(uint32_t *movement,
                                 const SfOffset4 *position);
int32_t GameVelocityToMilesPerHour(int32_t value);
void SYSGameInit(void);
int32_t GameSysIsTime(uint32_t start, uint32_t duration);
void GameSysTableHook(void);
void GameSysFrameInit(void);
int32_t snd_GetDopplerPitchMod(int32_t value);
uint32_t IsWideDoor(const uint8_t *gobj);
void npcForcePath(uint8_t *npc, uint8_t path);
uint32_t WeaponNumAvailable(const uint8_t *owner);
uint32_t iBonesModGetSkeletonState(uint8_t a0, uint8_t a1, uint8_t a2,
                                   uint8_t a3, uint8_t a4, uint8_t a5);
void BFSet(uint32_t *destination, const uint32_t *source, int32_t bit);
uint32_t BFCompNZ(const uint32_t *left, const uint32_t *right, int32_t bit);
uint32_t BFCompEQ(const uint32_t *left, const uint32_t *right, int32_t bit);
uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node);
void EGSListInit(void);
SfAddress EGSListAdd(SfAddress *list, uint32_t value);
SfAddress EGSListAddToEnd(SfAddress *list, SfListNode *end, uint32_t value);
void EGSListRemove(SfAddress *list, SfListNode *node);
void EGSListFlush(SfAddress *list);
void EGSDisplayFlushCamera(uint8_t *display);
SfAddress EGSListFind(const SfAddress *head, const SfListNode *wanted_node,
                      uint32_t value);
uint32_t GameCameraCurrentModeGetDefaultDistance(const uint8_t *camera,
                                                  uint32_t *output);
uint32_t GameCameraCurrentModeGetDefaultPitchAngle(const uint8_t *camera,
                                                    uint32_t *output);
uint32_t iCASRequest(uint8_t *queue, uint32_t request);
void ObjectSpecialLightDataInit(uint32_t *block, uint32_t a1, uint32_t a2,
                                uint32_t a3);
void iMovementInfoInitPathInfo(uint32_t *movement);
void iFaceCollisionClearOutTempProximityBits(uint8_t *face);
void iCollisionAugmentBox(const int32_t *delta, uint32_t *box);
void FriendlyInit(void);
void CollisionClearFakeFaces(const uint8_t *object);
void CollisionGetHumanSphereCenter(const uint8_t *gobj, int32_t y_offset,
                                   int32_t *center);
uint16_t DecDCTBufSize(const uint16_t *header);
int32_t MovieSetStreamBufferNumSectors(int32_t sector_count);
void MovieResync(void);
int32_t MovieRewind(void);
int32_t funcEvSpIOE(void);
int32_t funcEvSpError(void);
int32_t funcEvSpTimeout(void);
int32_t funcEvSpNewcard(void);
int32_t funcEvSpIOEx(void);
int32_t funcEvSpErrorx(void);
int32_t funcEvSpTimeoutx(void);
int32_t funcEvSpNewcardx(void);
int32_t UserFuncComplete(void);
void MemCardInit(void);
void DecDCTout(void);
void DecDCToutCallback(uint32_t value);
int32_t MovieClose(void);
void DecDCTin(uint32_t *header, uint32_t mode);
void MenuSetPendingStateIfActive(void);
void GSActivateGameObject(const uint8_t *object);
void GSDeactivateGameObject(const uint8_t *object);
void SetNextTickAllowMsgLongText(uint32_t value);
void MenuFunction_01BCC(void);
void MenuFunction_01D20(void);
void MenuFunction_00EEC(const int16_t *rect);
void MenuFunction_01634(int32_t index);
void MenuFunction_01494(int32_t enabled);
void MenuFunction_021D4(void);
void MenuFunction_01BF4(void);
void MenuFunction_00458(void);
void MenuFunction_03A6C(void);
void MenuFunction_06F4C(uint8_t *object);
void iInitializeSave(void);
void iStartFirstLevel(int32_t should_start);
void iExecuteLevel(void);
int32_t iCardWaitForCompletion(void);

#endif
