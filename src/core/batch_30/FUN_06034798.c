/* ROM 0x06034798 */
// @func 0x06034798 DECOMPILED
#include "sh2.h"

/* Enqueues two command words and steps a counter, with an embedded literal
 * pool between 0x060347EC and 0x0603482B (the two branches at 0x060347BC /
 * 0x060347D6 and 0x060347E4 jump over it to the common tail at 0x0603482C).
 *
 *   r6 = 0x06074430, r5 = 0x0607AF8C (byte cursor), r0 = 0x060A6CE8 (queue)
 *   *(u16 *)0x06074430 = 0x0656          (word literal 0x060347F0)
 *   idx = *(u8 *)0x0607AF8C;             (`mov.b @r5,r2` / `add #1` / store)
 *       *(u8 *)0x0607AF8C = idx + 1;
 *   idx = (u8)(idx + 1 - 1);             (`add #-1` / `extu.b` / `shll2`)
 *   *(u32 *)(0x060A6CE8 + idx*4) = 0x00020656;   (pool 0x06034820)
 *   `mov.w @r7,r0` / `extu.w` / `tst #8` -> when bit 8 of 0x060A13D2
 *   (pool 0x06034824) is set: decrement the word at 0x060A49EC (pool
 *   0x06034828) and, if it went negative (`exts.w` / `cmp/pz`), store 11
 *   there (`rts` delay slot) and return 11.
 *   `tst #4` -> when bit 4 is set: increment the same word and, if it is
 *   greater than 11 (`cmp/gt r2,r3`), store 0 and return 0.
 *   Common tail 0x0603482C: *(u16 *)0x06074430 = 0x0664 (word literal
 *   0x06034902), the same queue push with payload 0x00020664 (pool
 *   0x06034910), then `rts`; r0 still holds 0x060A6CE8 (pool 0x0603490C)
 *   at that point, which is what the tail returns. */
u32 FUN_06034798(void)
{
    u32 idx;

    *(u16 *)0x06074430 = 0x0656;
    idx = *(u8 *)0x0607AF8C;
    *(u8 *)0x0607AF8C = (u8)(idx + 1);
    *(u32 *)(0x060A6CE8 + ((u8)idx << 2)) = 0x00020656;

    if ((*(u16 *)0x060A13D2 & 8) != 0) {
        s16 v = (s16)(*(u16 *)0x060A49EC - 1);

        *(u16 *)0x060A49EC = (u16)v;
        if (v < 0) {
            *(u16 *)0x060A49EC = 11;
            return 11;
        }
    }

    if ((*(u16 *)0x060A13D2 & 4) != 0) {
        s16 v = (s16)(*(u16 *)0x060A49EC + 1);

        *(u16 *)0x060A49EC = (u16)v;
        if (v > 11) {
            *(u16 *)0x060A49EC = 0;
            return 0;
        }
    }

    *(u16 *)0x06074430 = 0x0664;
    idx = *(u8 *)0x0607AF8C;
    *(u8 *)0x0607AF8C = (u8)(idx + 1);
    *(u32 *)(0x060A6CE8 + ((u8)idx << 2)) = 0x00020664;
    return 0x060A6CE8;
}
