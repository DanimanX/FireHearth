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

extern void FUN_060a9b60(void *dst, void *src, u32 size);
extern u32  FUN_060a9c90(void);
extern void FUN_060b7c68(u32 code);
extern Outer_060b39a8 *FUN_060b3b34(u32 arg5, void *p0, u32 s0, void *p1, u32 s1, void *p2, u32 s2);
extern void FUN_060b4ae8(u32 arg5, u32 *out1, u32 *out0, u32 *out2);
extern void FUN_060b51fa(u32 a, u32 b);
extern void FUN_060b5140(u32 a, u32 b);
extern void FUN_060b7f8e(Outer_060b39a8 *p);
extern s32  FUN_060b4e82(u32 gfs, s32 nsct);
extern void FUN_060b818c(Outer_060b39a8 *p);
extern void FUN_060b9760(Outer_060b39a8 *p);
extern void FUN_060b8010(Outer_060b39a8 *p, u32 *out_buf, s32 *out_size, u32 *out_extra);
extern s32  FUN_060b4d90(u32 gfs, s32 nsct, u32 buf, s32 bsize);
extern s32  FUN_060b4ffe(u32 gfs);
extern void FUN_060b4f6c(u32 gfs, u32 *out_stat, s32 *out_nbyte);
extern void FUN_060b8088(Outer_060b39a8 *p, s32 nbyte);
extern s32  FUN_060b4c60(u32 gfs, s32 nsct, u32 buf, s32 bsize);

void FUN_060b3b86(Outer_060b39a8 *p, u32 load_num);
void FUN_060b3bc0(Outer_060b39a8 *p);
void FUN_060b3bfa(Outer_060b39a8 *p);
s32  FUN_060b3d6a(Outer_060b39a8 *p, s32 req_bytes);
void FUN_060b3e0c(Outer_060b39a8 *p, s32 mode);

/* ROM 0x060B38D4 */
// @func 0x060B38D4 MATCHING
u32 FUN_060b38d4(s8 value)
{
    return (u16)(value < 0 ? (~value + 17) : value);
}

/* ROM 0x060B3904 */
// @func 0x060B3904 DECOMPILED
void FUN_060b3904(void *dst, void *src, u32 size)
{
    u32 (*poll)(void) = FUN_060a9c90;

    FUN_060a9b60(dst, src, size);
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
    res->inner->f16c = (u32)FUN_060b3bc0;
    res->inner->f170 = (u32)FUN_060b3bfa;
    res->inner->f174 = (u32)FUN_060b3d6a;
    res->inner->f178 = (u32)FUN_060b3b86;
    res->inner->f17c = (u32)FUN_060b3e0c;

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

/* Unlisted Cinepak GFS stream vtable helpers (0x060B3B86..0x060B3E4C) */
void FUN_060b3b86(Outer_060b39a8 *p, u32 load_num)
{
    p->inner->f14c = load_num;
    FUN_060b51fa(p->inner->f148, p->inner->f14c);
}

void FUN_060b3bc0(Outer_060b39a8 *p)
{
    s32 rem = (s32)(p->inner->f160 - p->inner->f15c);
    if (rem > 0) {
        if (FUN_060b4e82(p->inner->f148, rem) < 0) {
            FUN_060b7c68(0x0901);
            return;
        }
    }
    FUN_060b818c(p);
}

static void FUN_060b3c0c(Outer_060b39a8 *p)
{
    u32 buf;
    s32 avail;
    u32 extra;
    u32 stat;
    s32 nbyte;
    s32 req;
    s32 nsct;
    s32 bsize;
    s32 ret;

    if ((s32)p->inner->f15c >= (s32)p->inner->f160) {
        return;
    }

    if (p->inner->f150 == 0) {
        FUN_060b8010(p, &buf, &avail, &extra);
        if (avail < 0x800) {
            return;
        }
        req = (s32)(p->inner->f14c << 11);
        if (avail < req) {
            req = avail;
        }
        nsct = req / 0x800;
        bsize = nsct << 11;
        if (FUN_060b4d90(p->inner->f148, nsct, buf, bsize) < 0) {
            FUN_060b7c68(0x0901);
            return;
        }
        p->inner->pad154 = (u32)bsize;
        p->inner->f150 = 1;
        p->inner->pad158 = 0;
        return;
    }

    ret = FUN_060b4ffe(p->inner->f148);
    if (ret < 0) {
        FUN_060b7c68(0x0901);
        return;
    }

    FUN_060b4f6c(p->inner->f148, &stat, &nbyte);
    if (nbyte > 0) {
        s32 delta = nbyte - (s32)p->inner->pad158;
        p->inner->pad158 = (u32)nbyte;
        if (delta > 0) {
            FUN_060b8088(p, delta);
        }
    }
    if (nbyte >= (s32)p->inner->pad154 || ret == 0) {
        p->inner->f150 = 0;
    }
}

void FUN_060b3bfa(Outer_060b39a8 *p)
{
    FUN_060b3c0c(p);
    FUN_060b9760(p);
}

s32 FUN_060b3d6a(Outer_060b39a8 *p, s32 req_bytes)
{
    u32 buf;
    s32 avail;
    u32 extra;
    s32 n;
    s32 nsct;
    s32 bsize;
    s32 r;

    FUN_060b8010(p, &buf, &avail, &extra);
    if (avail < 0x800) {
        return 0;
    }
    n = (req_bytes > avail) ? avail : req_bytes;
    nsct = n / 0x800;
    bsize = nsct << 11;
    if (nsct <= 0) {
        return bsize;
    }
    r = FUN_060b4c60(p->inner->f148, nsct, buf, bsize);
    if (r < 0) {
        FUN_060b7c68(0x0901);
        return r;
    }
    FUN_060b8088(p, r);
    p->inner->f15c += (u32)nsct;
    return r;
}

void FUN_060b3e0c(Outer_060b39a8 *p, s32 mode)
{
    u32 gfs_mode;

    if (mode == 1) {
        gfs_mode = 2;
    } else if (mode == 2) {
        gfs_mode = 0;
    } else {
        gfs_mode = 3;
    }
    p->inner->f164 = gfs_mode;
    FUN_060b5140(p->inner->f148, p->inner->f164);
}
