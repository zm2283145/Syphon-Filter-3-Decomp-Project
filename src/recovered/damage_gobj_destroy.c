#include "sf3/recovered.h"

typedef struct SfDamageHealthView {
    uint8_t pad_00[4];
    int16_t killer_04;
    uint16_t value_06;
    uint16_t value_08;
    int16_t attacker_0a;
    uint16_t total_0c;
    int16_t cause_0e;
} SfDamageHealthView;

typedef struct SfDamageGobjView {
    uint8_t pad_00[2];
    int16_t index_02;
    uint8_t pad_04[0x14];
    SfDamageHealthView *health_18;
} SfDamageGobjView;

void DamageGobjCAS();
void DamageGOBJDestroy(gobj, attacker, cause) SfDamageGobjView *gobj; SfDamageGobjView *attacker; int16_t cause;
{
    SfDamageHealthView *h;
    gobj->health_18->cause_0e = cause;
    gobj->health_18->killer_04 = -1;
    h = gobj->health_18;
    if (attacker) {
        h->attacker_0a = attacker->index_02;
    } else {
        h->attacker_0a = -1;
    }
    gobj->health_18->total_0c = gobj->health_18->value_06 + gobj->health_18->value_08;
    DamageGobjCAS(gobj->index_02, 15);
}
