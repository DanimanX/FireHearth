/* Translation unit tu_06016e54 (0x06016E54..0x06017054, 512 bytes) */
#include "sh2.h"

extern u16 FUN_0600d17e(s8 a0);
extern s8  mkr_opposite_dir(s8 dir);
extern void FUN_0601665c(void *p);
extern void FUN_060164e8(void *p);

#define G_0609AB14 ((u32 *)0x0609AB14)
#define G_0609AAFC (*(s8 *)0x0609AAFC)
#define G_0609AAFD (*(s8 *)0x0609AAFD)
#define G_060A4860 (*(s8 *)0x060A4860)
#define G_060A4862 (*(s8 *)0x060A4862)
#define G_060A4863 (*(s8 *)0x060A4863)
#define G_060A4864 (*(s8 *)0x060A4864)
#define G_060A4865 (*(s8 *)0x060A4865)
#define G_060A4866 (*(s8 *)0x060A4866)

/* ROM 0x06016E54 */
/* @func 0x06016E54 DECOMPILED */
s32 FUN_06016e54(s8 sel, s8 v)
{
    u32 lo = 0;
    u32 hi = 0;

    switch (sel) {
    case 0:
        lo = G_0609AB14[0];
        hi = G_0609AB14[2];
        break;
    case 1:
        lo = G_0609AB14[3];
        hi = G_0609AB14[5];
        break;
    case 2:
        lo = G_0609AB14[2];
        hi = G_0609AB14[5];
        break;
    case 3:
        lo = G_0609AB14[0];
        hi = G_0609AB14[3];
        break;
    }

    if ((lo & 0x8000U) != 0 && (hi & 0x8000U) != 0) {
        if (FUN_0600d17e(v) & (((lo >> 24) & 0xFU) | ((hi >> 24) & 0xFU))) {
            return 1;
        }
    }
    return 0;
}

/* ROM 0x06016EC6 */
/* @func 0x06016EC6 DECOMPILED */
void FUN_06016ec6(u8 *p)
{
    s8 dir;
    s32 ok;

    if (*(u32 *)(p + 36) != 0) {
        G_060A4864 = 0;
        return;
    }
    if (p[12] != 1 && p[12] != 2 && p[12] != 3) {
        G_060A4864 = 0;
        return;
    }

    dir = G_0609AAFC;
    ok = (dir >= 0 && dir <= 3) ? 1 : 0;
    if (ok != 0) {
        if (G_060A4862 != 0 || G_060A4860 != 0) {
            G_060A4864++;
        } else if (G_060A4863 != 0) {
            dir = G_0609AAFD;
            if (dir >= 0 && dir <= 3) {
                if (FUN_06016e54(G_0609AAFD, mkr_opposite_dir(dir)) == 0) {
                    G_060A4864++;
                } else {
                    G_060A4864 = 0;
                    return;
                }
            } else {
                G_060A4864 = 0;
                return;
            }
        } else {
            G_060A4864 = 0;
        }

        if (G_060A4864 >= 30) {
            FUN_0601665c(p);
            G_060A4864 = 0;
            G_060A4865 = 0;
        }
    } else {
        G_060A4864 = 0;
    }
}

/* Unlisted gap helper at 0x06016FAC..0x06017043 */
void FUN_06016fac(u8 *p)
{
    s8 dir;
    s32 ok;

    if (p[0x11D] != 0) {
        return;
    }

    dir = G_0609AAFC;
    switch (p[14]) {
    case 0:
        ok = (dir >= 0 && dir <= 3) ? 1 : 0;
        if (ok != 0) {
            G_060A4865++;
            if (++G_060A4865 >= 30) {
                G_060A4866 = 1;
                *(s16 *)(p + 18) = 0;
                p[14]++;
            }
        } else {
            G_060A4866 = 0;
            FUN_060164e8(p);
        }
        break;
    case 1:
        ok = (dir >= 0 && dir <= 3) ? 1 : 0;
        if (ok != 0) {
            *(s16 *)(p + 18) += 1;
            if (*(s16 *)(p + 18) > 16) {
                G_060A4866 = 0;
                p[14] = 0;
            }
        } else {
            G_060A4866 = 0;
            p[14] = 0;
            FUN_060164e8(p);
        }
        break;
    }
}
