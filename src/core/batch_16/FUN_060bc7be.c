/* ROM 0x060BC7BE */
// @func 0x060BC7BE DECOMPILED
#include "sh2.h"

extern void FUN_060bd240(u32 *);

/* Starts the job described by the three arguments if the slot is free.
 *   pool[0x060BC814] = 0x060C47F8  holds the pointer to the job structure
 *   mov.w 0x060BC80E (16-bit) = 0x0338  state dword inside that structure
 *   state != 0                     -> return -1
 *   *(u32 *)(s + 52) == arg1       -> return -5 (`cmp/eq r4,r2` / `bf`)
 *   otherwise: state = 1, then arg1, arg2 and arg3 go into s+0x338+4/+8/+12
 *   (r0 climbs 0x0338 -> 0x033C -> 0x0340 -> 0x0344, `mov #1,r3` is the
 *   state word), and `bsr 0x060BD240` receives r4 = r15, a four-byte frame
 *   slot; r0 = 0 on the single exit path that reaches 0x060BC804. */
#define G_060C47F8 (*(u32 *)0x060C47F8)

s32 FUN_060bc7be(u32 a, u32 b, u32 c)
{
    u32 slot[1];
    u32 base;

    base = G_060C47F8;
    if (sh2_rd32(base + sh2_rd16(0x060BC80E)) != 0)
        return -1;
    if (sh2_rd32(base + 52) == a)
        return -5;

    sh2_wr32(base + sh2_rd16(0x060BC80E), 1);
    sh2_wr32(base + sh2_rd16(0x060BC80E) + 4, a);
    sh2_wr32(base + sh2_rd16(0x060BC80E) + 8, b);
    sh2_wr32(base + sh2_rd16(0x060BC80E) + 12, c);

    FUN_060bd240(slot);
    return 0;
}
