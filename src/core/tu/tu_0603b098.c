/* Translation unit tu_0603b098 (0x0603B098..0x0603B804) */
#include "sh2.h"

extern void FUN_0603afb4(void);
extern void FUN_0601d198(s16);
extern void FUN_0603c9f4(void);
extern void FUN_0603ce14(void);
extern void FUN_0603cf78(void);
extern void FUN_0603d098(void);
extern void FUN_0603d2ec(void);
extern void FUN_0603d54c(void);
extern void FUN_0603c91c(void);
extern void FUN_0603b850(s16 arg);
extern void FUN_0603b918(s16 arg);
extern void FUN_0603bab2(s16 arg);
extern void FUN_0603bb84(s16 arg);
extern s16 FUN_06027f50(s16 arg);
extern void FUN_0603c60c(s16 old_pos, s16 new_pos);
extern void FUN_06055cf4(u32 count, u8 *dst, u8 *src);
extern u32 FUN_0603bdbc(u32 a, u32 b, u32 c);

#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4CF6 (*(const volatile u16 *)0x060A4CF6)
#define G_060A4CF8 (*(s16 *)0x060A4CF8)
#define G_060A4CF9 (*(volatile s8 *)0x060A4CF9)
#define G_060A4CFA (*(volatile s16 *)0x060A4CFA)
#define G_060A4CFC (*(volatile s16 *)0x060A4CFC)
#define G_060A4CFE (*(volatile s16 *)0x060A4CFE)
#define G_060A4D00 (*(volatile s16 *)0x060A4D00)
#define G_060A4D02 (*(volatile s16 *)0x060A4D02)
#define G_060A4D04 (*(volatile s16 *)0x060A4D04)
#define G_060A4D0A (*(volatile u8 *)0x060A4D0A)
#define G_0607488E (*(volatile u16 *)0x0607488E)
#define G_060BFC4A ((volatile s8 *)0x060BFC4A)
#define G_060BFC4F ((volatile s8 *)0x060BFC4F)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)

void helper_0603b258(s16 idx);
u32 FUN_0603b772(u32 which);

/* @func 0x0603B098 DECOMPILED */
void FUN_0603b098(void)
{
    s16 zero = 0;
    s16 two = 2;
    s16 *counter_ptr;
    u16 *mode_ptr;
    u16 mode;
    s16 counter;
    s16 *table_base;
    s16 table_index;
    s16 table_value;
    s16 one = 1;
    s16 three = 3;
    u8 raw_index;
    s16 *result_ptr;

    counter_ptr = (s16 *)0x060A4CF8;
    mode_ptr = (u16 *)0x060A4CF4;
    mode = *mode_ptr;

    if (mode == 9) {
        counter = G_060A4CF8;
        counter = counter + 1;
        G_060A4CF8 = counter;
        if (counter <= two) {
            goto done;
        }
        G_060A4CF8 = zero;
    } else if (mode == 11) {
        counter = G_060A4CF8;
        counter = counter - 1;
        G_060A4CF8 = counter;
        if (counter < 0) {
            G_060A4CF8 = two;
        }
    }

done:
    FUN_0603afb4();
    FUN_0601d198(0);

    table_value = G_060A4CF8;

    result_ptr = (s16 *)0x060A4CFA;
    table_index = *result_ptr;

    if (table_index < one || table_index > three) {
        goto return_func;
    }

    raw_index = *(u8 *)((u8 *)counter_ptr + 1);
    table_base = (s16 *)0x060BFC4A;
    table_value = table_base[(raw_index * 5) + 6];

    if (table_index == 1) {
        if (table_value == 0) {
            *(s16 *)0x060A4CFA = zero;
        }
    } else if (table_index == 2) {
        if (table_value > two) {
            goto return_func;
        }
        if (table_value == 0) {
            *(s16 *)0x060A4CFA = zero;
        } else if (table_value == 1) {
            *(s16 *)0x060A4CFA = one;
        }
    } else if (table_index == 3) {
        if (table_value > three) {
            goto return_func;
        }
        if (table_value == 0) {
            *(s16 *)0x060A4CFA = zero;
        } else if (table_value == 1) {
            *(s16 *)0x060A4CFA = one;
        } else if (table_value == 2) {
            *(s16 *)0x060A4CFA = two;
        }
    }

return_func:
    return;
}

/* @func 0x0603B160 DECOMPILED */
void FUN_0603b160(void)
{
    switch (G_060A4CF6) {
    case 0: FUN_0603c9f4(); break;
    case 1: FUN_0603ce14(); break;
    case 2: FUN_0603cf78(); break;
    case 3: FUN_0603d098(); break;
    case 4: FUN_0603d2ec(); break;
    case 5: FUN_0603d54c(); break;
    case 6: break;
    default: break;
    }

    FUN_0603c91c();
}

/* @func 0x0603B1C6 DECOMPILED */
void FUN_0603b1c6(void)
{
    switch (*(u16 *)0x060A4CF4) {
    case 6:
        helper_0603b258(*(s16 *)0x060A4CFA);
        break;
    case 13:
        FUN_0603b850(*(s16 *)0x060A4CFE);
        break;
    case 16:
        FUN_0603b918(*(s16 *)0x060A4D00);
        break;
    case 19:
        FUN_0603b772((u16)*(s16 *)0x060A4CFC);
        break;
    case 22:
        FUN_0603bab2(*(s16 *)0x060A4D02);
        break;
    case 25:
        FUN_0603bb84(*(s16 *)0x060A4D04);
        break;
    default:
        break;
    }
}

void helper_0603b258(s16 idx)
{
    u32 pos_buf[13];
    u32 frame_buf[2];
    const u32 *src_pos;
    const u32 *src_frame;
    s16 *pos_xy;
    s16 *frames;
    s32 i;
    u16 anim;

    src_pos = (const u32 *)0x060A9260;
    for (i = 0; i < 13; i++) {
        pos_buf[i] = src_pos[i];
    }

    src_frame = (const u32 *)0x060A9294;
    frame_buf[0] = src_frame[0];
    frame_buf[1] = src_frame[1];

    if ((G_060A4D0A & 7U) == 0) {
        G_0607488E = (u16)(G_0607488E + 1);
        if (G_0607488E > 3U) {
            G_0607488E = 0;
        }
    }

    anim = G_0607488E;
    frames = (s16 *)frame_buf;
    pos_xy = (s16 *)pos_buf + (u32)(u16)idx * 2;
    FUN_0603bdbc(pos_xy[0], pos_xy[1], frames[anim]);
}

/* @func 0x0603B2F6 DECOMPILED */
void FUN_0603b2f6(u16 dir)
{
    s16 old_pos;
    volatile s8 *entry;
    s8 count_val;
    s8 flags_val;
    s16 mode;
    s8 f;

    old_pos = G_060A4CFA;
    entry = G_060BFC4A + (s8)(G_060A4CF9 * 10);
    count_val = entry[6];
    flags_val = entry[5];
    mode = G_060BFBCC;

    switch (dir) {
    case 1:
        switch ((s32)old_pos) {
        case 0:
            if (entry[0] != 0 && (entry[5] & 1) != 0) {
                G_060A4CFA = 9;
            }
            break;
        case 1:
            G_060A4CFA = 6;
            break;
        case 2:
            if (FUN_06027f50(mode) != 2) {
                G_060A4CFA = 7;
            }
            break;
        case 3:
            G_060A4CFA = 8;
            break;
        case 4:
        case 9:
        case 10:
        case 11:
            G_060A4CFA = 0;
            break;
        case 5:
        case 6:
            if (count_val >= 1) {
                G_060A4CFA = 1;
            }
            break;
        case 7:
            if (count_val >= 2) {
                G_060A4CFA = 2;
            }
            break;
        case 8:
            if (count_val >= 3) {
                G_060A4CFA = 3;
            }
            break;
        default:
            break;
        }
        break;

    case 2:
        switch ((s32)old_pos) {
        case 0:
            if (entry[0] != 0 && (entry[5] & 1) != 0) {
                G_060A4CFA = 9;
            } else if (FUN_06027f50(mode) != 2) {
                G_060A4CFA = 4;
            }
            break;
        case 1:
            G_060A4CFA = 6;
            break;
        case 2:
            if (FUN_06027f50(mode) != 2) {
                G_060A4CFA = 7;
            }
            break;
        case 3:
            G_060A4CFA = 8;
            break;
        case 4:
        case 9:
        case 10:
        case 11:
            G_060A4CFA = 0;
            break;
        case 5:
        case 6:
            if (count_val >= 1) {
                G_060A4CFA = 1;
            }
            break;
        case 7:
            if (count_val >= 2) {
                G_060A4CFA = 2;
            }
            break;
        case 8:
            if (count_val >= 3) {
                G_060A4CFA = 3;
            }
            break;
        default:
            break;
        }
        break;

    case 3:
        switch ((s32)old_pos) {
        case 0:
            if (count_val == 0) {
                G_060A4CFA = 0;
            } else if (count_val == 1) {
                G_060A4CFA = 1;
            } else if (count_val == 2) {
                G_060A4CFA = 2;
            } else if (count_val == 3) {
                G_060A4CFA = 3;
            }
            break;
        case 1:
            G_060A4CFA = 0;
            break;
        case 2:
            G_060A4CFA = 1;
            break;
        case 3:
            G_060A4CFA = 2;
            break;
        case 4:
            if ((flags_val & 2) != 0) {
                G_060A4CFA = 11;
            } else if ((flags_val & 4) != 0) {
                G_060A4CFA = 10;
            } else if ((flags_val & 1) != 0) {
                G_060A4CFA = 9;
            } else {
                G_060A4CFA = 8;
            }
            break;
        case 5:
            G_060A4CFA = 4;
            break;
        case 6:
            if (FUN_06027f50(mode) != 2) {
                G_060A4CFA = 5;
            } else {
                f = G_060BFC4F[(s8)(G_060A4CF9 * 10)];
                if ((f & 2) != 0) {
                    G_060A4CFA = 11;
                } else {
                    f = G_060BFC4F[(s8)(G_060A4CF9 * 10)];
                    if ((f & 4) != 0) {
                        G_060A4CFA = 10;
                    } else {
                        f = G_060BFC4F[(s8)(G_060A4CF9 * 10)];
                        if ((f & 1) != 0) {
                            G_060A4CFA = 9;
                        } else {
                            G_060A4CFA = 8;
                        }
                    }
                }
            }
            break;
        case 7:
            G_060A4CFA = 6;
            break;
        case 8:
            if (G_060BFC4A[6] != 0 && FUN_06027f50(G_060BFBCC) != 2) {
                G_060A4CFA = 7;
            } else {
                G_060A4CFA = 6;
            }
            break;
        case 9:
            G_060A4CFA = 8;
            break;
        case 10:
            G_060A4CFA = 9;
            break;
        case 11:
            G_060A4CFA = 10;
            break;
        default:
            break;
        }
        break;

    case 4:
        switch ((s32)old_pos) {
        case 0:
            if (count_val != 0) {
                G_060A4CFA = 1;
            }
            break;
        case 1:
            if (count_val >= 2) {
                G_060A4CFA = 2;
            } else {
                G_060A4CFA = 0;
            }
            break;
        case 2:
            if (count_val >= 3) {
                G_060A4CFA = 3;
            } else {
                G_060A4CFA = 0;
            }
            break;
        case 3:
            G_060A4CFA = 0;
            break;
        case 4:
            G_060A4CFA = 5;
            break;
        case 5:
            G_060A4CFA = 6;
            break;
        case 6:
            if (G_060BFC4A[6] != 0 && FUN_06027f50(G_060BFBCC) != 2) {
                G_060A4CFA = 7;
            } else {
                G_060A4CFA = 8;
            }
            break;
        case 7:
            G_060A4CFA = 8;
            break;
        case 8:
            if ((flags_val & 1) != 0) {
                G_060A4CFA = 9;
            } else if (FUN_06027f50(mode) == 2) {
                G_060A4CFA = 6;
            } else {
                G_060A4CFA = 4;
            }
            break;
        case 9:
            if ((flags_val & 4) != 0) {
                G_060A4CFA = 10;
            } else if (FUN_06027f50(mode) == 2) {
                G_060A4CFA = 6;
            } else {
                G_060A4CFA = 4;
            }
            break;
        case 10:
            if ((flags_val & 2) != 0) {
                G_060A4CFA = 11;
            } else if (FUN_06027f50(mode) == 2) {
                G_060A4CFA = 6;
            } else {
                G_060A4CFA = 4;
            }
            break;
        case 11:
            if (FUN_06027f50(mode) == 2) {
                G_060A4CFA = 6;
            } else {
                G_060A4CFA = 4;
            }
            break;
        default:
            break;
        }
        break;

    default:
        break;
    }

    FUN_0603c60c(old_pos, G_060A4CFA);
}

/* @func 0x0603B772 DECOMPILED */
u32 FUN_0603b772(u32 which)
{
    u8 frame[88];
    u16 *sel = (u16 *)frame;
    u16 *tbl = (u16 *)(frame + 8);
    u8 *p;
    u32 idx;

    *sel = (u16)which;

    FUN_06055cf4(72, frame + 16, (u8 *)0x060A929C);

    *(u32 *)(frame + 8) = *(u32 *)0x060A92E4;
    *(u32 *)(frame + 12) = *(u32 *)(0x060A92E4 + 4);

    if ((*(u8 *)0x060A4D0A & 7) == 0) {
        u16 c = (u16)(*(u16 *)0x06074890 + 1);

        *(u16 *)0x06074890 = c;
        if (c > 3)
            *(u16 *)0x06074890 = 0;
    }

    idx = *(u16 *)0x06074890;
    p = frame + 16 + 4 * (which & 0xFFFF);

    return FUN_0603bdbc(*(u16 *)p, *(u16 *)(p + 2), tbl[idx]);
}
