#ifndef SF3_SCRATCHPAD_H
#define SF3_SCRATCHPAD_H

/*
 * Scratchpad stack switch (shared macro pair).
 *
 * Retail runs several heavy update passes with the stack pointer moved into
 * the 1 KB scratchpad: the caller's SP is saved at 0x1F8003FC and SP is set
 * to 0x1F8003DC; afterwards SP is reloaded from 0x1F8003FC.  C cannot
 * express a stack switch, so the original used inline assembly here (user
 * decision 2026-12-03 10:44: instruction-emitting inline asm is allowed for
 * this).  Every function using these macros is listed in
 * agents/_claims/INLINE-ASM-FUNCTIONS.txt.
 *
 * SF_SCRATCHPAD_STACK_ENTER()  save SP, switch to the scratchpad stack
 * SF_SCRATCHPAD_STACK_LEAVE()  restore the saved SP
 * SF_SCRATCHPAD_CALL(call)     ENTER; call; LEAVE  (call is ordinary C)
 * SF_SCRATCHPAD_CALL1(fn, arg) the same for a one-argument call whose
 *                              jal is part of the switch sequence (retail
 *                              fills the jal delay slot with the restore)
 * SF_LOAD_DELAY_NOP()          the load-delay nop the original assembler
 *                              inserted when the instruction after a LEAVE
 *                              reads SP (e.g. the epilogue's RA reload)
 *
 * Host builds keep the C calls and drop the stack switch.
 */

#define SF_SCRATCHPAD_SAVED_SP 1020 /* 0x1F8003FC */
#define SF_SCRATCHPAD_STACK_ENTER_ASM                                        \
    ".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t"                    \
    "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at"
#define SF_SCRATCHPAD_STACK_LEAVE_ASM "lui $29, 0x1f80\n\tlw $29, 1020($29)"

#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_STACK_ENTER() __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM)
#define SF_SCRATCHPAD_STACK_LEAVE() __asm__ volatile (SF_SCRATCHPAD_STACK_LEAVE_ASM)
#define SF_LOAD_DELAY_NOP() __asm__ volatile ("nop")
#define SF_SCRATCHPAD_CALL1(fn, arg)                                         \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tjal " #fn "\n\t"                       \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                          \
                      : : "r" (arg)                                          \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_STACK_ENTER() ((void)0)
#define SF_SCRATCHPAD_STACK_LEAVE() ((void)0)
#define SF_LOAD_DELAY_NOP() ((void)0)
#define SF_SCRATCHPAD_CALL1(fn, arg) fn(arg)
#endif

#define SF_SCRATCHPAD_CALL(call)                                             \
    do {                                                                     \
        SF_SCRATCHPAD_STACK_ENTER();                                         \
        call;                                                                \
        SF_SCRATCHPAD_STACK_LEAVE();                                         \
    } while (0)

#endif