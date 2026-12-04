#include "sf3/recovered.h"

/* ServiceCallbacks: SYPHON.MAP name by position (between EGSDeviceUnhang/EmergencyPrintNum and
 * EGSDeviceCounterInitSystemClock; SF3 keeps only the core of SF2's 1020-byte routine). Root-counter interrupt
 * service: advances the tick count; if a protected call (EGSDeviceProtectedCall) has run past its tick budget, calls
 * its timeout callback once and redirects the interrupted thread (TCB pointer at 0x110: +136 EPC, +132 saved word) to
 * EGSDeviceProtectReturn; counts ticks while enabled; then runs the periodic counter callbacks, each one when its
 * countdown reaches 1 (countdown reloaded from the period). The sf_* global names are guesses. */
extern uint32_t sf_device_tick_80121AE0;
extern uint32_t sf_protect_start_tick_80121AF0;
extern uint32_t sf_protect_saved_ra_80121AF8;
extern SfAddress sf_protect_timeout_cb_80121AFC;
extern uint8_t sf_protect_fired_80121B02;
extern uint8_t sf_counter_tick_enable_80121AB0;
extern uint32_t sf3_clock_counter_word;
extern void EGSDeviceProtectReturn(void);

typedef struct SfCounterCallback {
    void (*fn)(struct SfCounterCallback *self);
    uint32_t period;
    uint32_t countdown;
    struct SfCounterCallback *next;
} SfCounterCallback;

void ServiceCallbacks(void)
{
    uint8_t *tcb = *(uint8_t **)0x110;
    SfCounterCallback *cb;
    SfCounterCallback *next;
    uint32_t ra;
    void (*fn)(SfCounterCallback *);

    sf_device_tick_80121AE0++;
    if (sf_protect_start_tick_80121AF0 != 0 && sf_protect_fired_80121B02 == 0 && sf_protect_start_tick_80121AF0 + 1 < sf_device_tick_80121AE0) {
        if (sf_protect_timeout_cb_80121AFC != 0)
            ((void (*)(void))sf_protect_timeout_cb_80121AFC)();
        ra = sf_protect_saved_ra_80121AF8;
        sf_protect_fired_80121B02 = 1;
        *(SfAddress *)(tcb + 136) = (SfAddress)EGSDeviceProtectReturn;
        *(uint32_t *)(tcb + 132) = ra;
    }
    if (sf_counter_tick_enable_80121AB0 == 1)
        sf3_clock_counter_word++;
    cb = (SfCounterCallback *)gCounterCallbackList;
    if (cb != 0 && gIsCounterCallbackCodeInProgress != 1) {
        gIsCounterCallbackCodeInProgress = 1;
        do {
            next = cb->next;
            if (cb->countdown == 1) {
                uint32_t period = cb->period;
                fn = cb->fn;
#ifdef SF_PS1_MATCHING
                /* Retail reads both callback fields before reloading the countdown. */
                __asm__("" ::: "memory");
#endif
                cb->countdown = period;
                fn(cb);
            } else {
                cb->countdown--;
            }
            cb = next;
        } while (cb != 0);
        gIsCounterCallbackCodeInProgress = 0;
    }
}