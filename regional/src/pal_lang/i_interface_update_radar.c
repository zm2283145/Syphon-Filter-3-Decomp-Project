/* Localized PAL version of src/recovered/i_interface_update_radar.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

void iInterfaceUpdateRadar(uint8_t *interface)
{
    typedef struct { int32_t xyz[3]; } RadarOrigin;
    typedef struct { int16_t xyz[3]; } RadarAxis;
    typedef struct { RadarAxis axis[3]; } RadarRotation;
    typedef struct {
        RadarRotation rotation;
        int16_t pad;
        int32_t origin[3];
    } RadarTransform;
    extern uint16_t RadarHorizontalScale[];
    extern const RadarAxis RadarVerticalAxis;
    extern const RadarOrigin RadarBasisOrigin;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t radarBlinkPeriod, radarBlinkCountdown;
    extern uint8_t radarBlinkState;
    extern int16_t gInterfaceHighlightSlot, radarHighlightLimit;
    extern void InterfaceRadarAddGobj(uint8_t *, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, void *, void *);
    extern void iInterfaceRadarDeactivate(uint8_t *iface);
    extern void iInterfaceRadarActivate(uint8_t *iface);
    extern void MatrixNormal_0(RadarTransform *src, RadarTransform *dst);
    extern void MulMatrix0(const RadarTransform *lhs, const RadarTransform *rhs,
                           RadarTransform *out);
    extern void iInterfaceUpdatePointers(uint8_t *iface, uint8_t *transform);
    extern void iInterfaceThreatSetPosition(uint8_t *iface, const uint8_t *transform);
    extern int32_t iInterfaceThreatSetLevel(uint8_t *entry);
    extern int32_t EGSMathFIXMul(int32_t lhs, int32_t rhs);
    extern void iInterfaceThreatAdd(uint8_t *iface, int index);
    extern void iInterfaceThreatRemove(uint8_t *iface, int index);
    extern void iInterfaceThreatBlink(uint8_t *iface);
    RadarTransform view, basis, prepared;
    RadarRotation axes;
    RadarAxis x, z;
    register uint8_t *iface __asm__("$18") = interface;
    register uint32_t *anchor __asm__("$20");
    register RadarTransform *viewPtr __asm__("$16");
    register int32_t index __asm__("$17");
    register int32_t slotOffset __asm__("$19");
    register int32_t component __asm__("$2");
    register int32_t depth __asm__("$3");
    register RadarTransform *viewSource __asm__("$4");
    register RadarTransform *viewTarget __asm__("$5");
    uint8_t *seat, *camera;
    register uint32_t position __asm__("$3");
    register const volatile RadarTransform *input __asm__("$3");
    int32_t level;

    __asm__ volatile ("" : "=r"(iface) : "0"(iface) : "memory");
    component = RadarHorizontalScale[0];
    __asm__ ("" : "=r"(component) : "0"(component));
    anchor = (uint32_t *)(iface + (744 + PAL_HUD_SHIFT));
    __asm__ ("" : "=r"(component), "=r"(anchor) : "0"(component), "1"(anchor));
    x.xyz[1] = 0;
    x.xyz[2] = 0;
    x.xyz[0] = component;
    axes.axis[0] = x;
    __asm__ ("" : : : "memory");
    component = RadarHorizontalScale[1];
    __asm__ ("" : "=r"(component) : "0"(component));
    z.xyz[0] = 0;
    z.xyz[1] = 0;
    z.xyz[2] = component;
    axes.axis[1] = z;
    axes.axis[2] = RadarVerticalAxis;
    prepared.rotation = axes;
    *(RadarOrigin *)prepared.origin = RadarBasisOrigin;
    basis = prepared;
    __asm__ ("" : : : "memory");

    {
        register uint8_t *packet __asm__("$16");
        register uint32_t color __asm__("$2");
        register uint32_t blink __asm__("$2") = radarBlinkState;
        int16_t period;
        packet = iface + (2320 + PAL_HUD_SHIFT);
        if (blink) {
            InterfaceSetRadarWorldRadius(20);
            blink = radarBlinkState;
            __asm__ ("" : "=r"(blink) : "0"(blink));
            if (blink) {
                color = 0x28006E64;
                goto applyColor;
            }
        }
        color = 0x28503028;
applyColor:
        __asm__ ("" : "=r"(color) : "0"(color));
        *(uint32_t *)(iface + (2332 + PAL_HUD_SHIFT)) = color;
        packet[15] |= 2;
        if (radarBlinkState && gInterfaceHighlightSlot != -1 && radarHighlightLimit < 20)
            InterfaceRadarAddGobj(iface, gInterfaceHighlightSlot);
        period = radarBlinkPeriod;
        if (period != 0) {
            if (--radarBlinkCountdown == 0) {
                radarBlinkCountdown = period;
                radarBlinkState = !radarBlinkState;
                if (radarBlinkState)
                    SysPlaySong(5, 7, 0, 0);
            }
        } else {
            radarBlinkState = 0;
        }
    }

    {
        register int32_t left __asm__("$2") = *(int32_t *)(iface + 12);
        register int32_t top __asm__("$3") = *(int32_t *)(iface + 24);
        register uint32_t previous __asm__("$4") = *anchor;
        __asm__ ("" : "=r"(left), "=r"(top), "=r"(previous) : "0"(left), "1"(top), "2"(previous));
        left += 24;
        top -= 20;
        __asm__ ("" : "=r"(left), "=r"(top) : "0"(left), "1"(top));
        left &= 0xffff;
        top = (uint32_t)top << 16;
        position = left | top;
        __asm__ ("" : "=r"(position) : "0"(position));

        if (previous != position) {
            uint8_t multiplayer = gMultiPlayerFlag;
            *anchor = position;
            if (!multiplayer) {
                iInterfaceRadarDeactivate(iface);
                iInterfaceRadarActivate(iface);
            }
        }
    }
    __asm__ ("" : "=r"(anchor) : "0"(anchor));

    seat = *(uint8_t **)(iface + 32);
    camera = **(uint8_t ***)(seat + 248);
    input = *(const volatile RadarTransform **)camera;
    __asm__ ("" : "=r"(input) : "0"(input));
#define RADAR_LOAD(axisIndex, componentIndex)                                 \
    component = (uint16_t)input->rotation.axis[axisIndex].xyz[componentIndex]; \
    __asm__ ("" : "=r"(component), "=r"(input) : "0"(component), "1"(input))
#define RADAR_SAVE(axisIndex, componentIndex, sign)                          \
    component = sign component;                                             \
    __asm__ ("" : "=r"(component) : "0"(component));                          \
    view.rotation.axis[axisIndex].xyz[componentIndex] = component;           \
    __asm__ ("" : : : "memory")
#define RADAR_COPY(axisIndex, componentIndex, sign) \
    RADAR_LOAD(axisIndex, componentIndex);         \
    RADAR_SAVE(axisIndex, componentIndex, sign)
    RADAR_COPY(0, 0, +);
    RADAR_COPY(0, 1, -);
    RADAR_COPY(0, 2, +);
    RADAR_COPY(1, 0, -);
    RADAR_COPY(1, 1, +);
    RADAR_COPY(1, 2, -);
    RADAR_LOAD(2, 0);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$16");
    viewPtr = &view;
    __asm__ ("" : "=r"(viewPtr), "=r"(component) : "0"(viewPtr), "1"(component));
    RADAR_SAVE(2, 0, +);
    RADAR_LOAD(2, 1);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$4");
    viewSource = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewSource) : "0"(component), "1"(viewSource));
    RADAR_SAVE(2, 1, -);
    RADAR_LOAD(2, 2);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$5");
    viewTarget = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewTarget) : "0"(component), "1"(viewTarget));
    RADAR_SAVE(2, 2, +);
#undef RADAR_COPY
#undef RADAR_SAVE
#undef RADAR_LOAD
    component = input->origin[0];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$17");
    index = 0;
    __asm__ ("" : "=r"(index), "=r"(component) : "0"(index), "1"(component));
    view.origin[0] = component;
    component = input->origin[1];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$19");
    slotOffset = 4;
    __asm__ ("" : "=r"(slotOffset), "=r"(component) : "0"(slotOffset), "1"(component));
    view.origin[1] = -component;
    __asm__ ("" : : : "memory");
    depth = input->origin[2];
    __asm__ ("" : "=r"(depth), "=r"(index), "=r"(slotOffset)
                : "0"(depth), "1"(index), "2"(slotOffset));
    view.rotation.axis[2].xyz[1] = 0;
    view.rotation.axis[1].xyz[2] = 0;
    view.rotation.axis[1].xyz[0] = 0;
    view.rotation.axis[0].xyz[1] = 0;
    view.rotation.axis[1].xyz[1] = 4096;
    view.origin[2] = depth;
    MatrixNormal_0(viewSource, viewTarget);
    TransposeMatrix((const uint8_t *)viewPtr, (uint8_t *)viewPtr);
    {
        volatile int32_t *origin = view.origin;
        int32_t x = origin[0], y = origin[1], z = origin[2];
        view.origin[0] = x;
        view.origin[1] = y;
        view.origin[2] = z;
    }
    iInterfaceUpdatePointers(iface, (uint8_t *)viewPtr);
    MulMatrix0(&basis, viewPtr, viewPtr);
    iInterfaceThreatSetPosition(iface, (const uint8_t *)viewPtr);

    do {
        register uint8_t *entry __asm__("$16") = (uint8_t *)anchor + slotOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(index));
        if (*(uint32_t *)entry) {
            int32_t amount = iInterfaceThreatSetLevel(entry);
            level = amount;
            if (amount > 0) {
                amount = EGSMathFIXMul(*(int32_t *)(iface + 96), 4096 - amount);
                level = amount;
                *(int32_t *)(iface + 96) = amount;
            }
            __asm__ ("" : : "m"(level));
            if (!*(uint32_t *)(entry + 8))
                iInterfaceThreatAdd(iface, index);
        } else if (*(uint32_t *)(entry + 8)) {
            iInterfaceThreatRemove(iface, index);
        }
        ++index;
        slotOffset += 128;
    } while (index < 12);
    iInterfaceThreatBlink(iface);
}
