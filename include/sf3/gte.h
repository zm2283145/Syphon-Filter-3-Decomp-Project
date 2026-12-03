#ifndef SF3_GTE_H
#define SF3_GTE_H

/*
 * GTE (coprocessor 2) operations, written with the macro names of Sony's
 * PsyQ inline_c.h.  C cannot express coprocessor-2 transfers, so the
 * original used these inline-asm macros (user decision 2026-12-03 10:44).
 * Every function using them is listed in
 * agents/_claims/INLINE-ASM-FUNCTIONS.txt.  Add further macros here,
 * keeping Sony's names and operand order.
 */

#ifdef SF_PS1_MATCHING
/* Load the background colour RBK/GBK/BBK (control registers 13-15). */
#define gte_ldbkdir(r0, r1, r2)                                              \
    __asm__ volatile ("ctc2 %0, $13\n\tctc2 %1, $14\n\tctc2 %2, $15"         \
                      : : "r" (r0), "r" (r1), "r" (r2))
#else
#define gte_ldbkdir(r0, r1, r2) ((void)(r0), (void)(r1), (void)(r2))
#endif

#endif