#include "sf3/recovered.h"

/* iShadowBuildSlot is a descriptive name shared with the SF2 reconstruction.
 * It transforms the four shadow vertices and submits their polygons. */
typedef struct SfShadowVertex {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfShadowVertex;

extern uint8_t iShadowCalculateVertices(uint8_t *gobj, SfShadowVertex *center, SfShadowVertex *verts);
extern uint8_t iShadowGetColor(uint8_t *gobj, uint8_t *color);
extern void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, uint8_t *matrix);
extern void EGSDisplayTransformWorldToScreen(SfShadowVertex *in, SfShadowVertex *out);
extern int32_t iShadowBuildAndAddPolys(uint8_t *camera, uint8_t *gobj, uint8_t *poly, uint8_t *view, SfShadowVertex *v,
                                       int32_t count, uint8_t *color);

uint8_t iShadowBuildSlot(uint8_t *camera, uint8_t *gobj, uint8_t *poly, int32_t count)
{
    SfShadowVertex center;
    SfShadowVertex view;
    SfShadowVertex verts[4];
    SfShadowVertex screen[4];
    uint8_t color[8];
    int32_t i;

    if (gobj != NULL && *(uint8_t **)(gobj + 12) != NULL && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) != NULL
        && iShadowCalculateVertices(gobj, &center, verts) && iShadowGetColor(gobj, color)) {
        view.x = 0;
        view.y = 0;
        view.z = *(int32_t *)(poly + 56);
        EGSDisplaySetupTransformLocalToScreen(camera, *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 372);
        if (view.z > 0) {
            for (i = 0; i < count; i++) {
                EGSDisplayTransformWorldToScreen(&verts[i], &screen[i]);
            }
#ifdef SF_PS1_MATCHING
            {
                /* Retail prepares all four register arguments before the stack arguments. */
                register uint8_t *cameraArg __asm__("$4") = camera;
                register uint8_t *gobjArg __asm__("$5") = gobj;
                register uint8_t *polyArg __asm__("$6") = poly;
                register uint8_t *viewArg __asm__("$7") = (uint8_t *)&view;
                __asm__("" : : "r"(cameraArg), "r"(gobjArg), "r"(polyArg), "r"(viewArg));
                return iShadowBuildAndAddPolys(cameraArg, gobjArg, polyArg, viewArg, screen, count, color);
            }
#else
            return iShadowBuildAndAddPolys(camera, gobj, poly, (uint8_t *)&view, screen, count, color);
#endif
        }
    }
    return 0;
}