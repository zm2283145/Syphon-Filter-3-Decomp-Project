typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t; typedef signed char int8_t;

/* SF3 MAIN 0x80078564 (1112 bytes + 8 byte alignment pad). ParticleDisplayPolyWorld: SF2 prototype SYPHON.MAP
 * name (0x80072E24, 1112 bytes). Own SF3 reconstruction following the sibling ParticleDisplayPolyFlat
 * (src/recovered/particle_display_poly_flat.c): three world-space corners from the inline 32-entry cosTable,
 * vertical/horizontal orientation from group +0x2D, movement mode 7 at +0x34, fade of the 24-bit colour field,
 * blink colour 0xFFFFFF/0xFF00, depth bias from group +0x2E. Note: the candidate inventory entry 0x80078554 was
 * mis-bounded; its first 16 bytes are the tail of ParticleTransformWorldToScreen (0x800784F4). Byte-exact. */
void ParticleDisplayPolyWorld(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfWorldVec;
    typedef struct { uint32_t rgb : 24; uint32_t code : 8; } SfRgb;
    extern uint32_t gSystemTick[];
    extern uint16_t D_80123666;
    extern int16_t cosTable[];
    extern void EGSDisplayTransformWorldToScreen(SfWorldVec *world, SfWorldVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    SfWorldVec world;
    SfWorldVec screen;
    uint8_t *next;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *poly = 0;
    int32_t xy1 = 0;
    int32_t xy2;
    int32_t angle;
    int32_t c, zz, cx;
    int32_t depth;
    int32_t bias;
    uint32_t code;
    uint32_t color;
    int32_t vertical = group[0x2D] == 3;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x1C);
        screen.z = 0;
        if (*(int32_t *)(group + 0x34) != 7 || ParticleUpdateMovement(group, p)) {
            angle = *(int16_t *)(p + 0x24);
            c = *(int16_t *)(p + 0x5A) * cosTable[((angle + *(int16_t *)(p + 0x58)) >> 7) & 31];
            poly = p + 0x30;
            world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5A) * -cosTable[((angle + *(int16_t *)(p + 0x58) + 1024) >> 7) & 31]) >> 12);
            cx = c >> 12;
            zz = *(int16_t *)(p + 0x5C);
            if (vertical) {
                world.x = cx;
                world.z = zz;
            } else {
                world.z = cx;
                world.x = zz;
            }
            world.x += *(int32_t *)(p + 0);
            world.z += *(int32_t *)(p + 8);
            EGSDisplayTransformWorldToScreen(&world, &screen);
            if (screen.z > 0) {
                *(int32_t *)(poly + 0x10) = (uint16_t)screen.x - (screen.y << 16);
                c = *(int16_t *)(p + 0x5E) * cosTable[((angle + *(int16_t *)(p + 0x2A)) >> 7) & 31];
                world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5E) * -cosTable[((angle + *(int16_t *)(p + 0x2A) + 1024) >> 7) & 31]) >> 12);
                cx = c >> 12;
                zz = *(int16_t *)(p + 0x60);
                if (vertical) {
                    world.x = cx;
                    world.z = zz;
                } else {
                    world.z = cx;
                    world.x = zz;
                }
                world.x += *(int32_t *)(p + 0);
                world.z += *(int32_t *)(p + 8);
                EGSDisplayTransformWorldToScreen(&world, &screen);
                if (screen.z > 0) {
                    c = *(int16_t *)(p + 0x62) * cosTable[((angle + *(int16_t *)(p + 0x2C)) >> 7) & 31];
                    xy1 = (uint16_t)screen.x - (screen.y << 16);
                    world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x62) * -cosTable[((angle + *(int16_t *)(p + 0x2C) + 1024) >> 7) & 31]) >> 12);
                    cx = c >> 12;
                    zz = *(int16_t *)(p + 0x64);
                    if (vertical) {
                        world.x = cx;
                        world.z = zz;
                    } else {
                        world.z = cx;
                        world.x = zz;
                    }
                    world.x += *(int32_t *)(p + 0);
                    world.z += *(int32_t *)(p + 8);
                    EGSDisplayTransformWorldToScreen(&world, &screen);
                }
            }
        }
        if (screen.z > 0) {
            depth = (screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            xy2 = (uint16_t)screen.x - (screen.y << 16);
            if (depth < 0)
                depth = 0;
            *(int16_t *)(poly + 4) = depth;
            if (*(uint32_t *)(group + 8) & 0x10000) {
                code = 0x24000000;
                *(int32_t *)(poly + 0x18) = xy1;
                *(int32_t *)(poly + 0x20) = xy2;
            } else {
                code = 0x20000000;
                *(int32_t *)(poly + 0x14) = xy1;
                *(int32_t *)(poly + 0x18) = xy2;
            }
            if (*(int16_t *)(p + 0x26) < group[0x2A])
                ((SfRgb *)(p + 0x20))->rgb -= *(uint32_t *)(group + 4);
            color = ((SfRgb *)(p + 0x20))->rgb;
            if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + p[0x29]) & 0xF)) {
                color = 0xFFFFFF;
                if (D_80123666 & 0x10)
                    color = 0xFF00;
            }
            *(uint32_t *)(poly + 0xC) = code | color;
            if (*(uint32_t *)(group + 8) & 0x400)
                poly[0xF] |= 2;
            prev = p;
        } else {
            ParticleFree(group, p, prev);
        }
    }
}








