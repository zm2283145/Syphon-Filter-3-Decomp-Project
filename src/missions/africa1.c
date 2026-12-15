/* SF3 unit: fog_africa1_gated_call | SF3FOG_Africa1GatedCall */
#include "sf3/recovered.h"

#define Africa1RequestStartAction SF3FOG_Africa1GatedCall
#ifdef SF_PS1_MATCHING
#define africaContinueFlag sf3_fog_africa1_gate_word
#define africaPlayer sf3_fog_africa1_actor_slot
#define africaRequestAction sf3_fog_africa1_native_call
#endif

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} AfricaPlayer;

extern uint32_t africaContinueFlag;
extern AfricaPlayer *africaPlayer;
extern void africaRequestAction(int32_t actorId, uint32_t action);

void Africa1RequestStartAction(int32_t mode)
{
    (void)mode;
    /* A continue restores the player rather than replaying the opening action. */
    if (!africaContinueFlag)
        africaRequestAction(africaPlayer->id, 114);
}

