#include <stdint.h>
#include "sf3/scratchpad.h"

#ifdef SF_PS1_MATCHING
/* FORCED (scratch_call_asm): retail runs NPCDeactivate on the scratchpad stack with the argument move and the call
   inside the switch sequence (move a0; jal; nop - C would put the move in the jal delay slot). */
#define NPC_DEACTIVATE_ON_SCRATCHPAD(gobjId)                                    \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                     \
                      "move $4, %0\n\tjal NPCDeactivate\n\t"                 \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                            \
                      : : "r" (gobjId)                                         \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9",  \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",       \
                        "$25", "$31", "memory")
#else
#define NPC_DEACTIVATE_ON_SCRATCHPAD(gobjId) NPCDeactivate(gobjId)
#endif

/*
 * NPCObjDispatch (MAIN 0x80084A48, 2,636 bytes): message handler of the NPC game objects.
 * Messages: 2 init (NPCDispatchInit), 4 deactivate (on the scratchpad stack), 5 activate, 9 action, 12 damage,
 * 24 heard sound / path command / fall, 30 stop XA, 39 save state, 40 restore state (39-entry jump table at
 * 0x8010D5A8). Written for SF3 from the retail disassembly; logic follows the SF2 twin (sf2_npc_obj_dispatch.c,
 * which is register/asm forced and was not copied). SF3 differs from SF2 in the save/restore records.
 *
 * FORCED (see the config row's forced_match; best natural form: size-exact, 69 aligned diff lines, r18 od6.c):
 *   1 frame record 'frame' for the address-taken locals (retail slots mode 16, path 20, pos 24, fallPos 40,
 *     pathMode 56) - gcc reuses block-scope slots and allocates aggregates before address-taken scalars;
 *   2 its unused 12-byte tail (retail frame 104 bytes);
 *   3 scratch_call_asm: NPCDeactivate is called inside the scratchpad stack switch (move/jal/nop/restore);
 *   4 'cleared' single-use temporary + 5 empty asm barrier in the save-record branch (schedules the
 *     '& ~0x20' ahead of the three bitfield masks);
 *   6 'slot' single-use temporary (keeps the generatorSlotID load first);
 *   7 the save record written through a uint32_t view in the generator branch (it is typed NpcSave elsewhere);
 *   8 npc->ai re-read while 'ai' holds it (5 sites), 9 npc->id re-read while 'id' holds it,
 *   10 msg->data1 re-read while 'save' holds it (restore generator branch).
 */

typedef struct NpcVec {
    int32_t x, y, z, pad;
} NpcVec;

typedef struct NpcPathPoint {
    int16_t x, y, z;
    int16_t pad[3];
} NpcPathPoint;

typedef struct NpcFallInfo {
    uint8_t unknown00[0x40];
    uint32_t flags;
    NpcVec position;
    NpcVec previous;
} NpcFallInfo;

typedef struct NpcMotion {
    NpcVec position;
    uint8_t unknown10[0x102 - 0x10];
    uint8_t fallState;
    uint8_t unknown103[0x158 - 0x103];
    NpcFallInfo *fall;
} NpcMotion;

typedef struct NpcFrameHolder {
    uint8_t unknown00[0xC];
    void *frame;
} NpcFrameHolder;

typedef struct NpcCasState {
    uint8_t unknown00[0xC];
    uint8_t action;
} NpcCasState;

typedef struct NpcHealth {
    uint8_t unknown00[8];
    int16_t health;
} NpcHealth;

typedef struct NpcWeaponState {
    uint8_t unknown00[0x24];
    unsigned : 4;
    unsigned aimState : 4;
    unsigned : 14;
    unsigned silent : 1;
    unsigned : 9;
} NpcWeaponState;

typedef struct NpcAiState {
    unsigned pathMode : 4;
    unsigned pathDirection : 2;
    unsigned : 7;
    unsigned stopped : 1;
    unsigned reverse : 1;
    unsigned : 1;
    unsigned timer : 16;
} NpcAiState;

typedef struct NpcAiFlags {
    uint32_t flags;
    uint32_t flags2;
} NpcAiFlags;

typedef struct NpcAi {
    NpcAiFlags f;
    NpcWeaponState *weapon;
    NpcAiState state;
    uint16_t pathStart;
    uint8_t point;
    uint8_t unknown13;
    uint8_t extra[4];
} NpcAi;

typedef struct NpcGobj {
    uint8_t flags0;
    uint8_t unknown01;
    int16_t id;
    uint8_t unknown04[4];
    NpcFrameHolder *anim;
    NpcMotion *motion;
    NpcCasState *cas;
    uint8_t unknown14[4];
    NpcHealth *health;
    NpcAi *ai;
    uint8_t unknown20[7];
    uint8_t flags27;
} NpcGobj;

typedef struct NpcGenInfo {
    uint8_t generator;
    uint8_t path;
    uint8_t variant;
    uint8_t unknown03;
} NpcGenInfo;

typedef struct NpcSaveBits {
    unsigned pathStart : 16;
    unsigned pathMode : 4;
    unsigned pathDirection : 2;
    unsigned reverse : 1;
    unsigned : 1;
    unsigned point : 8;
} NpcSaveBits;

typedef union NpcGenData {
    uint32_t word;
    NpcGenInfo info;
} NpcGenData;

typedef struct NpcSave {
    NpcAiFlags f;
    union {
        NpcSaveBits bits;
        NpcGenInfo gen;
        uint32_t word;
    } u;
    union {
        uint8_t extra[4];
        int32_t pathInfo;
    } v;
} NpcSave;

typedef struct NpcMessage {
    uint16_t id;
    uint16_t unknown02;
    int32_t data0;
    int32_t to;
    void *data1;
} NpcMessage;

typedef struct NpcObjectInfo {
    uint8_t unknown00[0x18];
    int32_t x, y, z;
    uint8_t unknown24[0x4C - 0x24];
} NpcObjectInfo;

typedef struct NpcPlayerInfo {
    uint8_t unknown00[2];
    int16_t id;
} NpcPlayerInfo;

extern NpcGobj **gGobjArray;
extern NpcObjectInfo *gameObjectsInfo;
extern NpcPlayerInfo *gPlayerInfo, *gPlayer2Info;
extern uint8_t gMultiPlayerFlag, npcDeathfallScreamFlag, NPCNumActive;
extern int16_t msggameDamageSenderID, generatorSlotID;
extern NpcGenData genData[];
extern uint8_t *generatorInfo;
extern NpcPathPoint *pathInfo;
extern void (*sf3_npc_hook_first)(NpcGobj *);
extern void (*sf3_npc_hook_third)(NpcGobj *);
extern void NPCDoAction(NpcGobj *);
extern void NPCDoDamage(NpcGobj *);
extern void NPCDispatchInit(NpcGobj *);
extern void NPCSetHearSound(NpcGobj *, int32_t);
extern void NPCDeactivate(int32_t);
extern void NPCActivate(int32_t);
extern void npcCrouchRelease(NpcGobj *);
extern void CASRequestAction(int32_t, int32_t);
extern void SysPlaySong(int32_t, int32_t, NpcGobj *, int32_t);
extern void SysStopGobjXA(int32_t);
extern int32_t NPCCreateGenerator(uint8_t *, int32_t, int32_t, int32_t);
extern void LevelGetPathInfo(int32_t, int32_t *, NpcPathPoint **);
extern void EGSFrameSetPosition(void *, int32_t, NpcVec *);
extern void EGSFrameUpdateHierarchy(void *);

void NPCObjDispatch(NpcMessage *msg)
{
    NpcGobj *npc = gGobjArray[msg->to];
    NpcAi *ai = npc->ai;
    int32_t id = npc->id;
    int32_t argument;
    uint32_t pathData;
    /* FORCED (1, 2): one frame record for the address-taken locals in the retail slot order, plus its unused
       12-byte tail (retail frame is 104 bytes). */
    struct {
        int32_t mode;
        NpcPathPoint *path;
        NpcVec pos;
        NpcVec fallPos;
        int32_t pathMode;
        int32_t unused[3];
    } frame;
    uint32_t flags;

    switch (msg->id) {
    case 9:
        if (!(npc->flags27 & 2)) {
            if ((ai->f.flags2 & 0x40000) && sf3_npc_hook_first)
                sf3_npc_hook_first(npc);
            NPCDoAction(npc);
        }
        ai->f.flags &= ~0x4000;
        break;
    case 12:
        msggameDamageSenderID = msg->data0;
        if ((ai->f.flags2 & 0x40000) && sf3_npc_hook_third)
            sf3_npc_hook_third(npc);
        NPCDoDamage(npc);
        break;
    case 24:
        flags = ai->f.flags;
        if (!(flags & 0x80))
            break;
        argument = (int32_t)msg->data1;
        if (msg->data0 == gPlayerInfo->id || (gMultiPlayerFlag && msg->data0 == gPlayer2Info->id)) {
            if (flags & 1)
                break;
            if (argument == 1)
                ai->f.flags = flags | 0x04000000;
            /* FORCED (8): npc->ai re-read here and below (retail reloads it from the gobj) */
            if ((ai->f.flags2 & 0x200000) && npc->ai->weapon->aimState >= 4)
                break;
            NPCSetHearSound(npc, 5);
        } else if (msg->data0 == id && (ai->f.flags2 & 0x400)) {
            if (argument != 666) {
                LevelGetPathInfo(id, &frame.mode, &frame.path);
                ai->point = argument;
                npc->ai->f.flags |= 0x20800000;
                npc->ai->f.flags &= 0xE7FCFFFF;
                npcCrouchRelease(npc);
                npc->ai->extra[1] = 255;
                ai->f.flags2 &= ~0x400;
                CASRequestAction(id, 115);
            } else {
                NpcFallInfo *fall;

                npc->motion->fallState = 3;
                frame.pos = npc->motion->position;
                frame.pos.y -= 16;
                fall = npc->motion->fall;
                fall->flags = (fall->flags | 0x40) & ~0x80;
                fall->position = frame.pos;
                fall->previous = frame.pos;
            }
            if (npc->cas->action == 6 || argument == 666)
                CASRequestAction(id, 89);
        } else if (argument == 666 && npc->motion->fallState == 5) {
            NpcFallInfo *fall;

            npc->motion->fallState = 3;
            frame.fallPos = npc->motion->position;
            frame.fallPos.y -= 16;
            fall = npc->motion->fall;
            fall->flags = (fall->flags | 0x40) & ~0x80;
            fall->position = frame.fallPos;
            fall->previous = frame.fallPos;
            if (!npc->ai->weapon->silent)
                SysPlaySong(0, 8, npc, 0);
        }
        break;
    case 4:
        NPC_DEACTIVATE_ON_SCRATCHPAD(id);
        break;
    case 5:
        NPCActivate(id);
        break;
    case 30:
        if ((ai->f.flags & 0x80) && (int32_t)ai->f.flags2 < 0 && (ai->f.flags & 2)) {
            SysStopGobjXA(npc->id); /* FORCED (9): re-read, retail lh 2(gobj) */
            npcDeathfallScreamFlag = 0;
            ai->f.flags2 &= 0x7FFFFFFF;
        }
        ai->state.stopped = 1;
        break;
    case 39: {
        uint32_t newFlags;

        if (npc->health->health <= 0)
            break;
        if (ai->point == 255) {
            if (!(ai->f.flags & ~0x200) && !(ai->f.flags2 & 0xFFFE7FFF))
                break;
            ai->point = 0;
        }
        newFlags = (ai->f.flags & ~0x10) | 8;
        ai->f.flags = newFlags;
        if (newFlags & 4) {
            if (newFlags & 0x80) {
                int32_t slot = id - generatorSlotID; /* FORCED (6) */

                /* FORCED (7): the save record written as words */
                ((uint32_t *)msg->data1)[0] = newFlags;
                ((uint32_t *)msg->data1)[1] = ai->f.flags2;
                ((uint32_t *)msg->data1)[2] = genData[slot].word;
                ((uint32_t *)msg->data1)[3] = ai->state.pathDirection | (ai->point << 8);
            }
        } else {
            uint32_t cleared = newFlags & ~0x20; /* FORCED (4) */
            NpcSave *save;

            __asm__ volatile (""); /* FORCED (5): scheduling barrier */
            save = (NpcSave *)msg->data1;
            ai->f.flags = cleared | ((npc->flags27 & 1) << 5);
            save->f = ai->f;
            save->u.bits.pathMode = ai->state.pathMode;
            save->u.bits.reverse = ai->state.reverse;
            save->u.bits.pathDirection = ai->state.pathDirection;
            save->u.bits.pathStart = ai->pathStart;
            save->u.bits.point = ai->point;
            save->v.extra[0] = ai->extra[0];
            save->v.extra[1] = ai->extra[1];
            save->v.extra[2] = ai->extra[2];
            save->v.extra[3] = ai->extra[3];
        }
        ai->f.flags &= ~8;
        break;
    }
    case 40: {
        uint32_t saved;

        saved = ((NpcSave *)msg->data1)->f.flags;
        if (saved) {
            if (!(saved & 8))
                break;
            if (saved & 0x10)
                npc->flags0 |= 0x20;
            else
                npc->flags0 &= ~0x20;
            if ((saved & 4) && id >= 0) {
                NpcSave *save = (NpcSave *)msg->data1;

                pathData = save->v.pathInfo;
                if (save->u.gen.generator != 255
                    && NPCCreateGenerator(generatorInfo + save->u.gen.generator * 16, id, save->u.gen.path,
                                          save->u.gen.variant)) {
                    /* FORCED (10): msg->data1 re-read (retail reloads it from the message) */
                    ai->f.flags = ((NpcSave *)msg->data1)->f.flags;
                    ai->f.flags2 = ((NpcSave *)msg->data1)->f.flags2;
                    genData[id - generatorSlotID].info = save->u.gen;
                    ai->point = pathData >> 8;
                    ai->state.pathDirection = pathData & 3;
                    if (ai->f.flags2 & 0x400)
                        ai->f.flags2 |= 0x08000000;
                    ai->state.timer = 2400;
                    NPCNumActive++;
                }
            } else {
                NpcSave *save = (NpcSave *)msg->data1;

                ai->f = save->f;
                ai->state.pathMode = save->u.bits.pathMode;
                ai->state.reverse = save->u.bits.reverse;
                ai->state.pathDirection = save->u.bits.pathDirection;
                ai->pathStart = save->u.bits.pathStart;
                ai->point = save->u.bits.point;
                ai->extra[0] = save->v.extra[0];
                ai->extra[1] = save->v.extra[1];
                ai->extra[2] = save->v.extra[2];
                ai->extra[3] = save->v.extra[3];
                if (ai->f.flags & 0x20)
                    npc->flags27 |= 1;
                ai->f.flags &= ~8;
            }
            LevelGetPathInfo(id, &frame.pathMode, &pathInfo);
            if (ai->point) {
                frame.pos.x = pathInfo[ai->point].x;
                frame.pos.y = pathInfo[ai->point].y;
                frame.pos.z = pathInfo[ai->point].z;
                gameObjectsInfo[id].x = frame.pos.x;
                gameObjectsInfo[id].y = frame.pos.y;
                gameObjectsInfo[id].z = frame.pos.z;
                EGSFrameSetPosition(npc->anim->frame, 0, &frame.pos);
                EGSFrameUpdateHierarchy(npc->anim->frame);
            }
            if (ai->state.pathDirection)
                ai->state.pathDirection = 2;
            ai->f.flags &= ~0x80;
        } else if (npc->health->health <= 0) {
            npc->health->health = -1;
            npc->flags27 |= 2;
        }
        break;
    }
    case 2:
        NPCDispatchInit(npc);
        break;
    }
}
