#include "sf3/recovered.h"

/* Adapted from the MIT SF2 team's sf2_particle_wind.c and Claude's SF3 draft.
 * FORCED: register bindings, empty keep-live and memory constraints, table
 * aliases, padded volatile work vector and ordered volatile stores. */
void ParticleWind(void)
{
    extern int16_t phaseY0, phaseY1, phase1, phase3, phase5, phase7;
    extern uint16_t phase0, phase2, phase4, phase6;
    struct {
        volatile int32_t x, y, z;
        uint8_t reserved[124];
    } work;
    register int32_t y0 __asm__("$16") = phaseY0;
    register int32_t y1 __asm__("$15") = phaseY1;
    register uint32_t wave0 __asm__("$13") = phase0;
    register int32_t wave1 __asm__("$14") = phase1;
    register uint32_t wave2 __asm__("$11"), wave4 __asm__("$8"), wave6 __asm__("$4");
    register int32_t wave3 __asm__("$12"), wave5 __asm__("$10"), wave7 __asm__("$9");
    register int32_t sinDirection __asm__("$7");
    register int32_t cosDirection __asm__("$24");
    register int32_t x __asm__("$5"), z __asm__("$6");
    register int32_t firstStrength __asm__("$3");
    register int32_t middleStrength __asm__("$2");
    register int32_t lastStrength __asm__("$3");
    register int32_t firstDeltaZ __asm__("$4"), firstDeltaX __asm__("$2");
    register int32_t middleDeltaX __asm__("$4"), middleDeltaZ __asm__("$3");
    register int32_t lastDeltaX __asm__("$2"), lastDeltaZ __asm__("$3");
    register int32_t firstCosine __asm__("$24"), height0 __asm__("$3");
    register int32_t firstSine __asm__("$2"), height1 __asm__("$2");
    register int32_t sine __asm__("$3"), cosine __asm__("$2");
    register uint32_t cosineIndex __asm__("$4"), lastIndex __asm__("$3");
    register int32_t xStep __asm__("$2"), zStep __asm__("$2");
    register int32_t finalSine __asm__("$2"), finalCosine __asm__("$3");
    register uint32_t index __asm__("$2");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#define TABLE_INDEX(phase) (((phase) >> 6) & 62)
    extern int16_t cosTable[], windCos512, windSin512;
    extern int32_t particleWind[];
#define TABLE_LOAD(result, index) do { result = *(int16_t *)((uint8_t *)cosTable + (index)); BIND1(result); } while (0)
#define LOOKUP(result, phase) TABLE_LOAD(result, TABLE_INDEX(phase))
#define STORE_WIND(offset, value) particleWind[(offset)/4] = value
    BIND2(y0, y1);
    BIND2(wave0, wave1);
    sinDirection = windCos512;
    LOOKUP(height0, y0 + 1024);
    BIND1(height0);
    index = TABLE_INDEX(y1 + 1024);
    BIND1(index);
    sinDirection = -sinDirection;
    BIND1(sinDirection);
    TABLE_LOAD(height1, index);
    height0 = (-height0 >> 3) + (-height1 >> 3);
    index = TABLE_INDEX(wave0);
    BIND2(height0, index);
    work.y = height0;
    TABLE_LOAD(firstCosine, index);
    LOOKUP(firstSine, wave1 + 1024);
    firstStrength = firstCosine + 16384;
    BIND2(firstStrength, firstSine);
    firstStrength -= firstSine;
    BIND1(firstStrength);
    firstStrength >>= 6;
    BIND1(firstStrength);
    firstDeltaZ = firstStrength * sinDirection;
    __asm__ volatile ("" : "=r"(firstDeltaZ) : "0"(firstDeltaZ) : "memory");
    cosDirection = windSin512;
    BIND1(cosDirection);
    BIND1(cosDirection);
    firstDeltaX = firstStrength * cosDirection;
    wave2 = phase2;
    wave3 = phase3;
    BIND2(wave2, wave3);
    z = firstDeltaZ >> 13;
    cosineIndex = TABLE_INDEX(wave2);
    BIND2(z, cosineIndex);
    work.z = z;
    x = firstDeltaX >> 13;
    BIND1(x);
    index = TABLE_INDEX(wave3 + 1024);
    BIND2(index, x);
    work.x = x;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave4 = phase4;
    wave5 = phase5;
    BIND2(wave4, wave5);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    x -= xStep;
    cosineIndex = TABLE_INDEX(wave4);
    BIND2(x, cosineIndex);
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z += zStep;
    BIND1(z);
    index = TABLE_INDEX(wave5 + 1024);
    BIND2(index, z);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(sine, index);
    TABLE_LOAD(cosine, cosineIndex);
    sine -= 16384;
    BIND2(sine, cosine);
    middleStrength = (cosine - sine) >> 6;
    BIND1(middleStrength);
    middleDeltaX = middleStrength * cosDirection;
    BIND2(middleDeltaX, sinDirection);
    middleDeltaZ = middleStrength * sinDirection;
    wave7 = phase7;
    BIND1(wave7);
    y0 += 50;
    y1 += 75;
    BIND2(y0, y1);
    xStep = middleDeltaX >> 14;
    BIND1(xStep);
    wave6 = phase6;
    BIND2(wave6, wave7);
    x += xStep;
    work.x = x;
    zStep = middleDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    lastIndex = TABLE_INDEX(wave6);
    BIND1(lastIndex);
    index = TABLE_INDEX(wave7 + 1024);
    BIND2(index, lastIndex);
    work.z = z;
    BIND2(x, z);

    TABLE_LOAD(finalSine, index);
    TABLE_LOAD(finalCosine, lastIndex);
    finalSine -= 16384;
    BIND2(finalSine, finalCosine);
    lastStrength = finalCosine - finalSine;
    BIND1(lastStrength);
    lastStrength >>= 6;
    BIND1(lastStrength);

    /* Keep the C product in LO before the phase stores without emitting assembly. */
    lastDeltaX = lastStrength * cosDirection;
    __asm__("" : "=r"(y0), "=r"(y1) : "0"(y0), "1"(y1), "l"(lastDeltaX));
    *(volatile int16_t *)&phaseY0 = y0;
    *(volatile int16_t *)&phaseY1 = y1;

    BIND2(wave0, y1);
    wave0 += 3;
    wave1 += 4;

    *(volatile uint16_t *)&phase0 = wave0;

    BIND2(wave2, wave0);
    wave2 += 36;
    wave3 += 48;
    wave4 += 48;
    wave5 += 60;
    wave6 += 20;
    wave7 += 28;

    *(volatile int16_t *)&phase1 = wave1;
    *(volatile uint16_t *)&phase2 = wave2;

    *(volatile int16_t *)&phase3 = wave3;
    *(volatile uint16_t *)&phase4 = wave4;
    *(volatile int16_t *)&phase5 = wave5;

    x -= lastDeltaX >> 14;
    work.x = x;
    work.y = 0;
    STORE_WIND(0, x);
    *(volatile int32_t *)&particleWind[1] = 0;
    *(volatile uint16_t *)&phase6 = wave6;
    *(volatile int16_t *)&phase7 = wave7;
    lastDeltaZ = lastStrength * sinDirection;
    zStep = lastDeltaZ >> 14;
    BIND1(zStep);
    z -= zStep;
    work.z = z;
    STORE_WIND(8, z);
#undef STORE_WIND
#undef LOOKUP
#undef TABLE_LOAD
#undef TABLE_INDEX
#undef BIND2
#undef BIND1
}
