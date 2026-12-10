/* ROM 0x0602E408 */
// @func 0x0602E408 DECOMPILED
#include "sh2.h"

/* Sixteen-step subsystem bring-up, in ROM order:
 *   FUN_060acce8(0x0000FF00, 7)     (pool 0x0602E510 / 0x0602E514, r5 = 7)
 *   FUN_060acce8(60, 0)             (r4 = 60 in the delay slot, r5 = 0)
 *   FUN_060aca88(1, 1, 1)           (pool 0x0602E518, r4..r6 = 1)
 *   *(u8 *)0x060C3568 |= 4           (pool 0x0602E520, `or #4` then `mov.b`)
 *   *(u16 *)0x060C3556 &= 0x0000FFBF (pool 0x0602E51C / 0x0602E524; the same
 *                                    0xFFBF constant is reused from r3)
 *   sys_push_vblank_handlers(0x0602E4A2, 0)      (pools 0x0602E528 / 0x0602E52C)
 *   FUN_0600addc(0x0602E4B0)         (pools 0x0602E530 / 0x0602E534)
 *   FUN_060af224(&local)            (pool 0x0602E538; the frame slot at sp)
 *   FUN_060af3b2(0x00008000, 0, 0, 0x013F, 0x00DF)
 *        r4 = pool 0x0602E53C = 0x00008000, r5 = r6 = 0, r7 = word literal
 *        0x0602E508 = 0x013F, and `mov.l r3,@-r15` (r3 = word literal
 *        0x0602E506 = 0x00DF) pushes the fifth argument;
 *   FUN_060aea80(1)                 (pool 0x0602E544, r4 = 1)
 *   FUN_060aeb48()  twice           (pool 0x0602E548)
 *   FUN_060aea80(0x0000FFFF)        (pool 0x0602E54C)
 * The frame is `add #-4,r15` plus the 4-byte push, undone by `add #8,r15`. */
extern u32 FUN_060acce8(u32 a, u32 b);
extern u32 FUN_060aca88(u32 a, u32 b, u32 c);
extern u32 sys_push_vblank_handlers(u32 a, u32 b);
extern u32 FUN_0600addc(u32 a);
extern u32 FUN_060af224(u32 p);
extern u32 FUN_060af3b2(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 FUN_060aea80(u32 a);
extern u32 FUN_060aeb48(void);

void FUN_0602e408(void)
{
    u32 local;

    FUN_060acce8(0x0000FF00, 7);
    FUN_060acce8(60, 0);
    FUN_060aca88(1, 1, 1);
    *(u8 *)0x060C3568 = *(u8 *)0x060C3568 | 4;
    *(u16 *)0x060C3556 = *(u16 *)0x060C3556 & 0xFFBF;
    sys_push_vblank_handlers(0x0602E4A2, 0);
    FUN_0600addc(0x0602E4B0);
    FUN_060af224((u32)&local);
    FUN_060af3b2(0x00008000, 0, 0, 0x013F, 0x00DF);
    FUN_060aea80(1);
    FUN_060aeb48();
    FUN_060aeb48();
    FUN_060aea80(0x0000FFFF);
}
