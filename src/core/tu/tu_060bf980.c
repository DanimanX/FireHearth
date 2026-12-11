/* Translation unit tu_060bf980 (0x060BF980..0x060D0000) */
#include "sh2.h"

#define G_060BFA30 (*(u16 *)0x060BFA30)
#define G_060BFA32 (*(u16 *)0x060BFA32)
#define G_060BFA34 (*(u16 *)0x060BFA34)
#define G_060BFA36 (*(u16 *)0x060BFA36)

/* @func 0x060BF980 DECOMPILED */
void FUN_060bf980(u32 *out_ptr, u32 *out_b, u32 *out_c, u32 *out_d, u32 *obj)
{
    u32 *base;
    u32 *sub_a;
    u32 *sub_b;
    u32 computed;
    u32 field_38;
    u32 offset_val;
    u32 diff;
    u32 result;

    base = *(u32 **)((u8 *)obj + G_060BFA30);
    sub_a = (u32 *)((u8 *)obj + G_060BFA32 + 52);
    sub_b = (u32 *)((u8 *)obj + G_060BFA34 + 52);

    computed = *(u32 *)sub_a;
    computed <<= 8;
    computed <<= 2;
    computed <<= 2;
    computed += *(u32 *)sub_b;

    field_38 = *(u8 *)((u8 *)base + 38);

    if (field_38 == 8) {
        offset_val = 0;
        diff = *(u32 *)((u8 *)obj + G_060BFA36) - computed;
    } else {
        offset_val = 0;
        diff = *(u32 *)((u8 *)obj + G_060BFA36) - computed;
        diff <<= 1;
    }

    result = *(u32 *)((u8 *)obj + 112) - diff;

    if ((s32)result < 0) {
        *out_ptr = result;
        *out_b = offset_val;
        *out_c = offset_val;
        *out_d = offset_val;
    } else {
        u32 val_120 = *out_ptr;
        u32 sum = val_120 + *(u32 *)((u8 *)obj + 120);
        u32 val_116 = *(u32 *)((u8 *)obj + 116);

        if (sum > val_116) {
            val_120 = *(u32 *)((u8 *)obj + 116) - *(u32 *)((u8 *)obj + 120);
        }

        *out_b = val_120;
        *out_c = *(u32 *)((u8 *)obj + 120);
        *out_d = (*(u32 *)((u8 *)obj + 112) >> 1 << 1) + *(u32 *)((u8 *)obj + 120);
    }
}

/* @func 0x060BFA18 DECOMPILED */
/* Position update: `q = *(u32 *)p + 52` selects the sub-object (the
 * `add #52,r4` sits in the `bf/s` delay slot, so it runs on both paths) and
 * `*(u32 *)(outer + 0x140)` gives the mode record (`mov.w 0x60bfa30` = 0x140).
 *
 * The 38th byte of that record decides the increment: byte 8 of mode means the
 * full value is added to the offset at q+0x88, any other value half of it
 * (32-bit `shlr`). The q+0x78 position always advances by arg & ~1 (the
 * `shlr`/`shll` pair). When it reaches the limit at q+0x74 it wraps by
 * subtracting q+0x70 with bit 0 cleared. `mov.w 0x60bfa76` = 0x88. */
void FUN_060bfa18(u32 *p, u32 v)
{
    u32 outer = *p;
    u8 *q = (u8 *)(outer + 52);
    u32 mode = *(vu32 *)(outer + 0x140);
    u32 half;
    u32 step;

    if (*(volatile u8 *)(mode + 38) == 8)
        half = v;
    else
        half = v >> 1;

    step = (v >> 1) << 1;

    *(vu32 *)(q + 0x88) += half;
    *(vu32 *)(q + 0x78) += step;

    if (*(vu32 *)(q + 0x78) >= *(vu32 *)(q + 0x74))
        *(vu32 *)(q + 0x78) -= (*(vu32 *)(q + 0x70) >> 1) << 1;
}

/* @func 0x060BFA78 DECOMPILED */
/* Backward word fill. The end pointer is `p + n` words and the countdown is
 * signed (`cmp/pz`), so a zero count fills nothing:
 *   end = (u16 *)((u8 *)p + n * 2);  while (--n >= 0) *--end = value;
 * The decrement sits at the loop head and the store is the `bt` target, which
 * is why the entry point branches into the middle of the loop. */
void FUN_060bfa78(u16 *p, u16 value, s32 n)
{
    p += n;

    while (--n >= 0)
        *--p = value;
}

/* @func 0x060BFAA4 DECOMPILED */
/* Descending copy of n longs: both pointers are biased by n first, then each
 * iteration pre-decrements source and destination and copies one long, looping
 * while the decremented counter has not gone negative (`add #-1` / `cmp/pz` /
 * `bt`). */
void FUN_060bfaa4(u32 *dst, u32 *src, s32 n)
{
    dst += n;
    src += n;

    while (--n >= 0)
        *--dst = *--src;
}

/* @func 0x060bfabe DECOMPILED */
/*
 * memmove(dest, src, count)
 *
 * Copies count bytes from src to dest.  When dest lies above src the copy
 * runs top-down so an overlapping source is not destroyed before it is read;
 * when dest is at or below src the copy runs bottom-up.  Identical pointers
 * copy nothing.
 */
void FUN_060bfabe(u8 *dest, u8 *src, s32 count)
{
    if (dest >= src) {
        /* Overlapping-with-dest-above case: only copy when dest > src. */
        if (dest > src) {
            dest += count;
            src += count;
            while (count-- >= 0) {
                src--;
                *--dest = *src;
            }
        }
        return;
    }

    /* Non-overlapping or dest below src: copy forwards, one byte at a time. */
    while (count-- >= 0) {
        *dest++ = *src++;
    }
}

/* @func 0x060BFAF2 DECOMPILED */
/* Copies count words from src to dst, forward or backward depending on ordering. */
void FUN_060bfaf2(u32 *dst, u32 *src, s32 count)
{
    u32 *read_ptr;
    u32 *write_ptr;
    u32 value;
    s32 i;

    if (src <= dst) {
        /* Forward copy */
        for (i = count; i >= 0; i--) {
            value = *src;
            src++;
            *dst = value;
            dst++;
        }
    } else {
        /* Backward copy */
        if (dst > src) {
            return;
        }
        dst += count * 4;
        src += count * 4;
        for (i = count; i >= 0; i--) {
            src -= 4;
            dst -= 4;
            value = *src;
            *dst = value;
        }
    }
}

/* @func 0x060BFB2A DECOMPILED */
void FUN_060bfb2a(u32 *dest, u32 *src, u32 src_step, u32 count, u32 dest_step)
{
    u32 remaining;

    remaining = count - src_step;

    FUN_060bfabe((u8 *)dest, (u8 *)src, (s32)remaining);
    FUN_060bfabe((u8 *)(dest + dest_step), (u8 *)(src + src_step), (s32)remaining);
    FUN_060bfabe((u8 *)(dest + dest_step), (u8 *)(src + dest_step), (s32)remaining);
}

/* @func 0x060BFB68 DECOMPILED */
void FUN_060bfb68(u32 *arg_r4, u32 *arg_r5, u32 arg_r6, u32 arg_r7)
{
    u32 *saved_r4;
    u32 *saved_r5;
    u32 diff;
    u32 *src_base;
    u32 *dst_base;

    saved_r4 = arg_r4;
    saved_r5 = arg_r5;
    diff = arg_r6 - arg_r7;
    src_base = arg_r5;
    dst_base = arg_r4;

    FUN_060bfaf2((u32 *)arg_r7, (u32 *)arg_r7, (s32)diff);

    FUN_060bfaf2(src_base + (arg_r7 << 2), arg_r5, (s32)diff);

    FUN_060bfaf2(saved_r4 + (arg_r7 << 2), saved_r4, (s32)diff);
}
