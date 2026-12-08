/* ROM 0x060BAA84 */
// @func 0x060BAA84 DECOMPILED
#include "sh2.h"

#define TBL_060C5930 0x060C5930u   /* 16-byte handler records */

/* Dispatch through the table at 0x060C5930: the state word at +0x28 of the
 * object (the code computes it as (obj + 0xC)[7]) selects a 16-byte record and
 * the word at record+4 is the handler; it is called with obj+0xC. The
 * `jmp @r0` carries the epilogue in its delay slot. */
void FUN_060baa84(u32 obj)
{
    u32 *inner = (u32 *)(obj + 12);
    u32 state = inner[7];

    ((void (*)(u32 *))*(volatile u32 *)(TBL_060C5930 + state * 16 + 4))(inner);
}
