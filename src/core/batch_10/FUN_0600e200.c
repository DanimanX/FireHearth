/* ROM 0x0600E200 */
// @func 0x0600E200 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600e3a4(s32, s8);

#define REC_060BFC4A 0x060BFC4Au

/* Pushes three characters of the name record at 0x060BFC4A into slots 0, 1
 * and 2 (record offsets 0, 10 and 20). The byte loads are plain `mov.b`, i.e.
 * sign-extended, hence the s8 parameter type. The third call is a tail call
 * (`bra FUN_0600e3a4` with the epilogue in the delay slot). */
void FUN_0600e200(void)
{
    const volatile s8 *rec = (const volatile s8 *)REC_060BFC4A;

    FUN_0600e3a4(0, rec[0]);
    FUN_0600e3a4(1, rec[10]);
    FUN_0600e3a4(2, rec[20]);
}
