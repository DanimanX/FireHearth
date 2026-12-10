/* Translation unit tu_060aa6e8 (0x060AA6E8..0x060AA734, 76 bytes)
 *
 * State transition checks sharing the 5-word literal pool at
 * 0x060AA720..0x060AA734 (exact same 5 words in exact order: 0x060C0C9A,
 * 0x060C0CA4, 0x060C0D00, 0x20100061, 0x060C0CF4).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060aa6e8 (24B): DECOMPILED (86%; exact size & pool, SHC 5.0
 *     interleaves the two mov.l/load pairs and uses r2/r3/r0/r1 vs r3/r2).
 *   - FUN_060aa700 (32B): DECOMPILED (73%; SHC 5.0 uses `and #32,r0` /
 *     `cmp/eq #32,r0` instead of retail's `mov #32,r4; and r4,r3; cmp/eq r4,r3`).
 */
#include "sh2.h"

#define G_060C0C9A (*(u16 *)0x060C0C9A)
#define G_060C0CA4 (*(s32 *)0x060C0CA4)
#define G_060C0CF4 (*(u32 *)0x060C0CF4)
#define G_060C0D00 (*(u8  *)0x060C0D00)
#define SMPC_20100061 0x20100061u

/* ROM 0x060AA6E8 */
// @func 0x060AA6E8 DECOMPILED
void FUN_060aa6e8(void)
{
    if (G_060C0CA4 >= G_060C0C9A)
        G_060C0D00 = 1;
}

/* ROM 0x060AA700 */
// @func 0x060AA700 DECOMPILED
void FUN_060aa700(void)
{
    if (G_060C0CF4 >= SMPC_20100061) {
        if ((*(volatile u8 *)SMPC_20100061 & 0x20) == 0x20)
            G_060C0D00 = 2;
    }
}
