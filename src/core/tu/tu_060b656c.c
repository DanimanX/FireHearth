/* Translation unit tu_060b656c (0x060B656C..0x060B73A8, 3644 bytes) */
#include "sh2.h"

extern s32  FUN_060b1b94(s32 a, s32 b);
extern s32  FUN_060b1ba8(s32 a, s32 b);
extern s32  FUN_060b615c(s32 angle);
extern s32  FUN_060b61f8(s32 angle);
extern void FUN_060b73a8(s32 arg);

void FUN_060b7234(s32 angle);

#define G_060C54D4 (*(s32 *)0x060C54D4)

static void rbg_rot_x(s32 angle);
static void rbg_rot_y(s32 angle);

/* @func 0x060B656C DECOMPILED */
void FUN_060b656c(s32 angle_xy, s32 angle_z, s32 arg2)
{
    u32 cur;
    u16 idx;
    s32 *m;
    u8 *rpara;

    switch (G_060C54D4) {
    case 1:
        idx = 0;
        break;
    case 2:
        idx = 1;
        break;
    default:
        return;
    }

    m = (s32 *)(0x060C46FC + (s32)(s8)((s8)idx * 36));
    m[0] = 0x00010000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x00010000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x00010000;

    if (((s32 *)0x060C34E8)[idx] != 0) {
        ((s32 *)0x060C3504)[idx] += angle_xy;
    } else {
        ((s32 *)0x060C3504)[idx] = 0;
    }

    ((s32 *)0x060C350C)[idx] += angle_z;

    if (((s32 *)0x060C3504)[idx] == 0 && angle_xy != 0) {
        switch (G_060C54D4) {
        case 1:
            *(u16 *)((u8 *)0x060C26DC + 4) &= 0xFF00;
            break;
        case 2:
            *(u16 *)((u8 *)0x060C26DC + 4) &= 0x00FF;
            break;
        }
    }

    if (arg2 != 0) {
        FUN_060b73a8(arg2);
    }

    if (((s32 *)0x060C34F0)[idx] != 0 && ((s32 *)0x060C3514)[idx] != 0) {
        ((s32 *)0x060C3504)[idx] = 0;
    }

    if (((s32 *)0x060C3504)[idx] != 0 || ((s32 *)0x060C351C)[idx] != 0) {
        m = (s32 *)(0x060C46FC + (s32)(s8)((s8)idx * 36));
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        m[0] = *(s32 *)(rpara + 76);
        m[4] = *(s32 *)(rpara + 80);
    } else if ((idx == 0 && (*(u16 *)0x060C26E0 & 0x00FF) != 0) ||
               (idx == 1 && (*(u16 *)0x060C26E0 & 0xFF00) != 0)) {
        m = (s32 *)(0x060C46FC + (s32)(s8)((s8)idx * 36));
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        m[0] = *(s32 *)(rpara + 76);
        m[4] = *(s32 *)(rpara + 80);
        *(s32 *)(rpara + 28) = *(s32 *)(rpara + 76);
        *(s32 *)(rpara + 44) = *(s32 *)(rpara + 80);
    }

    if (((s32 *)0x060C350C)[idx] != 0) {
        FUN_060b7234(((s32 *)0x060C350C)[idx]);
    }

    if (((s32 *)0x060C3504)[idx] != 0 || ((s32 *)0x060C351C)[idx] != 0) {
        if (((u16 *)0x060C34F8)[idx] != 0 && ((s32 *)0x060C34F0)[idx] == 0) {
            rbg_rot_y(((s32 *)0x060C3504)[idx]);
        } else {
            rbg_rot_x(((s32 *)0x060C3504)[idx]);
        }
    }
}

/* Internal helper at ROM 0x060B67C0: X-axis rotation + VDP2 K-table build */
static void rbg_rot_x(s32 angle)
{
    u32 cur;
    u16 idx;
    s32 sin_v;
    s32 cos_v;
    s32 *m;
    s32 m1, m2, m4, m5, m7, m8;
    u8 *rpara;
    s32 num;
    s32 den0;
    s32 kmode;
    u16 *ktab;
    u32 i;
    s32 den;

    switch (G_060C54D4) {
    case 1:
        idx = 0;
        *(u16 *)((u8 *)0x060C26DC + 4) &= 0xFF00;
        *(u16 *)((u8 *)0x060C26DC + 4) |= 0x0003;
        break;
    case 2:
        idx = 1;
        *(u16 *)((u8 *)0x060C26DC + 4) &= 0x00FF;
        *(u16 *)((u8 *)0x060C26DC + 4) |= 0x0300;
        break;
    default:
        return;
    }

    sin_v = FUN_060b615c(angle);
    cos_v = FUN_060b61f8(angle);

    m = (s32 *)(0x060C46FC + (s32)(s8)((s8)idx * 36));
    m1 = m[1];
    m2 = m[2];
    m4 = m[4];
    m5 = m[5];
    m7 = m[7];
    m8 = m[8];

    m[1] = FUN_060b1b94(m1, cos_v) + FUN_060b1b94(m2, sin_v);
    m[2] = -FUN_060b1b94(m1, sin_v) + FUN_060b1b94(m2, cos_v);
    m[4] = FUN_060b1b94(m4, cos_v) + FUN_060b1b94(m5, sin_v);
    m[5] = -FUN_060b1b94(m4, sin_v) + FUN_060b1b94(m5, cos_v);
    m[7] = FUN_060b1b94(m7, cos_v) + FUN_060b1b94(m8, sin_v);
    m[8] = -FUN_060b1b94(m7, sin_v) + FUN_060b1b94(m8, cos_v);

    rpara = (u8 *)0x060C270C + ((u32)idx << 7);
    *(s32 *)(rpara + 28) = m[0];
    *(s32 *)(rpara + 32) = m[1];
    *(s32 *)(rpara + 36) = m[2];
    *(s32 *)(rpara + 44) = m[4];
    *(s32 *)(rpara + 48) = m[5];

    num = m[6] * (s32)(*(s16 *)(rpara + 52) - *(s16 *)(rpara + 60))
        + m[7] * (s32)(*(s16 *)(rpara + 54) - *(s16 *)(rpara + 62))
        + m[8] * (s32)(*(s16 *)(rpara + 56) - *(s16 *)(rpara + 64))
        + (s32)((double)*(s16 *)(rpara + 64) * 65536.0)
        + ((s32 *)0x060C351C)[idx];
    den0 = -(m[6] * (s32)*(s16 *)(rpara + 52)) - (m[8] * (s32)*(s16 *)(rpara + 56));

    if (((s32 *)0x060C3514)[idx] != 0) {
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        *(s32 *)(rpara + 84) = *(s32 *)(rpara + 4) + 0x012C0000;
        *(s32 *)(rpara + 88) = FUN_060b61f8(((s32 *)0x060C3514)[idx]);
        *(s32 *)(rpara + 92) = FUN_060b615c(((s32 *)0x060C3514)[idx]);
        ((u32 *)0x060C34DC)[idx] = 819;
        ktab = (u16 *)(0x060C280C + (s32)(s16)((s16)idx * 1640));

        for (i = 0; i < ((u32 *)0x060C34DC)[idx]; i++) {
            den = m[7] * ((s32)i - (s32)*(s16 *)(rpara + 54) - 300) + den0;
            if (den / 256 == 0) {
                ktab[i] = 0x8000;
            } else {
                if (-FUN_060b1ba8(num, den) > 0x00040000 || -FUN_060b1ba8(num, den) < 0) {
                    ktab[i] = 0x8000;
                } else {
                    ktab[i] = (u16)(-FUN_060b1ba8(num, den) >> 6) & 0x7FFF;
                }
            }
        }
    } else {
        kmode = ((s32 *)0x060C34F0)[idx];
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        if (kmode != -1 && kmode != 0) {
            *(s32 *)(rpara + 84) = *(s32 *)(rpara + 4) + (s32)((double)(kmode / 2) * 65536.0);
        } else {
            *(s32 *)(rpara + 84) = *(s32 *)(rpara + 4);
        }
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        *(s32 *)(rpara + 88) = FUN_060b61f8(0);
        *(s32 *)(rpara + 92) = FUN_060b615c(0);
        ((u32 *)0x060C34DC)[idx] = (u32)*(u16 *)0x060C54DC;
        ktab = (u16 *)(0x060C280C + (s32)(s16)((s16)idx * 1640));

        for (i = 0; i < ((u32 *)0x060C34DC)[idx]; i++) {
            den = m[7] * ((s32)i - (s32)*(s16 *)(rpara + 54)) + den0;
            if (den / 256 == 0) {
                ktab[i] = 0x8000;
            } else {
                if (-FUN_060b1ba8(num, den) > 0x00040000 || -FUN_060b1ba8(num, den) < 0) {
                    ktab[i] = 0x8000;
                } else {
                    ktab[i] = (u16)(-FUN_060b1ba8(num, den) >> 6) & 0x7FFF;
                }
            }
        }
    }

    ((u16 *)0x060C34E4)[idx] = 1;
}

/* Internal helper at ROM 0x060B6D28: Y-axis rotation + VDP2 K-table build */
static void rbg_rot_y(s32 angle)
{
    u32 cur;
    u16 idx;
    s32 sin_v;
    s32 cos_v;
    s32 *m;
    s32 m0, m2, m3, m5, m6, m8;
    u8 *rpara;
    s32 num;
    s32 den0;
    u16 *ktab;
    u32 i;
    s32 den;

    switch (G_060C54D4) {
    case 1:
        idx = 0;
        *(u16 *)((u8 *)0x060C26DC + 4) &= 0xFF00;
        *(u16 *)((u8 *)0x060C26DC + 4) |= 0x0003;
        break;
    case 2:
        idx = 1;
        *(u16 *)((u8 *)0x060C26DC + 4) &= 0x00FF;
        *(u16 *)((u8 *)0x060C26DC + 4) |= 0x0300;
        break;
    default:
        return;
    }

    sin_v = FUN_060b615c(angle);
    cos_v = FUN_060b61f8(angle);

    m = (s32 *)(0x060C46FC + (s32)(s8)((s8)idx * 36));
    m0 = m[0];
    m2 = m[2];
    m3 = m[3];
    m5 = m[5];
    m6 = m[6];
    m8 = m[8];

    m[0] = FUN_060b1b94(m0, cos_v) - FUN_060b1b94(m2, sin_v);
    m[2] = FUN_060b1b94(m0, sin_v) + FUN_060b1b94(m2, cos_v);
    m[3] = FUN_060b1b94(m3, cos_v) - FUN_060b1b94(m5, sin_v);
    m[5] = FUN_060b1b94(m3, sin_v) + FUN_060b1b94(m5, cos_v);
    m[6] = FUN_060b1b94(m6, cos_v) - FUN_060b1b94(m8, sin_v);
    m[8] = FUN_060b1b94(m6, sin_v) + FUN_060b1b94(m8, cos_v);

    rpara = (u8 *)0x060C270C + ((u32)idx << 7);
    *(s32 *)(rpara + 28) = m[0];
    *(s32 *)(rpara + 36) = m[2];
    *(s32 *)(rpara + 40) = m[3];
    *(s32 *)(rpara + 44) = m[4];
    *(s32 *)(rpara + 48) = m[5];

    num = m[6] * (s32)(*(s16 *)(rpara + 52) - *(s16 *)(rpara + 60))
        + m[7] * (s32)(*(s16 *)(rpara + 54) - *(s16 *)(rpara + 62))
        + m[8] * (s32)(*(s16 *)(rpara + 56) - *(s16 *)(rpara + 64))
        + (s32)((double)*(s16 *)(rpara + 64) * 65536.0)
        + ((s32 *)0x060C351C)[idx];
    den0 = -(m[7] * (s32)*(s16 *)(rpara + 54)) - (m[8] * (s32)*(s16 *)(rpara + 56));

    if (((s32 *)0x060C3514)[idx] != 0) {
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        *(s32 *)(rpara + 84) = *(s32 *)(rpara + 0) + 0x012C0000;
        *(s32 *)(rpara + 88) = FUN_060b61f8(((s32 *)0x060C3514)[idx] + 0x005A0000);
        *(s32 *)(rpara + 92) = FUN_060b615c(((s32 *)0x060C3514)[idx] + 0x005A0000);
        ((u32 *)0x060C34DC)[idx] = 819;
        ktab = (u16 *)(0x060C280C + (s32)(s16)((s16)idx * 1640));

        for (i = 0; i < ((u32 *)0x060C34DC)[idx]; i++) {
            den = m[6] * ((s32)i - (s32)*(s16 *)(rpara + 52) - 300) + den0;
            if (den / 256 == 0) {
                ktab[i] = 0x8000;
            } else {
                if (-FUN_060b1ba8(num, den) > 0x00040000 || -FUN_060b1ba8(num, den) < 0) {
                    ktab[i] = 0x8000;
                } else {
                    ktab[i] = (u16)(-FUN_060b1ba8(num, den) >> 6) & 0x7FFF;
                }
            }
        }
    } else {
        rpara = (u8 *)0x060C270C + ((u32)idx << 7);
        *(s32 *)(rpara + 84) = *(s32 *)(rpara + 0);
        *(s32 *)(rpara + 88) = FUN_060b61f8(0x005A0000);
        *(s32 *)(rpara + 92) = FUN_060b615c(0x005A0000);
        ((u32 *)0x060C34DC)[idx] = (u32)*(u16 *)0x060C54DA;
        ktab = (u16 *)(0x060C280C + (s32)(s16)((s16)idx * 1640));

        for (i = 0; i < ((u32 *)0x060C34DC)[idx]; i++) {
            den = m[6] * ((s32)i - (s32)*(s16 *)(rpara + 52)) + den0;
            if (den / 256 == 0) {
                ktab[i] = 0x8000;
            } else {
                if (-FUN_060b1ba8(num, den) > 0x00040000 || -FUN_060b1ba8(num, den) < 0) {
                    ktab[i] = 0x8000;
                } else {
                    ktab[i] = (u16)(-FUN_060b1ba8(num, den) >> 6) & 0x7FFF;
                }
            }
        }
    }

    ((u16 *)0x060C34E4)[idx] = 1;
}

/* @func 0x060B7234 DECOMPILED */
void FUN_060b7234(s32 angle)
{
    s32 slot;
    s32 s;
    s32 c;
    s32 *mat;
    u8 *dst;
    s32 m0, m1, m3, m4, m6, m7;
    s32 mode;

    mode = G_060C54D4;
    if (mode == 1) {
        slot = 0;
    } else if (mode == 2) {
        slot = 1;
    } else {
        return;
    }

    s = FUN_060b615c(angle);
    c = FUN_060b61f8(angle);

    mat = (s32 *)(0x060C46FC + (s32)(s8)((s8)slot * 36));
    m0 = mat[0];
    m1 = mat[1];
    m3 = mat[3];
    m4 = mat[4];
    m6 = mat[6];
    m7 = mat[7];

    mat[0] = FUN_060b1b94(m0, c) + FUN_060b1b94(m1, s);
    mat[1] = -FUN_060b1b94(m0, s) + FUN_060b1b94(m1, c);

    mat[3] = FUN_060b1b94(m3, c) + FUN_060b1b94(m4, s);
    mat[4] = -FUN_060b1b94(m3, s) + FUN_060b1b94(m4, c);

    mat[6] = FUN_060b1b94(m6, c) + FUN_060b1b94(m7, s);
    mat[7] = -FUN_060b1b94(m6, s) + FUN_060b1b94(m7, c);

    dst = (u8 *)(0x060C270C + ((u32)slot << 7));
    *(s32 *)(dst + 28) = mat[0];
    *(s32 *)(dst + 32) = mat[1];
    *(s32 *)(dst + 40) = mat[3];
    *(s32 *)(dst + 44) = mat[4];
}
