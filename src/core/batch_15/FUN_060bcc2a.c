/* ROM 0x060BCC2A */
// @func 0x060BCC2A DECOMPILED
#include "sh2.h"

/* Reads a 12-byte frame of three words through FUN_060bdbbc:
 *   r4 = sp+4, r5 = sp+8, r6 = sp+0   (`mov r15,rX` + `add #4/#8`)
 *   if (FUN_060bdbbc(&a, &b, &c) != 0) return -10;
 *   FUN_060bd8ba();
 *   return c;                          (`mov.l @r15,r0`, i.e. sp+0 = the
 *                                        *third* argument's slot)
 * Ghidra's local_10 is the same sp+0 word. -10 is the error code reported
 * when the sub-status query fails; its meaning is not confirmed. */
extern s32 FUN_060bdbbc(s32 *a, s32 *b, s32 *c);
extern void FUN_060bd8ba(void);

s32 FUN_060bcc2a(void)
{
    s32 a;
    s32 b;
    s32 c;

    if (FUN_060bdbbc(&a, &b, &c) != 0)
        return -10;
    FUN_060bd8ba();
    return c;
}
