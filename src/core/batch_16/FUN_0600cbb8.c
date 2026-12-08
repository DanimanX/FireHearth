/* ROM 0x0600CBB8 */
// @func 0x0600CBB8 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600c338(u32, u32);

/* Validates the object whose 32-bit field at +108 is non-null:
 *   r14 = *(u32 *)(r4 + 108)               (mov #108,r0 / mov.l @(r0,r4),r14)
 *   if (r14 == 0) return -1
 *   if ((*(u16 *)(r14 + 92) & 1) != 1) return -1
 *   r4 = FUN_0600c338(r4, r14)             (delay slot `mov r14,r5`)
 *   index = ((u16)(r4 + 0x2000) & 0xC000) >> 13
 *            pool[0x0600CC90] = 0x2000, mask 0x0000C000, 13 x `shar`
 *   if (*(u8 *)(0x06058160 + index) != *(u8 *)(r14 + 24)) return -1
 *            pool[0x0600CC9C] = 0x06058160, `mov.b @(24,r14)`
 *   *(u8 *)0x060A4856 = 1
 *   if ((*(u16 *)0x060A13D2 & *(u16 *)0x060BFBBC) == 0) return -1  (`tst`)
 *   return *(u8 *)(r14 + 251)               pool[0x0600CC92] = 0x00FB
 * Both failure paths load -1 into r0 and the success path zero-extends the
 * byte, so a signed 32-bit result covers every value. */
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A4856 (*(u8 *)0x060A4856)
#define G_060BFBBC (*(u16 *)0x060BFBBC)

s32 FUN_0600cbb8(u32 obj)
{
    u32 item;
    u32 index;

    item = *(u32 *)(obj + 108);
    if (item == 0)
        return -1;
    if ((sh2_rd16(item + 92) & 1) != 1)
        return -1;

    index = ((u16)(FUN_0600c338(obj, item) + 0x2000) & 0xC000) >> 13;
    if (sh2_rd8(0x06058160 + index) != sh2_rd8(item + 24))
        return -1;

    G_060A4856 = 1;
    if ((G_060A13D2 & G_060BFBBC) == 0)
        return -1;

    return (s32)sh2_rd8(item + sh2_rd16(0x0600CC92));
}
