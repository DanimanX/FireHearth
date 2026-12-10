/* ROM 0x06028FA2 */
// @func 0x06028FA2 DECOMPILED
#include "sh2.h"

#define G_06069BB4 (*(volatile s16 *)0x06069BB4u)
#define G_0609C1E4 (*(volatile s16 *)0x0609C1E4u)
#define G_0609C1E8 (*(volatile s32 *)0x0609C1E8u)
#define G_0609C1EE (*(volatile u8  *)0x0609C1EEu)
#define G_060A141C (*(volatile s32 *)0x060A141Cu)
#define G_060A1478 (*(volatile s16 *)0x060A1478u)
#define G_060A16E0 (*(volatile s8  *)0x060A16E0u)
#define G_060A1730 (*(volatile s32 *)0x060A1730u)
#define G_060A1734 (*(volatile s32 *)0x060A1734u)
#define G_060A47AA (*(volatile s16 *)0x060A47AAu)
#define G_060A47AC (*(volatile s16 *)0x060A47ACu)
#define G_060A47D8 (*(volatile u8  *)0x060A47D8u)
#define G_060A4814 (*(volatile u8  *)0x060A4814u)
#define G_060A481C (*(volatile u8 **)0x060A481Cu)
#define G_060A4854 (*(volatile u16 *)0x060A4854u)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCCu)
#define G_060BFBCE (*(volatile s16 *)0x060BFBCEu)

extern void FUN_06019aaa(void);
extern s32 FUN_0601dbae(s32 id);
extern void FUN_0602a024(s32 a0, s32 a1);
extern void FUN_060acce8(s32 a0, s32 a1);
extern s32 FUN_060b1ba8(s32 num, s32 den);

/* Dispatches a map/event trigger record according to its action type (0..11). */
s32 FUN_06028fa2(s16 arg0, u8 *rec)
{
    s16 override_val;
    s16 type;
    s16 stage;
    s16 val18;
    u8 *tbl;
    u8 *arr;
    u8 *entry;
    volatile u8 *player;
    s32 tx;
    s32 ty;
    s32 dx;
    s32 dy;

    type = 0;
    override_val = G_06069BB4;
    if (override_val == 0) {
        type = *(volatile s16 *)(rec + 14);
    } else if (override_val == 1) {
        type = 4;
    } else if (override_val == 2) {
        type = 3;
    }

    stage = G_060BFBCC;
    val18 = *(volatile s16 *)(rec + 18);

    switch (type) {
    case 0:
        return 0;

    case 1:
        tbl = *(u8 **)(0x06068B1Cu + (s16)(stage * 52));
        arr = *(u8 **)(tbl + (s32)val18 * 24);
        entry = arr + (s32)(*(volatile s16 *)(rec + 20)) * 22;
        *(volatile s16 *)(entry + 18) = G_060A1478;

        tbl = *(u8 **)(0x06068B1Cu + (s16)(G_060BFBCC * 52));
        arr = *(u8 **)(tbl + (s32)(*(volatile s16 *)(rec + 18)) * 24);
        entry = arr + (s32)(*(volatile s16 *)(rec + 20)) * 22;
        *(volatile s16 *)(entry + 20) = arg0;

        G_060A1730 = 0x00008000;
        return 0;

    case 2:
        G_060A1730 = 0x00008000;
        return 0;

    case 3:
        G_0609C1E4 = -1;
        G_060A47AC = 1;
        FUN_0602a024(65, 3);
        FUN_0602a024(64 | (s32)G_060A16E0, 4);
        G_060A4814 = 1u;
        FUN_060acce8(0x0800, 2);
        FUN_060acce8(0x0200, 1);
        FUN_060acce8(0x1000, 4);
        return 1;

    case 4:
        G_0609C1E4 = 1;
        G_060A47AC = 0;
        FUN_0602a024(65, 4);
        FUN_0602a024(64 | (s32)G_060A16E0, 6);
        G_060A4814 = 0u;
        FUN_060acce8(0x0800, 4);
        FUN_060acce8(0x0200, 3);
        FUN_060acce8(0x1000, 6);
        return 1;

    case 5:
        G_060BFBCC = val18;
        if (*(volatile s16 *)(rec + 18) != 0) {
            G_060BFBCE = *(volatile s16 *)(rec + 20);
        } else {
            G_060BFBCE = 1;
        }
        G_060A141C = 4;
        return 0;

    case 6:
        G_060A1730 = 0x00008000;
        G_060A47AA = 1;
        G_060A47AC = 0;
        return 0;

    case 7:
        G_060A1730 = 0x00008000;
        G_060A47AA = 2;
        G_060A47AC = 0;
        return 0;

    case 8:
        return 2;

    case 9:
        G_060A47D8 = 1u;
        return 3;

    case 10:
        G_060A47D8 = 2u;
        player = G_060A481C;
        if (*(volatile s32 *)(player + 36) > 0) {
            return 4;
        }
        tx = (s32)(*(volatile s16 *)(rec + 2)) << 16;
        ty = (s32)(*(volatile s16 *)(rec + 4)) << 16;
        G_0609C1E8 = 0x01400000;
        dx = (s32)(*(volatile s16 *)(rec + 6)) << 16;
        dy = (s32)(*(volatile s16 *)(rec + 8)) << 16;
        if (dx <= 0) {
            dx = 1;
        }
        if (dy <= 0) {
            dy = 1;
        }
        G_060A1730 = FUN_060b1ba8(*(volatile s32 *)(G_060A481C + 28) - tx, dx);
        G_060A1734 = FUN_060b1ba8(*(volatile s32 *)(G_060A481C + 32) - ty, dy);
        G_060A4854 |= 0x8000u;
        FUN_06019aaa();
        G_0609C1EE = 1u;
        return 0;

    case 11:
        if ((s16)FUN_0601dbae((s32)stage + 900) == 0) {
            return 1;
        }
        return 0;

    default:
        return 0;
    }
}
