/* Translation unit tu_060bf4ac (0x060BF4AC..0x060BF980) */
#include "sh2.h"

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif
extern u32 sh2_get_sr(void);
extern void sh2_set_sr(u32 sr);
extern u32 get_sr(void);
extern void set_sr(u32 sr);

extern void FUN_060bf390(s32 count);
extern void FUN_060bf410(u32 ch);
extern void FUN_060bfb2a(s32, s32, s32, s32);
extern void FUN_060bfb68(s32, s32, s32, s32);

/* @func 0x060BF4AC DECOMPILED */
/* Compares bytes from src2 against src1 for count iterations,
   calling FUN_060bf390 with a key when a mismatch is found. */
void FUN_060bf4ac(volatile u8 *dst, u8 *src1, s32 count)
{
    dst += 2;
    src1 += 2;
    count -= 2;

    while (--count >= 0) {
        for (;;) {
            *dst = *src1;
            if (*dst == *src1) {
                break;
            }
            FUN_060bf390(256);
        }
        dst++;
        src1++;
    }
}

/* @func 0x060BF4F6 DECOMPILED */
/* Updates PCM playback parameters (level, pan, pitch) via SCSP command 0x8A. */
void FUN_060bf4f6(u8 **handle, s32 level, s32 pan)
{
    u8 *ctx;
    u8 *sub;
    int saved_imask;
    volatile u8 *cmd;
    u32 freq;
    s8 oct;
    u32 base_freq;
    u32 fns;
    u8 buf[8];

    ctx = *handle;
    sub = ctx + 52;
    if (*(u32 *)(sub + 108) == 0u) {
        return;
    }

    saved_imask = get_imask();
    set_imask(15);

    cmd = (volatile u8 *)(0x25A00000u + *(volatile u32 *)0x25A00404u + (*(u32 *)(ctx + 24) << 4));

    while (*cmd != 0u) {
        set_imask(saved_imask);
        FUN_060bf390(100);
        set_imask(15);
    }

    freq = *(u32 *)(sub + 124);
    oct = *(const s8 *)(0x060C557Cu + (44100u / (freq + 1u)));
    base_freq = (u32)((s32)44100 >> oct);
    fns = ((freq - base_freq) << 10) / base_freq;

    buf[2] = (u8)(*(u32 *)(ctx + 28) & 7u);
    if (level == -1) {
        buf[3] = (u8)(((*(u32 *)(ctx + 44) & 7u) << 5)
                    | (*(u32 *)(ctx + 40) & 31u));
    } else {
        buf[3] = (u8)((((u32)level & 7u) << 5) | ((u32)pan & 31u));
    }

    *(u16 *)(buf + 4) = (u16)((((u32)(-(s32)oct) & 15u) << 11) | (fns & 0x03FFu));
    buf[6] = 0u;
    buf[7] = 0u;

    FUN_060bf4ac(cmd, buf, 8);
    *cmd = 0x8Au;

    set_imask(saved_imask);
}

/* @func 0x060BF65C DECOMPILED */
void FUN_060bf65c(u8 **handle_ptr)
{
    u8 *work;
    u8 *info;
    u8 *sub;
    int imask;
    volatile u8 *cmd;
    u32 freq;
    s8 oct;
    u32 base_freq;
    u32 fns;
    u32 flags;
    u8 buf[12];

    work = *handle_ptr;
    info = *(u8 **)(work + 0x0140);
    sub = work + 52;

    if (*(s32 *)(sub + 108) == 0) {
        return;
    }

    imask = get_imask();
    set_imask(15);

    cmd = (volatile u8 *)(0x25A00000U + *(volatile u32 *)0x25A00404U + (*(u32 *)(work + 24) << 4));
    while (*cmd != 0) {
        set_imask(imask);
        FUN_060bf390(100);
        set_imask(15);
    }

    freq = *(u32 *)(sub + 124);
    oct = *(s8 *)(0x060C557CU + (44100U / (freq + 1U)));
    base_freq = (u32)((s32)44100 >> oct);
    fns = ((freq - base_freq) << 10) / base_freq;

    flags = (*(u8 *)(info + 37) == 1) ? 0U : 0x80U;
    flags |= (*(u8 *)(info + 38) == 16) ? 0U : 0x10U;
    flags |= (*(u32 *)(work + 28) & 7U);
    buf[2] = (u8)flags;

    buf[3] = (u8)(((*(u32 *)(work + 44) & 7U) << 5) | (*(u32 *)(work + 40) & 31U));
    *(u16 *)(buf + 4) = (u16)(*(u32 *)(work + 32) >> 4);
    *(u16 *)(buf + 6) = (u16)(*(u32 *)(work + 36));
    *(u16 *)(buf + 8) = (u16)((((u32)(-(s32)oct) & 0x0FU) << 11) | (fns & 0x03FFU));
    buf[10] = 0;
    buf[11] = 0;

    FUN_060bf4ac(cmd, buf, 12);
    *cmd = 0x85;
    FUN_060bf410(*(u32 *)(work + 28));

    set_imask(imask);
}

/* @func 0x060BF7D8 DECOMPILED */
/* Submits a 3-byte SCSP command (opcode 0x86) to the sound command block for
 * the given handle, polling until the command byte clears while managing
 * interrupt masking around SCSP RAM accesses. */
void FUN_060bf7d8(u8 **handle_ptr)
{
    u8 *handle;
    int old_imask;
    volatile u8 *cmd;
    u8 buf[4];

    handle = *handle_ptr;
    if (*(u32 *)(handle + 52 + 108) == 0) {
        return;
    }

    old_imask = get_imask();
    set_imask(15);

    cmd = (volatile u8 *)(0x25A00000u + *(volatile u32 *)0x25A00404u + (*(u32 *)(handle + 24) << 4));

    while (*cmd != 0) {
        set_imask(old_imask);
        FUN_060bf390(100);
        set_imask(15);
    }

    buf[2] = (u8)(*(u32 *)(handle + 28) & 7u);
    FUN_060bf4ac((u8 *)cmd, buf, 3);
    *cmd = 0x86u;

    set_imask(old_imask);
}

/* @func 0x060BF890 DECOMPILED */
/* Moves a block backwards, then stores one element at an offset derived from
 * the destination pointer.
 *   Arguments: r4, r5, r6 are byte pointers, r7 is a pointer, and the fifth and
 *   sixth arguments come from the frame (`mov.l @(8,r15),r1` after two pushes
 *   and `mov.l @(12,r15),r14`), so they are e and f below.
 *   count = f >> 2 (`shar` twice, arithmetic); r12 = r7 + count * 4 and
 *   r1 = e + count * 4; then, while the count stays positive, `add #-4,r1` /
 *   `add #-1,r14` / `mov.l @r1,r2` / `mov.l r2,@-r12` copy dwords downward
 *   (the store sits in the `bt/s` delay slot).  A count <= 0 skips the loop.
 *   Then r14 = *(u32 *)(r4 + 112) + r7 (`add r7,r14` in the `bt/s` delay
 *   slot), and the store runs only when r7 equals *(u32 *)(r5 + 32) or
 *   *(u32 *)(r5 + 116):
 *     `mov #38,r0` / `mov.b @(r0,r6),r0` == 16 -> `add #-2,r14`, `mov.w @r7`
 *     copied with `mov.w r2,@r14`
 *     otherwise                                -> `add #-1,r14`, `mov.b @r7`
 *     copied with `mov.b r2,@r14`
 * r0 is not set for a return. */
void FUN_060bf890(u8 *a, u8 *b, u8 *c, u8 *d, u32 e, u32 f)
{
    s32 count;
    u32 *src;
    u32 *dst;
    u8 *at;

    count = (s32)f >> 2;
    src = (u32 *)e + count;
    dst = (u32 *)d + count;

    while (count > 0) {
        src--;
        count--;
        *--dst = *src;
    }

    at = d + *(u32 *)(a + 112);
    if (d == *(u8 **)(b + 32) || d == *(u8 **)(a + 116)) {
        if (*(u8 *)(c + 38) == 16)
            *(u16 *)(at - 2) = *(u16 *)d;
        else
            *(at - 1) = *d;
    }
}

/* @func 0x060BF8EC DECOMPILED */
void FUN_060bf8ec(s32 src_start, s32 src_end, s32 dst_start, s32 dst_end, s32 count)
{
    s32 dst_words;
    s32 chunk;

    if ((src_start & 3) != 0) {
        src_start = (src_start + 3) & -4;
        src_end -= 4;
    }
    src_end &= -4;
    dst_words = dst_end >> 2;

    while (count > 0) {
        if (src_end < count)
            chunk = src_end;
        else
            chunk = count;

        if ((chunk & 3) != 0) {
            FUN_060bfb2a(src_start, dst_start, dst_end, chunk);
        } else {
            FUN_060bfb68(src_start, dst_start, dst_words, chunk >> 2);
        }

        count -= chunk;
    }
}
