/* Translation unit tu_060b811c (0x060B811C..0x060B82FC, 480 bytes)
 *
 * Sega PCM library (SEGA_PCM.LIB) transfer queue & status helpers:
 *   - FUN_060b811c  (54B): DECOMPILED (77% under SHC 5.0r32; retail reloads
 *                          imm offsets before stores, SHC 3.x lib codegen)
 *   - FUN_060b8152  (32B): DECOMPILED (SHC 5.0r32 folds tail-call to bt without
 *                          saving/restoring pr)
 *   - FUN_060b8176   (6B): DECOMPILED (SHC 5.0r32 folds to 4B rts; mov.l @r4,r0)
 *   - FUN_060b817c   (8B): DECOMPILED (SHC 5.0r32 folds to 6B mov.l @r4,r0; rts; add #52,r0)
 *   - FUN_060b8184   (8B): DECOMPILED (same 8B size; r0/r1 vs r4/r0)
 *   - FUN_060b818c  (10B): MATCHING   (10 bytes byte-identical under SHC 5.0r32)
 *   - FUN_060b8198 (270B): DECOMPILED (SHC 5.0r32 uses mov.b/auto-dec/stack spill)
 *   - FUN_060b82b6  (42B): DECOMPILED (SHC 5.0r32 uses bsr instead of hoisting jsr @r14)
 */
#include "sh2.h"

typedef struct {
    u32 dst;
    u32 src;
    u32 size;
} DmaEntry;

typedef struct {
    u32      f00;         /* +0x00 */
    u32      f04;         /* +0x04 */
    u8       pad08[0x44]; /* +0x08..0x4B */
    u32      f4c;         /* +0x4C (76) */
    u32      f50;         /* +0x50 */
    u32      f54;         /* +0x54 (84) */
    u32      f58;         /* +0x58 */
    u32      f5c;         /* +0x5C (92) */
    u32      f60;         /* +0x60 */
    u32      f64;         /* +0x64 (100) */
    u8       pad68[0x08]; /* +0x68..0x6F */
    u32      f70;         /* +0x70 (112) */
    u8      *f74;         /* +0x74 (116) */
    u8       pad78[0x24]; /* +0x78..0x9B */
    s32      f9c;         /* +0x9C (156) */
    s32      fa0;         /* +0xA0 (160) */
    u32      fa4;         /* +0xA4 (164) */
    u32      fa8;         /* +0xA8 (168) */
    s32      fac;         /* +0xAC (172) */
    DmaEntry fb0[4];      /* +0xB0 (176) */
} PcmStatus;

typedef struct {
    u8        pad00[0x20];  /* +0x00..0x1F */
    u8       *f20;          /* +0x20 (32) */
    u8        pad24[0x10];  /* +0x24..0x33 */
    PcmStatus st;           /* +0x34 (52) */
    u8        pad_end[0x140 - 0x34 - sizeof(PcmStatus)];
    u8       *hdr;          /* +0x140 (320) */
} PcmWork;

extern s32  FUN_060bdb64(void);
extern void FUN_060b7c68(s32 code);
extern void FUN_060bfa18(PcmWork **handle, u32 arg1);
extern void FUN_060bdadc(u32 arg0, u32 arg1, u32 arg2);

/* ROM 0x060B811C */
// @func 0x060B811C DECOMPILED
void FUN_060b811c(PcmWork **handle, u32 delta)
{
    PcmStatus *st = &(*handle)->st;

    st->f4c += delta;
    st->f54 += delta;
    if (st->f54 >= st->f5c) {
        st->f54 -= st->f64;
    }
}

/* ROM 0x060B8152 */
// @func 0x060B8152 DECOMPILED
void FUN_060b8152(PcmWork **handle, u32 delta)
{
    PcmStatus *st = &(*handle)->st;

    if (st->fa0 == 0) {
        FUN_060b811c(handle, delta);
    } else {
        st->fa8 += delta;
    }
}

/* ROM 0x060B8176 */
// @func 0x060B8176 DECOMPILED
PcmWork *FUN_060b8176(PcmWork **handle)
{
    return *handle;
}

/* ROM 0x060B817C */
// @func 0x060B817C DECOMPILED
PcmStatus *FUN_060b817c(PcmWork **handle)
{
    return &(*handle)->st;
}

/* ROM 0x060B8184 */
// @func 0x060B8184 DECOMPILED
u8 *FUN_060b8184(PcmWork **handle)
{
    PcmWork *work = *handle;
    return work->hdr;
}

/* ROM 0x060B818C */
// @func 0x060B818C MATCHING
void FUN_060b818c(u32 **p)
{
    u32 *sub = *p + 13;
    sub[1] = 2;
}

/* ROM 0x060B8198 */
// @func 0x060B8198 DECOMPILED
void FUN_060b8198(PcmWork **handle)
{
    PcmWork *work = *handle;
    PcmStatus *st = &work->st;
    u8 *hdr = work->hdr;
    u8 *dst;
    u8 *end_ptr;
    DmaEntry *entry;

    if (st->f9c == 0) {
        return;
    }
    if (st->fa0 == 0) {
        return;
    }

    switch (FUN_060bdb64()) {
    case 0:
        break;
    case 1:
        FUN_060b7c68(2050);
        break;
    case 2:
        return;
    }

    dst = (u8 *)st->fb0[(s8)st->fac].dst;
    end_ptr = dst + st->f70;
    if (dst == work->f20 || dst == st->f74) {
        if (*(u8 *)(hdr + 38) == 16) {
            *(u16 *)(end_ptr - 2) = *(u16 *)dst;
        } else {
            *(u8 *)(end_ptr - 1) = *(u8 *)dst;
        }
    }

    if (st->fac == 0) {
        FUN_060bfa18(handle, st->fa4);
        FUN_060b811c(handle, st->fa8);
        st->fa4 = 0;
        st->fa8 = 0;
        st->fa0 = 0;
        *(volatile u32 *)0x060C47DC = 0;
    } else {
        st->fac--;
        entry = &st->fb0[(s8)st->fac];
        FUN_060bdadc(entry->dst, entry->src, entry->size);
    }
}

/* ROM 0x060B82B6 */
// @func 0x060B82B6 DECOMPILED
void FUN_060b82b6(PcmWork **handle)
{
    PcmStatus *st = &(*handle)->st;

    goto check;
    do {
        FUN_060b8198(handle);
check:;
    } while (st->fa0 != 0);
}
