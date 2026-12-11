/* Translation unit tu_060b7da4 (0x060B7DA4..0x060B8010, 620 bytes) */
#include "sh2.h"

extern void FUN_060b998c(void);
extern void FUN_060bf426(void);
extern u32 get_sr(void);     /* SH-2: stc sr,r0 */
extern void set_sr(u32 val); /* SH-2: ldc r4,sr */
extern void FUN_060b7c68(s16 err_code);
extern void FUN_060b82fc(u32 addr);

/* Frame counter in High Work RAM (pool literal 0x060C4754). */
#define P_060C4754 (*(u32 *)0x060C4754)

#define G_VER_STR_A ((const s8 *)0x060C554C)
#define G_VER_STR_B ((const s8 *)0x060C58D4)
#define G_BIT_TBL   ((const u32 *)0x060C567C)
#define G_USED_MASK (*(volatile u32 *)0x060C556C)
#define G_DEF_0     (*(volatile u32 *)0x060C5910)
#define G_DEF_1     (*(volatile u32 *)0x060C5918)
#define G_HANDLES   ((u8 * volatile *)0x060C4758)

#define ST_U32(st, off) (*(volatile u32 *)((st) + (off)))

#define G_060C556C (*(volatile u32 *)0x060C556C)
#define G_060C4754 (*(volatile u32 *)0x060C4754)
#define G_060C4758 0x060C4758u
#define G_060C567C 0x060C567Cu

/* @func 0x060B7DA4 DECOMPILED */
/* The interrupt-mask dance is the same idiom as FUN_060b2b9e: `stc sr` saved
 * in r14 as (sr >> 4) & 15, the mask raised with `and 0xFF0F` (mov.w word at
 * 0x060B7E2E) + `or #240`, and restored as (sr & 0xFF0F) | (saved << 4).
 * sh2.h has no control-register accessor, so the transfers use extern helpers.
 * Bumps the frame counter and runs the two per-frame helpers with interrupts
 * masked; the counter is read, incremented and stored back through the same
 * pool literal (`mov.l @r2,r2` / `add #1,r2` / `mov.l r2,@r3`). */
void FUN_060b7da4(void)
{
    u32 saved;

    saved = (get_sr() >> 4) & 15;
    set_sr((get_sr() & 0xFF0F) | 0x00F0);
    P_060C4754 = P_060C4754 + 1;
    FUN_060b998c();
    FUN_060bf426();
    set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));
}

static s32 local_strcmp(const s8 *a, const s8 *b)
{
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    return (s32)*a - (s32)*b;
}

/* @func 0x060B7DEA DECOMPILED */
void *FUN_060b7dea(u8 *work, u32 unused_arg, const u32 *para)
{
    u8 *st;
    u32 i;
    u32 *dst;
    u32 hdr_sz;

    (void)unused_arg;
    st = work + 52;

    if (local_strcmp(G_VER_STR_A, G_VER_STR_B) != 0) {
        FUN_060b7c68(0x0103);
        return (void *)0;
    }

    for (i = 0; i < 32; i++) {
        if ((G_USED_MASK & G_BIT_TBL[i]) == 0) {
            break;
        }
    }

    if (i == 32) {
        FUN_060b7c68(0x0101);
        return (void *)0;
    }

    dst = (u32 *)work;
    for (hdr_sz = 0; hdr_sz < 13; hdr_sz++) {
        dst[hdr_sz] = para[hdr_sz];
    }

    *(volatile u32 *)(work + 0x140) = para[0];
    ST_U32(st, 0x00) = G_DEF_0;
    ST_U32(st, 0xEC) = G_DEF_1;
    ST_U32(st, 0x04) = 0;
    ST_U32(st, 0x48) = 0;
    ST_U32(st, 0x4C) = 0;
    ST_U32(st, 0x50) = para[0];
    ST_U32(st, 0x54) = para[0];

    hdr_sz = (para[1] & 0x07FFU) + 0x0000B000U;
    ST_U32(st, 0x68) = hdr_sz;
    if (para[1] <= hdr_sz + 0x0800U) {
        FUN_060b7c68(0x0102);
        return (void *)0;
    }

    ST_U32(st, 0x64) = para[1] - ST_U32(st, 0x68);
    ST_U32(st, 0x58) = para[0];
    ST_U32(st, 0x5C) = ST_U32(st, 0x58) + ST_U32(st, 0x64);

    ST_U32(st, 0x08) = 0;
    ST_U32(st, 0x0C) = 0;
    ST_U32(st, 0x10) = 0;
    ST_U32(st, 0xF0) = 0;
    ST_U32(st, 0xF4) = 0;
    ST_U32(st, 0xF8) = 0;
    ST_U32(st, 0xFC) = 0;
    ST_U32(st, 0x100) = 0;
    ST_U32(st, 0x104) = 0;
    ST_U32(st, 0x108) = 0;
    ST_U32(st, 0x18) = 0;
    ST_U32(st, 0x1C) = 0;
    ST_U32(st, 0x20) = 0;
    ST_U32(st, 0x34) = 0;
    ST_U32(st, 0x38) = 0;
    ST_U32(st, 0x3C) = 0;
    ST_U32(st, 0xE8) = 0;
    ST_U32(st, 0x9C) = 1;
    ST_U32(st, 0xA0) = 0;
    ST_U32(st, 0x44) = 21;
    ST_U32(st, 0x78) = para[8];
    ST_U32(st, 0x80) = 0;
    ST_U32(st, 0x84) = 0;
    ST_U32(st, 0x88) = 0;
    ST_U32(st, 0x8C) = 0;
    ST_U32(st, 0x90) = 0;
    ST_U32(st, 0x40) = 0;

    G_USED_MASK |= G_BIT_TBL[i];
    G_HANDLES[i] = work;
    return (void *)&G_HANDLES[i];
}

/* @func 0x060B7F8E DECOMPILED */
/* Clears one bit of the flag word at 0x060C556C, or reports 0x0201 through
 * FUN_060b7c68 when the bit was not set.
 *
 *   idx  = ((s32)addr - 0x060C4758) >> 4;      -- `sub` then two `shar`
 *   bit  = *(u32 *)(0x060C567C + idx * 4);     -- pool 0x060B7FE4
 *   if ((*(u32 *)0x060C556C & bit) == 0) {     -- bool 1: tst / bf
 *       FUN_060b7c68(0x0201);                  -- tail call, r4 = inline half
 *       return;                                  0x0201 at 0x060B7FDA
 *   }
 *   FUN_060b82fc(addr);                        -- r4 is still the argument
 *   v = *(u32 *)0x060C556C & ~bit;
 *   *(u32 *)0x060C556C = v;
 *   if (v == 0) *(u32 *)0x060C4754 = 0;
 *
 * The `bf/s` at 0x060B7FB0 jumps past the literal pool to 0x060B7FE8, which is
 * why symbols.txt's 0x56 bytes stop short: the real extent ends at the `rts`
 * at 0x060B800E (the store of v is in the `bf/s` delay slot of the final
 * test). */
void FUN_060b7f8e(u32 addr)
{
    s32 idx;
    u32 bit;
    u32 v;

    idx = ((s32)addr - (s32)G_060C4758) >> 4;
    bit = *(volatile u32 *)(G_060C567C + idx * 4) & G_060C556C;
    if (bit == 0) {
        FUN_060b7c68(0x0201);
        return;
    }
    FUN_060b82fc(addr);
    v = G_060C556C & ~*(volatile u32 *)(G_060C567C + idx * 4);
    G_060C556C = v;
    if (v == 0)
        G_060C4754 = 0;
}
