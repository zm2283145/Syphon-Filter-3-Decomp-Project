/* EGSDisplayInitTextureAnimation: names from the SF2 prototype SYPHON.MAP (0x80016998); struct field names are guesses. */
#include <stdint.h>

typedef struct EGSTextureAnimation {
    struct EGSTextureAnimation *node;
    uint8_t type;
    uint8_t speed;
    uint8_t count;
    uint8_t pad;
    short frame;
    short pad2;
    int32_t timer;
    void *textures;
    void *target;
    int32_t user;
} EGSTextureAnimation; /* 28 bytes; field names are guesses */

extern EGSTextureAnimation *gTextureAnimationList;
extern void *EGSMemMalloc(int size);
extern EGSTextureAnimation *EGSListAdd(EGSTextureAnimation **list, EGSTextureAnimation *node);

EGSTextureAnimation *EGSDisplayInitTextureAnimation(void *textures, void *target, int type, int32_t user, int frame)
{
    EGSTextureAnimation *anim = EGSMemMalloc(sizeof(EGSTextureAnimation));

    anim->speed = 16;
    anim->textures = textures;
    anim->target = target;
    anim->type = type;
    anim->count = 64;
    if (frame >= 0) {
        anim->frame = frame;
    } else {
        anim->frame = 0;
    }
    anim->user = user;
    anim->timer = 0;
    anim->node = EGSListAdd(&gTextureAnimationList, anim);
    return anim;
}


