/* Adapted from SF2 src/recovered/sf2_sweep_round31.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

struct SfGlPart;

/* Record an object hit and dispatch its weapon or character reaction. */
void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type)
{
    typedef struct { int16_t h0; int16_t h2; int16_t from; int16_t h6; int16_t health; int16_t by; int16_t amount; int16_t type; } SfDgHealth;
    typedef struct { int32_t w0; int32_t w4; } SfDgTune;
    typedef struct { uint8_t pad[12]; uint8_t mode; } SfDgCas;
    typedef struct { int16_t targetId; int16_t pad[37]; int32_t targetPos[4]; int32_t aimPos[4]; } SfDgAim;
    typedef struct SfDgGobj {
        int16_t h0; int16_t id; int32_t w4; int32_t w8; int32_t w12;
        SfDgCas *cas; SfDgAim *aim; SfDgHealth *health; SfDgTune *tune; uint8_t *info;
        uint8_t flags; uint8_t b37; uint8_t kind;
    } SfDgGobj;
    typedef struct { uint32_t flags; int32_t pad[16]; } SfDgOpts;
    typedef struct { int32_t pos[3]; int32_t active; } SfDgLos;
    extern SfDgGobj **sfDgGobjs __asm__("gGobjArray");
    extern uint8_t *sfDgInfos __asm__("gameObjectsInfo");
    extern SfDgGobj *sfDgP1 __asm__("gPlayerInfo");
    extern SfDgGobj *sfDgP2 __asm__("sf_gPlayer2Info");
    extern SfDgGobj *sfDgP1id __asm__("D_8012D79C");
    extern SfDgOpts sfDgOpts[] __asm__("gGameOptionFlags");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gSuperAmmo;
    extern SfDgLos mLosOverride;
    extern struct SfGlPart *sfDgGrenade(int32_t from, int32_t *pos) __asm__("ParticleGrenadeLauncher");
    extern void sfDgTearGas(int32_t from, int32_t *pos) __asm__("ParticleTearGasLauncher");
    extern void sfDgCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfDgCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    extern void sfDgReact(uint8_t *target, uint8_t *attacker) __asm__("NPCKillParachuter");
    SfDgGobj *target;
    SfDgGobj *attacker;
#ifdef SF_PS1_MATCHING
    register uint32_t weapon __asm__("$10");
#else
    uint32_t weapon;
#endif
    int32_t *pos;
    int16_t scaled;
    target = sfDgGobjs[to];
    /* Retail compares the object address with the player IDs in this test. */
    if (gMultiPlayerFlag && ((int32_t)target == sfDgP1id->id || (int32_t)target == sfDgP2->id)) {
        if (!((sfDgOpts[target == sfDgP1 ? 0 : target == sfDgP2 ? 1 : -1].flags >> 8) & 1))
            return;
    }
    if (from != -1) {
        attacker = sfDgGobjs[from];
        weapon = 0;
        if (attacker->kind == 1 || attacker->kind == 2) {
            if (attacker == sfDgP1 || attacker == sfDgP2)
                weapon = *(int32_t *)(attacker->info + 228);
            else {
#ifdef SF_PS1_MATCHING
                register int32_t attackerId __asm__("$3") = attacker->id;
                register uint32_t raw __asm__("$2");
#else
                int32_t attackerId = attacker->id;
                uint32_t raw;
#endif
                raw = *(uint16_t *)(sfDgInfos + attackerId * 76 + 36);
                weapon = raw & 0x3f;
            }
        }
    } else {
        attacker = 0;
        weapon = 0;
    }
    if (attacker != 0) {
        if (attacker != sfDgP1 && attacker != sfDgP2) {
            if (attacker->kind == 2 && (attacker->tune->w4 & 1) && (target->kind == 1 || target->kind == 2))
                amount = 32767;
        } else {
            if (!(target->kind == 1 || target->kind == 2)) {
                if (weapon == 23 || weapon == 28) {
                    if (target->kind != 4 && target->kind != 14) {
                        amount = 0;
                        if (sfDgInfos[target->id * 76 + 42] == 97)
                            return;
                    } else {
                        amount = target->health->health;
                    }
                } else if (amount == -2) {
                    amount = 0;
                }
            }
            if (gSuperAmmo && amount != -2) {
                if (target == sfDgP1 || target == sfDgP2)
                    return;
                scaled = amount * 10;
                if (amount < scaled)
                    amount = scaled;
                else
                    amount = 32767;
            }
        }
    }
    if (target->kind == 2 && target->tune != 0 && !(target->tune->w0 & 0x80)) {
        if (target->health->health < amount) {
            target->health->health = 0;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)target->id | 0xD0000, 0, 0, 0);
        }
        return;
    }
    if (type != 2194 && (weapon == 24 || weapon == 27)) {
        if (to == attacker->aim->targetId) {
            if ((to == sfDgP1->id || (gMultiPlayerFlag && to == sfDgP2->id)) && mLosOverride.active > 0)
                pos = mLosOverride.pos;
            else
                pos = attacker->aim->targetPos;
        } else {
            pos = attacker->aim->aimPos;
        }
        if (weapon == 24)
            sfDgGrenade(from, pos);
        else
            sfDgTearGas(from, pos);
        return;
    }
    target->health->from = from;
    target->health->by = by;
    target->health->amount = (from != -1 && (target->flags & 0x10)) ? 0 : amount;
    target->health->type = type;
    if (target->cas != 0 && target->health->health > 0) {
        if (to != sfDgP1->id && !(gMultiPlayerFlag && to == sfDgP2->id)) {
            if (target->cas->mode == 17)
                sfDgReact((uint8_t *)target, (uint8_t *)attacker);
        }
        sfDgCasRequest(to, 15);
    }
    sfDgCas(to, 15);
}
