/* Translation unit tu_0600f8f4 (0x0600F8F4..0x060119F4, 8448 bytes) */
#include "sh2.h"

#define G_060A481C (*(u32 *)0x060A481C)
#define G_LIST_HEAD_060A137C ((u8 *)0x060A137C)
#define G_LIST_SENTINELS     ((u8 *)0x060A136C)

extern u32  FUN_06007ba2(u32 i);
extern u32  FUN_06007bac(void);
extern void FUN_0600b07c(u8 *p, u32 r5, u32 r6, u32 r7, u32 stack0);
extern void FUN_0601dfc8(s32 a, s32 b, s32 c, s32 d);
extern void FUN_0601e004(void);
extern u32  FUN_0601e034(void);
extern u32  FUN_0602c8ca(u32 a);
extern u32  FUN_060aeeb0(u32 a, u32 b, u32 c, u32 d, u32 e);

void FUN_0600f9f4(s32 list_id, s16 mode);
void FUN_0600fb84(void);
u32  FUN_0600f9ba(u8 index);
void FUN_0600fd0a(u8 index, s32 dr, s32 dg, s32 db);

/* @func 0x0600F8F4 DECOMPILED */
void FUN_0600f8f4(void)
{
    s32 flag = 0;

    FUN_0600b07c((u8 *)(G_060A481C + 20), 1, 0, 0, 0);
    FUN_0600fb84();

    *(vu8 *)0x0609ABDC = 0;
    FUN_0601e004();

    *(vu8 *)0x0609AB09 = 2;
    if (flag != 0)
        *(vu8 *)0x0609AB0A = 0;
}

/* @func 0x0600F934 DECOMPILED */
void FUN_0600f934(void)
{
    FUN_0600b07c((u8 *)(*(u32 *)0x060A481C + 20), 1, 0, 0, 0x0605A6F6);
    FUN_060aeeb0(1, 0x013F, 0, 0, 0);
    FUN_0602c8ca(*(u32 *)0x0609AC00);
    FUN_0601e034();
    *(u8 *)0x0609AB09 = 0;
    *(u8 *)0x0609AB0A = 0;
}

/* @func 0x0600F980 DECOMPILED */
void FUN_0600f980(u8 index)
{
    u16 *p = (u16 *)FUN_06007ba2((u32)index << 4);
    s16 i;

    for (i = 0; i < 16; i += 2) {
        *p |= 0x8000;
        p++;
        *p |= 0x8000;
        p++;
    }

    FUN_06007bac();
}

/* @func 0x0600F9BA DECOMPILED */
u32 FUN_0600f9ba(u8 index)
{
    u16 *p;
    u16 mask;
    s16 i;

    p = (u16 *)FUN_06007ba2((u32)index << 4);
    mask = 0x7FFF;
    for (i = 0; i < 16; i += 2) {
        *p &= mask;
        p++;
        *p &= mask;
        p++;
    }
    return FUN_06007bac();
}

/* @func 0x0600F9F4 DECOMPILED */
void FUN_0600f9f4(s32 list_id, s16 mode)
{
    s8 off;
    u32 node;
    u32 next;
    u16 flags;
    u16 flags2;

    off = (s8)((list_id * 5) * 4);
    node = *(u32 *)(0x060A1368 + (s32)off + 4);
    node = *(u32 *)(node + 4);

    while (node != *(u32 *)(0x060A1368 + (s32)(s8)(*(s8 *)(node + 15) * 20) + 4)) {
        flags = *(u16 *)(node + 0x82);
        next = *(u32 *)(node + 4);

        if ((flags & 1) == 0) {
            flags2 = *(u16 *)(node + 0x80);
            if ((flags2 & 0x20) == 0) {
                node = next;
                continue;
            }
        }

        if ((flags & 2) == 0) {
            node = next;
            continue;
        }

        if (mode == 2) {
            *(s8 *)(node + 0x86) = -85;
            FUN_06007bac();
        } else if (mode == 3) {
            *(s8 *)(node + 0x86) = *(s8 *)(node + 0x87);
            FUN_06007bac();
        }

        node = *(u32 *)(node + 4);
    }

    FUN_06007bac();
}

/* @func 0x0600FAD8 DECOMPILED */
void FUN_0600fad8(u8 **out_list, s8 check_extra)
{
    u8 *node;
    u8 *sentinel;
    s16 count;
    u16 flags82;
    u16 flags80;
    s8  list_off;

    count = 0;
    node = *(u8 **)(G_LIST_HEAD_060A137C + 4);

    for (;;) {
        node = *(u8 **)(node + 4);
        list_off = (s8)(*(s8 *)(node + 15) * 20);
        sentinel = *(u8 **)(G_LIST_SENTINELS + list_off);
        if (node == sentinel) {
            break;
        }

        if (count == 16) {
            continue;
        }

        flags82 = *(u16 *)(node + 0x82);
        if ((flags82 & 1) == 0) {
            flags80 = *(u16 *)(node + 0x80);
            if ((flags80 & 32) == 0) {
                continue;
            }
        }

        if ((flags82 & 2) == 0) {
            continue;
        }
        if ((flags82 & 4) != 0) {
            continue;
        }
        if (*(s16 *)(node + 92) == 1024) {
            continue;
        }
        if (*(s8 *)(node + 137) <= 0) {
            continue;
        }

        if (check_extra != 0) {
            if (*(s8 *)(node + 142) == 0) {
                continue;
            }
            if (*(s8 *)(node + 147) == 0) {
                continue;
            }
        }

        out_list[count] = node;
        count++;
    }

    if (count < 16) {
        out_list[count] = (u8 *)0;
    }
}

/* @func 0x0600FB84 DECOMPILED */
void FUN_0600fb84(void)
{
    const u8 *p = (const u8 *)0x060C3556;

    FUN_060aeeb0(0, 0x013F,
                 *(const volatile u16 *)(p + 4) & 0x01FF,
                 *(const volatile u16 *)(p + 6) & 0x01FF,
                 *(const volatile u16 *)(p + 8) & 0x01FF);
}

/* @func 0x0600FBCC DECOMPILED */
void FUN_0600fbcc(s16 a, s8 b, s8 c)
{
    s32 val;
    s32 abs_val;
    s8 *state_ptr;
    s8 state;

    if (a >= (s32)b) {
        if ((a & 1) != 0) {
            if (a > (s32)c) {
                if ((a & 2) != 0) {
                    val = 0x00026666;
                } else {
                    val = (s32)0xFFFD999A;
                }
            } else {
                if ((a & 2) != 0) {
                    val = 0x00019999;
                } else {
                    val = (s32)0xFFFE6667;
                }
            }
            if (val > 0) {
                abs_val = val;
            } else {
                abs_val = -val;
            }
            FUN_0601dfc8(0, val, 0, abs_val);
        } else {
            FUN_0601e034();
        }
    }

    state_ptr = (s8 *)0x0609ABDC;
    state = *state_ptr;
    if (state == 123) {
        *state_ptr = 0;
    } else if (state == 124 || state == 125) {
        FUN_0601dfc8(0, 0x00050000, 0, 0x00050000);
        *state_ptr = (s8)(*state_ptr - 1);
    } else if (state == 126 || state == 127) {
        FUN_0601dfc8(0, (s32)0xFFFB0000, 0, 0x00050000);
        *state_ptr = (s8)(*state_ptr - 1);
    }
}

/* @func 0x0600FC9A DECOMPILED */
void FUN_0600fc9a(u8 a)
{
    vu16 *src = (vu16 *)FUN_06007ba2((u32)a << 4);
    vu16 *dst = (vu16 *)0x0609ABDE;
    s32 n;

    n = 0;
    do {
        dst[0] = src[0];
        src++;
        dst[1] = src[0];
        src++;
        n += 2;
        dst += 2;
    } while ((s8)n < 16);
}

/* @func 0x0600FCD0 DECOMPILED */
void FUN_0600fcd0(u8 index)
{
    volatile u16 *dst;
    volatile u16 *src;
    s32 i;

    dst = (volatile u16 *)FUN_06007ba2((u32)index * 16u);
    src = (volatile u16 *)0x0609ABDEu;

    for (i = 0; (s8)i < 16; i += 2) {
        dst[i] = src[i];
        dst[i + 1] = src[i + 1];
    }

    FUN_06007bac();
}

/* @func 0x0600FD0A DECOMPILED */
void FUN_0600fd0a(u8 index, s32 dr, s32 dg, s32 db)
{
    u16 *p;
    s32 i;
    u16 c;
    u16 msb;
    s16 r;
    s16 g;
    s16 b;

    p = (u16 *)FUN_06007ba2((u32)index << 4);

    for (i = 0; i < 16; i++) {
        c = p[i];
        msb = c & 0x8000;
        r = (s16)((c & 31) + dr);
        g = (s16)(((c >> 5) & 31) + dg);
        b = (s16)(((c >> 10) & 31) + db);

        if (r > 31) {
            r = 31;
        } else if (r < 0) {
            r = 0;
        }
        if (g > 31) {
            g = 31;
        } else if (g < 0) {
            g = 0;
        }
        if (b > 31) {
            b = 31;
        } else if (b < 0) {
            b = 0;
        }

        p[i] = (u16)(msb | ((u16)b << 10) | ((u16)g << 5) | (u16)r);
    }

    FUN_06007bac();
}

/* @func 0x06011966 DECOMPILED */
void FUN_06011966(void)
{
    u32 loop_count;
    u8 *work_ptr;

    loop_count = 0;
    work_ptr = (u8 *)0x0605A6E4;

    do {
        FUN_0600fd0a(work_ptr[2], -31, -31, -31);
        work_ptr += 6;
        FUN_0600fd0a(work_ptr[2], -31, -31, -31);
        work_ptr += 6;
        FUN_0600fd0a(work_ptr[2], -31, -31, -31);
        work_ptr += 6;
        loop_count += 3;
    } while ((s32)loop_count < 3);

    FUN_0600f9f4(1, 2);
    FUN_0600f9ba(57);
    FUN_0600fd0a(57, -31, -31, 57);
}
