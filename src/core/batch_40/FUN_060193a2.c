/* ROM 0x060193A2 */
// @func 0x060193A2 DECOMPILED
#include "sh2.h"

extern s32 FUN_0601d252(void);
extern void FUN_0601cf08(void);
extern void FUN_0601d1c6(s32 idx);
extern s16 FUN_06027d86(s16 arg0, s32 arg1);

#define G_060A481C ((volatile u32 *)0x060A481C)
#define G_060BFC4A ((volatile u8 *)0x060BFC4A)
#define G_060A1455 (*(volatile u8 *)0x060A1455)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)
#define G_060A141C (*(volatile u32 *)0x060A141C)

/* Resets three actor/entity records referenced through 0x060A481C and their
 * 10-byte companion entries at 0x060BFC4A when FUN_0601d252() is non-zero,
 * then advances the scene/stage ID at 0x060BFBCC and sets state 0x060A141C = 4. */
void FUN_060193a2(void)
{
    u32 obj0;
    u32 obj1;
    u32 obj2;

    if (FUN_0601d252() == 0) {
        return;
    }

    FUN_0601cf08();
    FUN_0601d1c6(0);
    FUN_0601d1c6(1);
    FUN_0601d1c6(2);

    obj0 = G_060A481C[0];
    *(volatile u8 *)(obj0 + 12) = 0;
    obj1 = G_060A481C[1];
    *(volatile u8 *)(obj1 + 12) = 0;
    obj2 = G_060A481C[2];
    *(volatile u8 *)(obj2 + 12) = 0;

    G_060BFC4A[9] = 0;
    G_060BFC4A[8] = 0;
    G_060BFC4A[19] = 0;
    G_060BFC4A[18] = 0;
    G_060BFC4A[29] = 0;
    G_060BFC4A[28] = 0;

    obj0 = G_060A481C[0];
    *(volatile u16 *)(obj0 + 0x80) = (u16)(*(volatile u16 *)(obj0 + 0x80) & 0xFFFEU);
    obj1 = G_060A481C[1];
    *(volatile u16 *)(obj1 + 0x80) = (u16)(*(volatile u16 *)(obj1 + 0x80) & 0xFFFEU);
    obj2 = G_060A481C[2];
    *(volatile u16 *)(obj2 + 0x80) = (u16)(*(volatile u16 *)(obj2 + 0x80) & 0xFFFEU);

    obj0 = G_060A481C[0];
    *(volatile u32 *)(obj0 + 36) = 0;
    obj1 = G_060A481C[1];
    *(volatile u32 *)(obj1 + 36) = 0;
    obj2 = G_060A481C[2];
    *(volatile u32 *)(obj2 + 36) = 0;

    G_060A1455 = 0;
    G_060BFBCC = FUN_06027d86(G_060BFBCC, 0);
    G_060A141C = 4UL;
}
