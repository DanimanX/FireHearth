/* Translation unit tu_060b7a48 (0x060B7A48..0x060B7B24, 220 bytes)
 *
 * Sega CD / CDC command block helpers sharing intra-TU branches
 * (FUN_060b7a5a -> bra FUN_060b7a70, FUN_060b7a5e -> bsr FUN_060b7a70)
 * and literal pools.
 */
#include "sh2.h"

extern int  get_imask(void);
extern void set_imask(int mask);
extern u32  FUN_060b78de(u32 a, u32 b, void *block);
extern void FUN_060b7b24(void *block, void *dst);

u32 FUN_060b7a70(u32 a1, u32 a2, u8 *block, u32 flag);

typedef struct { u8 b[8]; }  blk8_t;
typedef struct { u8 b[12]; } blk12_t;

#define G_060C58CC (*(const blk8_t *)0x060C58CC)
#define G_060C4748 ((void *)0x060C4748)

/* ROM 0x060B7A48 */
// @func 0x060B7A48 DECOMPILED
void FUN_060b7a48(blk8_t *dst)
{
    *dst = G_060C58CC;
}

/* ROM 0x060B7A5A */
// @func 0x060B7A5A MATCHING
u32 FUN_060b7a5a(u32 a, u32 b, u8 *c)
{
    return FUN_060b7a70(a, b, c, 0);
}

/* ROM 0x060B7A5E */
// @func 0x060B7A5E DECOMPILED
u32 FUN_060b7a5e(u32 a, u32 b)
{
    u8 buf[8];
    return FUN_060b7a70(a, b, buf, 1);
}

/* ROM 0x060B7A70 */
// @func 0x060B7A70 DECOMPILED
u32 FUN_060b7a70(u32 a1, u32 a2, u8 *block, u32 flag)
{
    u32 r;
    int imask;

    r = FUN_060b78de(a1, a2, block);
    if (r != 0)
        return r;
    imask = get_imask();
    set_imask(15);
    if (flag != 0) {
        FUN_060b7b24(block, G_060C4748);
    } else {
        *(vu8 *)G_060C4748 = block[0];
    }
    set_imask(imask);
    return r;
}

/* ROM 0x060B7AE0 */
// @func 0x060B7AE0 DECOMPILED
void FUN_060b7ae0(blk12_t *dst)
{
    int imask;

    imask = get_imask();
    set_imask(15);
    *dst = *(const blk12_t *)G_060C4748;
    set_imask(imask);
}
