#include "sf2/recovered.h"

/* iEGSDisplaySort 0x80013154 (1,652 B; SF2 name of the verified twin SF2 0x80013040, i_egs_display_sort.c, round 177).
 * SF2 form with the SF3 additions written as C: the IR-goggle sprite packet redirect (cam flags bit 2 with display mode
 * 4: sprites go to 0x1D124 + screen * 512 past the IR packet base, restored afterwards, no overflow test while active),
 * the two zeroed scene words before sortScene, and the sorter call addresses (sortAlternate 0x80019C10, sortScene
 * 0x8001CE70, sortScratch 0x80011508).
 *
 * FORCED: 9 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *   1 scratch_call_asm: sortScratch is called inside SF_SCRATCHPAD_CALL3 (scratchpad stack switch + 3 argument moves +
 *     jal + restore, retail 0x800134DC-0x80013504). The switch-only form (ENTER/LEAVE asm around a plain C call,
 *     local/r15 ds1.c/ds2.c) cannot match: gcc reloads the spilled scene pointer from 56(sp) AFTER sp has moved to the
 *     scratchpad (wrong code) and fills the jal delay slot.
 *   2 register hints shift=$6 / one=$4 + 1 empty asm keep-live of shift + 1 volatile empty asm barrier on limit after
 *     the depth computation (prologue order and registers);
 *   1 register hint words=$3 + 1 empty asm barrier (poly loop: words loaded first into v1, op in a0);
 *   2 register hints value=$2 / bucket=$4 in the char loop (constant 102 not hoisted, constant 4 rematerialised).
 *   Natural attempts: ~30 compiles (declaration/assignment orders, one-variable, depth placement, op/words typing and
 *   order, SF2 slot/layer/index locals - kept, they are plain C). Best natural (with the call block) 1,648 B, 6 hunks.
 */

#include "sf3/scratchpad.h"
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_CALL3(fn, a0, a1, a2)                                  \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\t"        \
                      "jal " #fn "\n\t" SF_SCRATCHPAD_STACK_LEAVE_ASM        \
                      : : "r" (a0), "r" (a1), "r" (a2)                       \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_CALL3(fn, a0, a1, a2) fn(a0, a1, a2)
#endif

int iEGSDisplaySort(uint8_t *cam, uint8_t alternate)
{
    typedef struct Node {
        uint8_t *item;
        int32_t pad;
        struct Node *next;
    } Node;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        char bytes[8];
    } Message;
    typedef struct {
        uint32_t length;
        uint32_t *org;
        uint32_t offset, point, tag;
    } OT;
    extern OT tables[] __asm__("gOtbl");
    extern uint8_t *gOutPacket[], *GsOUT_PACKET_P, *packetLimit;
    extern int16_t bufferIndex, tableIndex, screenIndex;
    extern int32_t gPacketAreaSize, packetOverflow, counter1, counter2, page, displayMode;
    extern int32_t D_8001D7A8, D_8001D7AC;
    extern uint8_t *irPacketBase;
    extern uint8_t reserveMore;
    extern Vec upVector, lightVector[];
    extern uint8_t lightDefault[];
    extern Message lastMessage, badPacket;
    extern void OuterProduct12(Vec *, Vec *, Vec *);
    extern void GsSetFlatLight(int, void *);
    extern void sortSprite(uint8_t *, OT *, uint16_t);
    extern void sortFast(uint8_t *, OT *, uint16_t);
    extern void sortAlternate(uint8_t *, Node *, int);
    extern void InitPointSources(uint8_t *);
    extern void initLighting(uint8_t *);
    extern void sortScene(uint8_t *, Node *, int);
    extern void sortScratch(uint8_t *, Node *, int);
    extern void setPage(uint8_t *, int, int, int);
#define GET(t, p, n) (*(t *)((p) + (n)))
    int depth;
    int idx = bufferIndex;
    Node *sprites = GET(Node *, cam, 144);
    Node *chars = GET(Node *, cam, 148);
    register int shift __asm__("$6") = cam[10];
    Node *scene;
    uint8_t *limit;
    uint8_t *end;
    uint8_t *packet;
    uint8_t *saved;
    Node *polys;
    uint8_t kind;
    uint16_t flags;
    uint8_t *frame;
    register int one __asm__("$4");
    int area, more;
    one = 1;
    __asm__ volatile("" : : "r"(shift));
    limit = gOutPacket[idx];
    area = gPacketAreaSize;
    depth = one << shift;
    __asm__ volatile("" : "=r"(limit) : "0"(limit) : "memory");
    scene = GET(Node *, cam, 140);
    limit += area;
    more = reserveMore;
    saved = 0;
    counter1 = 0;
    counter2 = 0;
    if (more)
        limit -= 4096;
    else
        limit -= 1024;
    frame = GET(uint8_t *, cam, 156);
    end = packetLimit = limit;
    if (frame) {
        Vec axis, up = upVector;
        uint8_t *matrix = GET(uint8_t *, GET(uint8_t *, cam, 156), 12);
        axis.x = GET(int16_t, matrix, 4);
        axis.y = GET(int16_t, matrix, 10);
        axis.z = GET(int16_t, matrix, 16);
        axis.y = 0;
        OuterProduct12(&axis, &up, lightVector);
        GsSetFlatLight(0, lightDefault);
        GsSetFlatLight(1, lightVector);
        GsSetFlatLight(2, lightDefault);
    }
    if (sprites) {
        if ((GET(uint16_t, cam, 6) & 4) && displayMode == 4) {
            saved = GsOUT_PACKET_P;
            GsOUT_PACKET_P = irPacketBase + 0x1d124 + screenIndex * 512;
        }
        for (; sprites; sprites = sprites->next) {
            uint8_t *sprite = sprites->item;
            uint8_t *packet = GsOUT_PACKET_P;
            if (!saved && packet + 64 > end) {
                packetOverflow = 1;
                break;
            }
            if (GET(uint32_t, sprite, 36) >= depth)
                GET(uint32_t, sprite, 36) = depth - 1;
            if (GET(uint16_t, sprite, 12) < 32) {
                if (cam[9] == 1)
                    sortSprite(sprite, &tables[tableIndex], GET(uint16_t, sprite, 36));
                else {
                    int slot;
                    packet[3] = 1;
                    slot = tableIndex;
                    GET(uint32_t, packet, 4) = 0xe1000200;
                    a_prim(tables[slot].org + GET(uint32_t, sprite, 36), (uint32_t *)packet);
                    {
                        uint16_t layer;
                        int index;
                        layer = GET(uint16_t, sprite, 36);
                        index = tableIndex;
                        GsOUT_PACKET_P = packet + 8;
                        sortFast(sprite, &tables[index], layer);
                    }
                }
            }
        }
    }
    if (saved)
        GsOUT_PACKET_P = saved;
    kind = cam[9];
    flags = GET(uint16_t, cam, 6);
    if (!(flags & 2) && scene) {
        if (alternate)
            sortAlternate(cam, scene, tableIndex);
        else if (!kind || (flags & 512)) {
            InitPointSources(cam);
            initLighting(cam);
        }
        D_8001D7A8 = 0;
        D_8001D7AC = 0;
        sortScene(cam, scene, tableIndex);
        /* original inline asm: scratchpad stack switch around sortScratch (retail 0x800134DC-0x80013504) */
        /* FORCED scratch_call_asm: scratchpad stack switch + call (retail 0x800134DC-0x80013504) */
        SF_SCRATCHPAD_CALL3(sortScratch, cam, scene, (uint16_t)tableIndex);
    }
    packet = GsOUT_PACKET_P;
    if (chars) {
        uint32_t *head = tables[tableIndex].org;
        for (; chars; chars = chars->next) {
            uint8_t *ch = chars->item;
            if (packet > end) {
                packetOverflow = 1;
                break;
            }
            EGSMiscMemcpy(packet, ch, 4);
            {
                register unsigned value __asm__("$2");
                register uint32_t *bucket __asm__("$4");
                uint8_t *submit;
                uint8_t *out;
                out = packet;
                bucket = head;
                submit = packet;
                out[3] = 4;
                out[7] = 102;
                value = ch[14];
                GET(int16_t, out, 16) = value;
                GET(int16_t, out, 18) = ch[15];
                value = 30960;
                GET(int16_t, out, 14) = value;
                a_prim(bucket, (uint32_t *)submit);
                packet += 20;
            }
        }
        packet[3] = 1;
        GET(uint32_t, packet, 4) = (page & 0x9ff) | 0xe1000200;
        a_prim(head, (uint32_t *)packet);
        packet += 8;
    }
    for (polys = GET(Node *, cam, 152); polys; polys = polys->next) {
        uint8_t *poly = polys->item;
        int words = ({
            register int w __asm__("$3") = poly[11];
            __asm__("" : "=r"(w) : "0"(w));
            w;
        });
        int32_t color = GET(int32_t, poly, 12);
        int op = (color >> 24) & 0xfd;
        int size = words + 1;
        if (packet + 40 > end) {
            packetOverflow = 1;
            break;
        }
        if ((words == 2 && op != 104) || (words == 3 && op != 64) || (words == 6 && op != 48) ||
            (words == 4 && op != 32 && op != 80) || !op || words <= 0 || (op & 128)) {
            lastMessage = badPacket;
            continue;
        }
        EGSMiscMemcpy(packet, poly + 8, size);
        if (GET(uint16_t, poly, 4) >= depth)
            GET(uint16_t, poly, 4) = depth - 1;
        a_prim(tables[tableIndex].org + GET(uint16_t, poly, 4), (uint32_t *)packet);
        packet += size * 4;
        if (color & 0x02000000) {
            int blend = GET(int16_t, poly, 6);
            if (blend == 4)
                continue;
            setPage(packet, 0, 1, ((blend & 3) << 5) | 256);
            a_prim(tables[tableIndex].org + GET(uint16_t, poly, 4), (uint32_t *)packet);
            packet += 8;
        }
    }
    GsOUT_PACKET_P = packet;
    return 0;
#undef GET
}