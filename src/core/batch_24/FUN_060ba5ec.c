/* ROM 0x060BA5EC */
// @func 0x060BA5EC DECOMPILED
#include "sh2.h"

extern s32 FUN_060ba4dc(u32 a, u16 *out, u32 n);

/* Reads the two halfwords of a record with FUN_060ba4dc (12-byte frame, the
 * second output buffer at frame +8, the first at frame +0; r6 is the constant 2
 * and r4 the record pointer) and stores each return code through `err`:
 *
 *   r = FUN_060ba4dc(a, &hi, 2);  *err = r;  if (r != 0) return 0;
 *   r = FUN_060ba4dc(a, &lo, 2);  *err = r;  if (r != 0) return 0;
 *   return (s16)lo;                       (`mov.w` from the frame slot
 *                                          sign-extends, hence the signed
 *                                          return value)
 * The return code stores are `mov.l r0,@r14`, so `err` is a long pointer. */
s32 FUN_060ba5ec(u32 a, u32 *err)
{
    u16 hi;
    u16 lo;
    s32 r;

    r = FUN_060ba4dc(a, &hi, 2);
    *err = (u32)r;
    if (r != 0)
        return 0;

    r = FUN_060ba4dc(a, &lo, 2);
    *err = (u32)r;
    if (r != 0)
        return 0;

    return (s32)(s16)lo;
}
