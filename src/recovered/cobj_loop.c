typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t;

/* SF3 MAIN 0x8009A4AC (1112 bytes). CobjLoop: SF2 prototype SYPHON.MAP name. Fresh C from the SF3 disassembly:
 * walks the collision-object lists of the queried sector (bit-array visibility test, per-object callbacks). The
 * scratchpad-stack call uses a file-local SF_SCRATCHPAD_ASM_CALL2 inline-asm macro in the style of the established
 * sf3/scratchpad.h SF_SCRATCHPAD_* macros (allowed by user decision). Whole function rebuilds byte-exact. */
extern void EGSMiscMemset(void *p, int32_t v, int32_t n);
#define SF_SCRATCHPAD_ASM_CALL2(fn, a, b) \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t" \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)" \
                      : : "r" (a), "r" (b) \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24", \
                        "$25", "$31", "memory")

int32_t CobjLoop(void *qv)
{
    typedef struct SfClObj { void *box_00; uint8_t b_04; uint8_t b_05; uint8_t b_06; uint8_t b_07; uint8_t b_08; uint8_t pad_09[3]; void (*func_0c)(struct SfClObj *, int32_t, uint8_t *); struct SfClObj *next_10; } SfClObj;
    typedef uint8_t SfClResult;
    typedef struct { uint8_t *data_00; uint8_t pad_04[16]; int32_t w_14; uint8_t pad_18[16]; SfClObj *lists_28[5]; uint32_t lo_3c : 8; uint32_t active_3c : 1; uint32_t hi_3c : 23; } SfClSector;
    typedef struct { uint32_t flags_00; uint8_t pad_04[68]; } SfClBox;
    typedef struct SfClQuery { int16_t sector_00; uint8_t pad_02[2]; int32_t kind_04; uint8_t b_08; uint8_t pad_09[3]; void (*func_0c)(void *, void *, SfClResult *); uint8_t pad_10[136]; void (*func_98)(SfClObj *, void *, SfClResult *); uint8_t *gobj_9c; uint8_t pad_a0[16]; uint8_t *gobj_b0; } SfClQuery;
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1u << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define BIT_ARRAY_SET(ptr, idx) do { \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1u << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    } while (0)
    extern uint8_t *gLevData;
    extern SfClSector *gTerrSector;
    extern int32_t gTerrSectorCount;
    extern int32_t D_80121F7C;
    extern SfClSector gCobjDummySector_Gobj;
    extern SfClSector gCobjDummySector_RotBox;
    extern void EGSDisplayGetSectorRotBoxList(uint8_t *data, uint32_t *count, SfClBox **list);
    extern void HotboxCallback(SfClObj *info, int32_t kind, uint8_t *gobj);
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all);
    SfClQuery *q = qv;
    SfClResult res;
    uint32_t count;
    SfClBox *list;
    uint8_t *gobj;
    uint8_t *ids;
    uint32_t *hit;
    uint32_t *inside;
    SfClSector *sector;
    SfClObj *obj;
    int32_t i;
    uint32_t j;
    uint8_t rotbox;
    uint8_t done;
    int32_t kind;
    int32_t id;
    int32_t n;
    void (*fn)(SfClObj *, int32_t, uint8_t *);

    auto inline void setBit(uint32_t *bits, int32_t bit);
    inline void setBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 0x1f;
            bits[word] |= 1 << shift;
        }
    }

    gobj = q->gobj_b0;
    inside = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 0x57C);
    hit = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 0x578);
    EGSMiscMemset(inside, 0, D_80121F7C);
    if (q->sector_00 < 0)
        return 0;
    ids = gLevData + (q->sector_00 * 16 + 144);
    for (i = -3; ; i++) {
        switch (i) {
        default:
            if (i == -1) {
                n = q->sector_00;
                if (n < gTerrSectorCount && n >= 0)
                    sector = &gTerrSector[n];
                else
                    sector = 0;
            } else {
                n = ids[i];
                if (n < gTerrSectorCount)
                    sector = &gTerrSector[n];
                else
                    sector = 0;
            }
            break;
        case -2:
            sector = &gCobjDummySector_RotBox;
            break;
        case -3:
            sector = &gCobjDummySector_Gobj;
            break;
        }
        if (!sector)
            break;
        if (q->func_0c && sector->w_14)
            q->func_0c(&sector->w_14, &q->func_0c, &res);
        else
            res = 1;
        sector->active_3c = res != 0;
        if (!res)
            continue;
        {
        SfClObj info;
        rotbox = 0;
        j = 0;
        kind = q->kind_04;
        info.box_00 = 0;
        info.b_04 = 1;
        info.b_05 = 1;
        info.b_06 = 0;
        info.b_07 = 0;
        info.func_0c = 0;
        info.b_08 = 0;
        info.next_10 = 0;
        if (i >= -1 && (kind == 4 || kind == 0)) {
            rotbox = 1;
            EGSDisplayGetSectorRotBoxList(sector->data_00, &count, &list);
            obj = &info;
        } else {
            obj = sector->lists_28[kind];
        }
        while (obj) {
            done = 0;
            if (rotbox) {
                for (;;) {
                    uint32_t f;
                    if (j >= count) {
                        done = 1;
                        break;
                    }
                    info.box_00 = &list[j];
                    if (kind == 4 && ((f = list[j].flags_00) & 0xFF)) {
                        info.func_0c = HotboxCallback;
                        q->gobj_9c = q->gobj_b0;
                        id = (int32_t)f >> 20;
                        obj->b_08 = BIT_ARRAY_TEST(hit, id);
                        setBit(inside, id);
                        break;
                    }
                    j++;
                }
                if (done)
                    break;
            }
            if (q->func_98) {
                res = 0;
                q->func_98(obj, &q->func_98, &res);
                fn = obj->func_0c;
                if (fn && (res ? !obj->b_08 : obj->b_08 == 1))
                    fn(obj, q->kind_04, q->gobj_9c);
                if (res && q->b_08 == 1)
                    return 1;
            }
            if (rotbox)
                j++;
            else
                obj = obj->next_10;
        }
        }
    }
    SF_SCRATCHPAD_ASM_CALL2(iCobjForceExitFromHotboxesInActiveSectors, gobj, 1);
    return 1;
#undef BIT_ARRAY_TEST
#undef BIT_ARRAY_SET
}
