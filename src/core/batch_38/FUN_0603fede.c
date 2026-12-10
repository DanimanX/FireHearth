/* ROM 0x0603FEDE */
// @func 0x0603FEDE DECOMPILED
#include "sh2.h"

extern void FUN_06007ac8(u32 dst_index, u32 count, const void *src);
extern void FUN_0603ffa6(u32 slot);

/* Allocates the first free 200-byte entry in the table at 0x060A630C
 * (marked by a negative first byte), initializes its bounding box and
 * metadata, uploads 16 entries from 0x0607493C via FUN_06007ac8, and
 * optionally invokes FUN_0603ffa6 if type < 4. Returns the entry pointer. */
u32 FUN_0603fede(s16 x1, s16 y1, s16 x2, s16 y2, s16 type, u32 cb)
{
    u32 slot;
    u32 box;

    *(s16 *)0x060A694C += 1;
    slot = 0x060A630C;
    while (*(s8 *)slot >= 0) {
        slot += 200;
    }

    box = slot + 4;
    *(s16 *)(box + 0) = (s16)(x1 + 8);
    *(s16 *)(box + 8) = (s16)(x1 + 8);
    *(s16 *)(box + 2) = (s16)(y1 + 8);
    *(s16 *)(box + 10) = (s16)(y1 + 8);
    *(s16 *)(box + 4) = (s16)(x2 - 8);
    *(s16 *)(box + 12) = (s16)(x2 - 8);
    *(s16 *)(box + 6) = (s16)(y2 - 8);
    *(s16 *)(box + 14) = (s16)(y2 - 8);

    *(s8 *)(slot + 0) = (s8)type;
    *(s16 *)(slot + 28) = 0;
    *(s16 *)(slot + 20) = 0;
    *(s16 *)(slot + 22) = 0;
    *(u32 *)(slot + 196) = cb;
    *(s16 *)(slot + 24) = 16;
    *(s16 *)(slot + 26) = 16;
    *(s16 *)(slot + 30) = 16;
    *(s16 *)(slot + 32) = 16;
    *(s8 *)(slot + 1) = *(s8 *)0x060BFC49;
    *(s8 *)(slot + 2) = 0;
    *(s8 *)(slot + 34) = 0;
    *(s8 *)(slot + 3) = 0;

    *(s8 *)0x060A48F9 = 0;
    FUN_06007ac8(0x02E0, 16, (const void *)0x0607493C);

    if (type < 4) {
        FUN_0603ffa6(slot);
    }

    return slot;
}
