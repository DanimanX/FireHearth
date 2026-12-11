/* Translation unit tu_060bcc5c (0x060BCC5C..0x060BCFF4, 920 bytes) */
#include "sh2.h"

#define G_060C47F8    (*(u32 * volatile *)0x060C47F8)
#define G_060C47F8_U8 (*(u8 * volatile *)0x060C47F8)

typedef struct {
    u32 w[3];
} S12;

typedef struct {
    u32 w[4];
} S16;

extern u32 FUN_060bd840(void);
extern u32 FUN_060bd810(u16);
extern u32 FUN_060b7814(u32);
extern u32 FUN_060bc840(u32);
extern s32 FUN_060bcff4(u32 *);
extern s32 FUN_060bd060(u32 *);
extern s32 FUN_060bd1b0(u32 *);
extern s32 FUN_060bd240(u32 *);
extern s32 FUN_060bd368(u32 *);
extern s32 FUN_060bd676(u32 *);
extern s32 FUN_060bd498(u32 *);
extern u32 FUN_060be362(u32 a, u32 b);
extern u32 FUN_060be280(u32 a, void *b);
extern u32 FUN_060bd8ba(void);
extern u32 FUN_060be1c0(u32 a, u32 b, u32 c);

s32 FUN_060bcd4e(s32 selector);
s32 FUN_060bcdc6(u32 case_index, u32 *p_output_count);
s32 FUN_060bce5c(u32 *p_output_count);

/* @func 0x060BCC5C DECOMPILED */
u32 FUN_060bcc5c(void)
{
    u32 slot_index;
    S12 local_s12;
    u32 i;
    s32 total;
    s32 ret;

    slot_index = 0;
    total = 0;

    if (G_060C47F8[15] != 0) {
        G_060C47F8[15] = G_060C47F8[15] - 1;
        if ((s32)G_060C47F8[15] <= 0) {
            FUN_060bd840();
            return 3;
        }
    }

    if (FUN_060bd810(0x0400) == 1) {
        FUN_060b7814(0x0000FBFF);
        FUN_060bc840((u32)(G_060C47F8 + 16));
        if (G_060C47F8[19] != 0) {
            ((void (*)(u32))G_060C47F8[19])(G_060C47F8[20]);
        }
    } else {
        FUN_060bc840((u32)&local_s12);
        if ((*(u8 *)&local_s12 & 0xF) == 10) {
            return 2;
        }
        *(S12 *)(G_060C47F8 + 16) = local_s12;
    }

    for (i = 0; i < 8; i++) {
        if (FUN_060bcd4e((s32)i) == 0) {
            ret = FUN_060bcdc6(i, &slot_index);
            if (ret < 0) {
                return (u32)ret;
            }
            total += ret;
            if ((s32)slot_index > 30) {
                return 1;
            }
        }
    }

    if (total > 0) {
        return 1;
    }
    return 0;
}

/* @func 0x060BCD4E DECOMPILED */
/* Checks whether a selected 32-bit field in the structure pointed to by
 * 0x060C47F8 is zero. Returns 1 if the selected field is zero, or 0 if
 * non-zero (or if selector is outside 0..7). */
s32 FUN_060bcd4e(s32 selector)
{
    u8 *base;
    u32 val;

    switch (selector) {
    case 0:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0058);
        break;
    case 1:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0304);
        break;
    case 2:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x030C);
        break;
    case 3:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0328);
        break;
    case 4:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0338);
        break;
    case 5:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0348);
        break;
    case 6:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x01E0);
        break;
    case 7:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0360);
        break;
    default:
        val = (u32)selector;
        break;
    }

    return (val == 0) ? 1 : 0;
}

/* @func 0x060BCDC6 DECOMPILED */
s32 FUN_060bcdc6(u32 case_index, u32 *p_output_count)
{
    switch (case_index) {
    case 0:
        return FUN_060bce5c(p_output_count);
    case 1:
        return FUN_060bcff4(p_output_count);
    case 2:
        return FUN_060bd060(p_output_count);
    case 3:
        return FUN_060bd1b0(p_output_count);
    case 4:
        return FUN_060bd240(p_output_count);
    case 5:
        return FUN_060bd368(p_output_count);
    case 6:
        return FUN_060bd676(p_output_count);
    case 7:
        return FUN_060bd498(p_output_count);
    default:
        break;
    }
}

/* @func 0x060BCE22 DECOMPILED */
/* 0x060C47F8 holds a pointer to the current object (or NULL); the argument is
 * stored 0x3C bytes into it, in the `rts` delay slot. */
void FUN_060bce22(u32 v)
{
    G_060C47F8[0x3C / 4] = v;
}

/* @func 0x060BCE2A DECOMPILED */
/* Configures the 0x00030000 region, then polls FUN_060bcc5c until it
 * returns something other than 1, programs 0 and returns the last poll
 * result.
 *
 * NOTE: config/symbols.txt gives this function 0x28 bytes, which cuts it at
 * the delay slot of the final `bsr` (0x060BCE52). The epilogue
 * (`mov r14,r0` / `lds.l @r15+,pr` / `rts` / pop r14) sits at
 * 0x060BCE54..0x060BCE5A and is part of this routine; the words
 * 0x060BCE46..0x060BCE4F are the literal pool, not code. */
s32 FUN_060bce2a(void)
{
    s32 r;

    FUN_060bce22(0x00030000);
    do {
        r = (s32)FUN_060bcc5c();
    } while (r == 1);
    FUN_060bce22(0);
    return r;
}

/* @func 0x060BCE5C DECOMPILED */
s32 FUN_060bce5c(u32 *p_output_count)
{
    s32 item_index;
    s32 copy_idx;
    u8 *entry;

    for (item_index = 0; item_index < *(s32 *)(G_060C47F8_U8 + 84); item_index++) {
        if (*(s32 *)(G_060C47F8_U8 + 88) == 1) {
            entry = G_060C47F8_U8 + 92 + item_index * 16;
            if (FUN_060be362(entry[0], entry[1]) != 0) {
                break;
            }
            FUN_060bd8ba();
            *p_output_count += 1;
            *(s32 *)(G_060C47F8_U8 + 88) = 2;
        }
        if (*(s32 *)(G_060C47F8_U8 + 88) == 2) {
            entry = G_060C47F8_U8 + 92 + item_index * 16;
            if (FUN_060be280(entry[0], entry + 2) != 0) {
                break;
            }
            FUN_060bd8ba();
            *p_output_count += 1;
            if (*(s32 *)(G_060C47F8_U8 + 92 + item_index * 16 + 12) != 0) {
                *(s32 *)(G_060C47F8_U8 + 88) = 3;
            } else {
                *(s32 *)(G_060C47F8_U8 + 88) = 1;
            }
        }
        if (*(s32 *)(G_060C47F8_U8 + 88) == 3) {
            entry = G_060C47F8_U8 + 92 + item_index * 16;
            if (FUN_060be1c0(entry[0], *(u32 *)(entry + 8), *(u32 *)(entry + 12)) != 0) {
                break;
            }
            FUN_060bd8ba();
            *p_output_count += 1;
            *(s32 *)(G_060C47F8_U8 + 88) = 1;
        }
    }

    if (item_index < *(s32 *)(G_060C47F8_U8 + 84)) {
        for (copy_idx = 0; item_index < *(s32 *)(G_060C47F8_U8 + 84); item_index++, copy_idx++) {
            *(S16 *)(G_060C47F8_U8 + 92 + copy_idx * 16) = *(S16 *)(G_060C47F8_U8 + 92 + item_index * 16);
        }
        *(s32 *)(G_060C47F8_U8 + 84) = copy_idx;
    } else {
        *(s32 *)(G_060C47F8_U8 + 84) = 0;
    }

    if (FUN_060bd810(64) != 0) {
        if (*(s32 *)(G_060C47F8_U8 + 84) == 0) {
            *(s32 *)(G_060C47F8_U8 + 88) = 0;
        }
    }
    return *(s32 *)(G_060C47F8_U8 + 84);
}
