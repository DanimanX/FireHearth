/* ROM 0x0604FF96 */
// @func 0x0604FF96 DECOMPILED
#include "sh2.h"

/* Initialises one object: sub-init at +0x14, mode byte +0x0C = 5, a second
 * init pass, a constant store at +0x18, then a tail call installing the
 * per-object limit (0x00026666). */
#define K_LIMIT 0x00026666u

extern void FUN_0600b006(u32 obj, u32 table);
extern u32  FUN_0600ce9a(u32 obj, u32 arg);
extern void FUN_0600cfd4(u32 obj, u32 limit, u32 a, u32 b);

void FUN_0604ff96(u32 obj)
{
    u8 *p = (u8 *)obj;

    FUN_0600b006(obj + 0x14, 0x06082458);
    *(volatile u8 *)(p + 0x0C) = 5;
    *(volatile u8 *)(p + 0x18) = (u8)FUN_0600ce9a(obj, 1);
    FUN_0600cfd4(obj, K_LIMIT, 1, 0);
}
