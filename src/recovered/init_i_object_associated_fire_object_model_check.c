/* SF3 retail BIN/INIT.OVL +0x6484..+0x65E4: iObjectAssociatedFireObjectModelCheck (352 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iObjectAssociatedFireObjectModelCheck (SF2 twin): adds the object to its model key's fire list. Renamed labels: D_80168AA8->D_8016EDC8. */
/* iObjectAssociatedFireObjectModelCheck: Associated-fire model check: clears the object's fire index bits, finds the object's model key among the first (up to 7) keys of the fire table at 0x80168AA8 and adds the object to that key's list, else appends a new key and list (when fewer than 7) and bumps the count. */
void iObjectAssociatedFireObjectModelCheck(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Model { uint8_t pad00[0x10]; int32_t key; } *f8; } *obj)
{
    struct FireTab { int16_t count; int16_t pad; int32_t keys[7]; SfAddress lists[8]; };
    extern struct FireTab D_8016EDC8;
    int32_t n, i, c, lim;
    uint8_t add;

    obj->f1 &= 0x80;
    obj->f4 &= ~0xFF;
    obj->f4 &= 0xFFFF0FFF;
    lim = 7;
    c = D_8016EDC8.count;
    add = 1;
    if (c > lim)
        c = lim;
    n = c;
    for (i = 0; i < n; i++) {
        if (D_8016EDC8.keys[i] == obj->f8->key) {
            add = 0;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            EGSListAdd(&D_8016EDC8.lists[i], (uint32_t)obj);
            break;
        }
    }
    if (add) {
        if (D_8016EDC8.count < 7) {
            i = D_8016EDC8.count;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            D_8016EDC8.keys[i] = obj->f8->key;
            D_8016EDC8.lists[i] = 0;
            EGSListAdd(&D_8016EDC8.lists[i], (uint32_t)obj);
        }
        D_8016EDC8.count++;
    }
}
