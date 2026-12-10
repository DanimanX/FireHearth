/* Translation unit tu_060b38d4 (0x060B38D4..0x060B3B34, 608 bytes)
 *
 * Byte folding helper, busy-wait poll, slot scanner, stream/decoder object
 * initialization, and object validation/teardown.
 */
#include "sh2.h"

typedef struct {
    void *p0;
    u32   s0;
    void *p1;
    u32   s1;
    void *p2;
    u32   s2;
} Desc_060b39a8;

typedef struct {
    u8  pad000[0x144];
    u32 f144;
    u32 f148;
    u32 f14c;
    u32 f150;
    u32 pad154;
    u32 pad158;
    u32 f15c;
    u32 f160;
    u32 f164;
    u32 pad168;
    u32 f16c;
    u32 f170;
    u32 f174;
    u32 f178;
    u32 f17c;
} Inner_060b39a8;

typedef struct {
    Inner_060b39a8 *inner;
} Outer_060b39a8;

#define G_060C46A4 (*(u8 **)0x060C46A4)
#define G_060C46C0 (*(u8 **)0x060C46C0)

extern void FUN_060a9b60(void);
extern u32  FUN_060a9c90(void);
extern void FUN_060b7c68(u32 code);
extern Outer_060b39a8 *FUN_060b3b34(u32 arg5, void *p0, u32 s0, void *p1, u32 s1, void *p2, u32 s2);
extern void FUN_060b4ae8(u32 arg5, u32 *out1, u32 *out0, u32 *out2);
extern void FUN_060b51fa(u32 a, u32 b);
extern void FUN_060b5140(u32 a, u32 b);
extern void FUN_060b7f8e(Outer_060b39a8 *p);

/* ROM 0x060B38D4 */
// @func 0x060B38D4 MATCHING
u32 FUN_060b38d4(s8 value)
{
    return (u16)(value < 0 ? (~value + 17) : value);
}

/* ROM 0x060B3904 */
// @func 0x060B3904 DECOMPILED
void FUN_060b3904(void)
{
    u32 (*poll)(void) = FUN_060a9c90;

    FUN_060a9b60();
    while (poll() != 0) {
    }
}

/* ROM 0x060B391E */
// @func 0x060B391E DECOMPILED
u32 FUN_060b391e(void)
{
    if (*G_060C46C0 != 0) {
        if (G_060C46C0 >= G_060C46A4 + 112) {
            return 0;
        }
        G_060C46C0 += 16;
        while (G_060C46C0 < G_060C46A4 + 112) {
            if (*G_060C46C0 == 0) {
                return 1;
            }
            G_060C46C0 += 16;
        }
        return 0;
    } else {
        G_060C46C0 = G_060C46A4;
        while (G_060C46C0 < G_060C46A4 + 112) {
            if (*G_060C46C0 == 0) {
                return 1;
            }
            G_060C46C0 += 16;
        }
        return 0;
    }
}

/* ROM 0x060B39A8 */
// @func 0x060B39A8 DECOMPILED
Outer_060b39a8 *FUN_060b39a8(Desc_060b39a8 *desc, u32 arg5)
{
    Outer_060b39a8 *res;
    u32 local0;
    u32 local1;
    u32 local2;

    if (arg5 == 0) {
        FUN_060b7c68(0x0503);
        return 0;
    }
    if (desc == 0) {
        FUN_060b7c68(0x0503);
        return 0;
    }
    if (desc->p0 == 0 || desc->s0 <= 0 ||
        desc->p1 == 0 || desc->s1 <= 0 ||
        desc->p2 == 0 || desc->s2 <= 0) {
        FUN_060b7c68(0x0503);
        return 0;
    }

    res = FUN_060b3b34(arg5, desc->p0, desc->s0, desc->p1, desc->s1, desc->p2, desc->s2);
    if (res == 0) {
        return 0;
    }

    res->inner->f144 = 1;
    res->inner->f16c = 0x060B3BC0;
    res->inner->f170 = 0x060B3BFA;
    res->inner->f174 = 0x060B3D6A;
    res->inner->f178 = 0x060B3B86;
    res->inner->f17c = 0x060B3E0C;

    FUN_060b4ae8(arg5, &local1, &local0, &local2);

    res->inner->f160 = local0;
    res->inner->f150 = 0;
    res->inner->f15c = 0;
    res->inner->f148 = arg5;
    res->inner->f14c = 20;

    {
        Inner_060b39a8 *in = res->inner;
        FUN_060b51fa(in->f148, in->f14c);
    }
    res->inner->f164 = 2;
    {
        Inner_060b39a8 *in = res->inner;
        FUN_060b5140(in->f148, in->f164);
    }

    return res;
}

/* ROM 0x060B3AC4 */
// @func 0x060B3AC4 DECOMPILED
void FUN_060b3ac4(Outer_060b39a8 *p)
{
    if (p == 0) {
        FUN_060b7c68(0x0504);
        return;
    }
    if (p->inner->f144 != 1) {
        FUN_060b7c68(0x0202);
    }
    FUN_060b7f8e(p);
}
