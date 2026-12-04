#include "sf3/recovered.h"

/* ParticleTaserGetDestination: SF2 SYPHON.MAP name by position (ParticleTaserSetTarget, ParticleTaserGetDestination in
 * both games; SF3 352 vs SF2 276 bytes). Fills dest with the point the taser wire runs to: the target model's bone
 * taserTargetBone (y negated; lowered by 8 unless in scope mode, else offset by taserTargetOffset), or - with no target
 * model - the sniper target point (scope mode) or the shooter's aim position (+20 -> +92). Global names other than
 * taserTargetBone are guesses. */
typedef struct {
    int32_t v[4];
} SfTaserVec4;

extern uint8_t taserTargetBone;
extern uint8_t taserScopeMode;     /* name is a guess */
extern uint8_t *taserShooterGobj;  /* name is a guess */
extern int32_t taserTargetOffset[]; /* name is a guess */
extern SfTaserVec4 *SniperGetTarget(uint8_t *gobj, int32_t *scratch);

void ParticleTaserGetDestination(uint8_t *target, int32_t *dest)
{
    int32_t tmp[2];
    uint8_t **bones;

    if (target != NULL && *(uint8_t **)(target + 8) != NULL
        && (bones = *(uint8_t ***)(*(uint8_t **)(target + 8) + 24)) != NULL) {
        uint8_t *bone = bones[taserTargetBone];

        dest[0] = *(int32_t *)(bone + 20);
        dest[1] = *(int32_t *)(bone + 24);
        dest[2] = *(int32_t *)(bone + 28);
        dest[1] = -dest[1];
        if (!taserScopeMode) {
            dest[1] -= 8;
        } else {
            dest[0] += taserTargetOffset[0];
            dest[1] += taserTargetOffset[1];
            dest[2] += taserTargetOffset[2];
        }
    } else if (taserScopeMode) {
        *(SfTaserVec4 *)dest = *SniperGetTarget(taserShooterGobj, tmp);
    } else {
        *(SfTaserVec4 *)dest = *(SfTaserVec4 *)(*(uint8_t **)(taserShooterGobj + 20) + 92);
    }
}