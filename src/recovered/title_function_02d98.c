/* SF3 retail BIN/TITLE.OVL +0x2D98..+0x2F18: TitleFunction_02D98 (384 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* TitleFunction_02D98 (SF2 twin title_03AB0): card operation dispatcher - runs card operation 0-7 and shows the operation's query text; operation 8 does nothing. Renamed labels: D_801587D4->D_8015E8D8, D_801587D8->D_8015E8DC, D_801587DC->D_8015E8E0, func_80143AF0->func_801482F0, func_80143E74->func_80148674, func_8014456C->func_80148D6C, func_801447C4->func_80148FC4, func_8014EFEC->func_801532A4. */
/* TitleFunction_02D98: Card operation dispatcher: runs card operation 0-7 (format, read directory, read/write game or settings file, save, push mode 4) and shows the operation's query text; operation 8 does nothing. */
void TitleFunction_02D98(uint32_t op)
{
    extern uint8_t *mData;
    extern char *D_8015E8D8;
    extern char *D_8015E8DC;
    extern char *D_8015E8E0;
    extern void func_801482F0(int32_t a);
    extern void func_80148674(int32_t a);
    extern void func_80148D6C(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_80148FC4(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_801532A4(int32_t go);
    extern void iTitlePushMode(int32_t mode);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    char *msg;
    int32_t size;

    msg = 0;
    if (op == 8)
        return;
    switch (op) {
    case 0:
        func_801482F0(0);
        break;
    case 1:
        msg = D_8015E8D8;
        func_80148674(0);
        break;
    case 2:
        size = *(int32_t *)(mData + 0x9A84);
        if (size > 0x400)
            msg = D_8015E8DC;
        func_80148D6C(0, mData + 0x9A38, mData + 4, *(int32_t *)(mData + 0x9A88), size);
        break;
    case 4:
        func_801532A4(1);
        break;
    case 3:
        msg = D_8015E8E0;
        func_80148FC4(0, mData + 0x9A38, mData + 4, *(int32_t *)(mData + 0x9A88), *(int32_t *)(mData + 0x9A84));
        break;
    case 5:
        break;
    case 6:
        iTitlePushMode(4);
        break;
    case 7:
        func_80148D6C(0, mData + 0x9A38, mData + 0x4004, *(int32_t *)(mData + 0x9A88), *(int32_t *)(mData + 0x9A84));
        break;
    }
    if (msg)
        iQuery(msg, 4, 0, 0);
}
