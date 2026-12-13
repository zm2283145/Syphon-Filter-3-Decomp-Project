/* Adapted from SF2 src/recovered/bnr_obj_veh_path_update.c, OBJ_VEH_10DC.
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
#include <stdint.h>

#ifdef SF_PS1_MATCHING
#define VEH_REG(reg) __asm__(reg)
#else
#define VEH_REG(reg)
#endif


extern int32_t snd_GetDopplerPitchMod(int32_t);
extern int32_t GameVelocityToMilesPerHour(int32_t);

void SF3ObjVehUpdatePath(uint8_t *gobj, int32_t path, uint32_t flags, uint8_t *reached, uint8_t *done)
{
    extern uint8_t *gPlayerInfo;
    extern uint32_t mSndBankList[];
    extern uint8_t sf3VehiclePathData[];
    extern void snd_SetSoundPitchBend(uint8_t *bank, int32_t sound, int16_t bend);
    extern int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t voice);
    extern void snd_SetSoundPitch(uint32_t bank, int32_t sound, int32_t pitch);
    /* The PS1 caller passes a full register holding a boolean, as in OBJ_ROT. */
#ifdef SF_PS1_MATCHING
    extern int32_t MovementCalculateApproachSpeed(uint8_t *, uint8_t *, uint32_t);
#else
    extern int32_t MovementCalculateApproachSpeed(uint8_t *, uint8_t *, uint8_t);
#endif
    extern int32_t SF3ObjVehDrive(uint8_t *gobj, int32_t path, uint32_t flags, void *data, int32_t a, int32_t b,
                             int32_t c, int32_t d, uint8_t *reached, uint8_t *done, int32_t e);
    extern void SF3ObjVehHideAndQueue(uint8_t *gobj, uint32_t flags);
    uint8_t *player = gPlayerInfo;
    int32_t sound = gobj[1] & 0x7F;
    uint32_t bank = mSndBankList[0];
    register uint32_t driving VEH_REG("$21");
    register uint32_t state VEH_REG("$2") =
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 0x20) + 0xF4) + 0x1D8) == 0x12;
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(state) : "0"(state));
#endif
    driving = state;
    if (sound) {
        int32_t doppler;
        snd_SetSoundPitchBend((uint8_t *)(uintptr_t)bank, sound, (gobj[6] * 0x7FFF) >> 4);
        doppler = snd_GetDopplerPitchMod(GameVelocityToMilesPerHour(MovementCalculateApproachSpeed(gobj, player, driving)));
        snd_SetSoundPitch(bank, sound, snd_GetSoundPitch((uint8_t *)(uintptr_t)bank, sound, -1) + doppler);
    }
    SF3ObjVehDrive(gobj, path, flags, sf3VehiclePathData, 4, (flags & 4) ? 2 : 0, -1, -1, reached, done, 0);
    if (*done)
        SF3ObjVehHideAndQueue(gobj, flags);
}
