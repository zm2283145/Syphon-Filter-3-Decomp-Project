/* SF3 retail BIN/TITLE2.OVL +0x3D3C..+0x3ED0: Title2Function_03D3C (404 bytes); the assembler pads its .text to 416 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_03D3C (SF2 twin title_03AB0, size differs): TITLE2 card operation dispatcher; operation 1's query only in multiplayer. Renamed labels: D_801587D4->D_8015E8D8, D_801587D8->D_8015E8DC, D_801587DC->D_8015E8E0, func_80143AF0->func_801482F0, func_80143E74->func_80148674, func_8014456C->func_80148D6C, func_801447C4->func_80148FC4, func_8014EFEC->Title2Function_03928. */
/* Title2Function_03D3C: Card operation dispatcher: runs card operation 0-7 (format, read directory, read/write game or settings file, save, push mode 4) and shows the operation's query text; operation 8 does nothing. */
void Title2Function_03D3C(uint32_t op)
{
    extern uint8_t *mData;
    extern char *D_8015E8D8;
    extern uint8_t gMultiPlayerFlag;
    extern char *D_8015E8DC;
    extern char *D_8015E8E0;
    extern void func_801482F0(int32_t a);
    extern void func_80148674(int32_t a);
    extern void func_80148D6C(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_80148FC4(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void Title2Function_03928(int32_t go);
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
        if (gMultiPlayerFlag)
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
        Title2Function_03928(1);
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
