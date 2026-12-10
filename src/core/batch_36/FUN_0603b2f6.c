/* ROM 0x0603B2F6 */
// @func 0x0603B2F6 DECOMPILED
#include "sh2.h"

/* Updates the menu cursor index at 0x060A4CFA based on directional input dir
 * (1..4), the current character record in 0x060BFC4A[0x060A4CF9 * 10], and
 * FUN_06027f50(0x060BFBCC). Finishes by tail-calling FUN_0603c60c with the
 * previous and updated cursor indices. */
extern s16 FUN_06027f50(s16 arg);
extern void FUN_0603c60c(s16 old_pos, s16 new_pos);

#define G_060A4CF9 (*(volatile s8 *)0x060A4CF9)
#define G_060A4CFA (*(volatile s16 *)0x060A4CFA)
#define G_060BFC4A ((volatile s8 *)0x060BFC4A)
#define G_060BFC4F ((volatile s8 *)0x060BFC4F)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)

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
