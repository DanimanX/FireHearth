/* ROM 0x06016678 */
// @func 0x06016678 DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(u32, u32, u32);
extern void FUN_06017054(u32);
extern void FUN_0600b006(u32, u32);

/* Feeds a freshly spawned object through two helpers and marks it done.
 *   pool[0x06016718] = 0x0609AB03  flag byte; `tst r0,r0` selects the arm
 *   pool[0x06016704] = 0x0602C84C  jsr with r4 = 3, r6 = 5 and r5 = byte + 4
 *                                  (flag clear) or byte + 17 (flag set)
 *   pool[0x060166F4] (16-bit) = 0x00FB  offset of the object byte in r14
 *   the two arms load r4 = 0 / r4 = 1 right before `bsr FUN_06017054`
 *   pool[0x06016700] = 0x0600B006  jsr with r4 = r14 + 20 (delay slot)
 *   pool[0x06016710] = 0x060BFC4A  byte table base
 *   pool[0x0601671C] = 0x0605A654  dword table base
 *   pool[0x06016720] = 0x060A4857  byte flag, set to 1 at the end
 * The index math is `shll2` twice (= x16) for the dword table, and
 * `shll2`/`add`/`shll` (= x10) plus `exts.b` for the byte table, so the byte
 * index is sign-extended: `add r5,r1` with r5 = (s8)(byte * 10). */
#define G_0609AB03 (*(u8 *)0x0609AB03)
#define G_060A4857 (*(u8 *)0x060A4857)

void FUN_06016678(u8 *obj)
{
    u32 index;
    u32 sel;

    index = sh2_rd8((u32)obj + sh2_rd16(0x060166F4));
    if (G_0609AB03 == 0) {
        FUN_0602c84c(3, index + 4, 5);
        sel = 0;
    } else {
        FUN_0602c84c(3, index + 17, 5);
        sel = 1;
    }
    FUN_06017054(sel);

    {
        u32 q = 0x060BFC4A + (u32)(s8)((u8)index * 10);
        u32 e = 0x0605A654 + index * 16;

        FUN_0600b006((u32)(obj + 20),
                     *(u32 *)(e + (u32)sh2_rd8(q) * 4));
    }

    obj[12] = 8;
    obj[14] = 0;
    G_060A4857 = 1;
}
