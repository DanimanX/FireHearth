/* ROM 0x06013824 */
// @func 0x06013824 DECOMPILED
#include "sh2.h"

/* Advances a 16-bit phase accumulator at obj+0xA6 by the value at obj+0x112,
 * then refreshes the two derived position words of the object from the
 * 16.16 table at 0x06056AF0.
 *
 * Evidence (mov.w literals read from the image: 0x0601388A = 0x00A6,
 * 0x06013892 = 0x00F4, 0x06013894 = 0x4000, 0x06013896 = 0x00F8):
 *   r0 = 0xA6; `mov.w @(r0,r14),r2` + `add #108,r3` / `add r14,r3` /
 *   `mov.w @r3,r3` (offset 0x112) and `mov.w r2,@(r0,r14)` -> the add.
 *   `add #86,r0` (0xA6+86 = 0xFC) / `mov.l @(r0,r14),r5` is the multiplier
 *   for the fixed-point helper: pool 0x060138C4 = 0x060B1B94 is
 *   `dmuls.l r4,r5` + `xtrct`, so it reads r4 and r5.
 *   The table index is `extu.w` + `shlr2`x3 + `shll2` on the accumulator,
 *   i.e. (phase >> 6) * 4, and the entry is `mov.l @(r0,r4),r4` with
 *   pool 0x060138C0 = 0x06056AF0.
 *   `mov.w 0x6013892` = 0xF4 re-reads *(u32*)(obj+0xF4) and adds it to the
 *   helper result, stored at obj+28.
 *   obj+32 += obj+44 (`mov.l @(44,r14)`).
 *   The second table index is built from `neg r1` + 0x4000 + `extu.w`, and
 *   the result is negated into obj+0xF8 (`mov.w 0x6013896` = 0xF8).
 *   r0 holds 0xF8 at the `rts`, which is the offset register, so the routine
 *   returns nothing. */
extern s32 FUN_060b1b94(s32 a, s32 b);

#define TBL_06056AF0 ((const s32 *)0x06056AF0u)

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x2C - 0x24];
    s32 unk2C;
    u8 pad30[0xA6 - 0x30];
    u16 phase;
    u8 padA8[0xF4 - 0xA8];
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    u8 pad100[0x112 - 0x100];
    s16 phase_step;
} Obj_06013824;

void FUN_06013824(Obj_06013824 *obj)
{
    obj->phase += obj->phase_step;
    obj->unk1C = FUN_060b1b94(TBL_06056AF0[obj->phase >> 6], obj->unkFC) + obj->unkF4;
    obj->unk20 += obj->unk2C;
    obj->unkF8 = -TBL_06056AF0[((u16)(0x4000 - obj->phase)) >> 6];
}
