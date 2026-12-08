/* ROM 0x060B8976 */
// @func 0x060B8976 DECOMPILED
#include "sh2.h"

/* r4 points at a pointer; the object it points to gets arg1 stored at +0x68,
 * and then the function tail-calls FUN_060b8586 with the original pointer
 * (`bra` after restoring r14 and pr).  FUN_060b8586 takes a single argument,
 * so the incoming r5 is not forwarded. */
extern void FUN_060b8586(u32 *p);

void FUN_060b8976(u32 *p, u32 value)
{
    u32 *obj = (u32 *)*p;

    *(u32 *)((u8 *)obj + 0x68) = value;
    FUN_060b8586(p);
}
