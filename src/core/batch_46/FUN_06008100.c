/* ROM 0x06008100 */
// @func 0x06008100 DECOMPILED
#include "sh2.h"

extern void FUN_06009dd8(void);
extern void FUN_060082b4(s32 a, s32 b);
extern void FUN_060084e0(s32 a);
extern void FUN_0600545e(s32 a);
extern void FUN_0600c128(void *p);
extern void FUN_06008560(s32 a);
extern void FUN_06008662(s32 a);

#define G_0609AB09 (*(volatile u8 *)0x0609AB09)
#define G_060A1368 ((volatile u8 *)0x060A1368)
#define G_060A1444 (*(volatile u16 *)0x060A1444)
#define G_060A1448 (*(volatile u32 *)0x060A1448)
#define G_060A144C (*(volatile u32 *)0x060A144C)
#define G_060A1454 (*(volatile u8 *)0x060A1454)
#define G_060A1455 (*(volatile u8 *)0x060A1455)
#define G_060A481C ((u8 **)0x060A481C)
#define G_060A48C2 (*(volatile u8 *)0x060A48C2)
#define G_060A48F0 (*(volatile u16 *)0x060A48F0)
#define G_060A48F2 (*(volatile u8 *)0x060A48F2)

void FUN_06008100(void)
{
    u8 **ptrs;

    if (G_060A48F2 != 0) {
        return;
    }

    if (G_060A48F0 == 0 && G_060A1454 == 0) {
        FUN_06009dd8();
        FUN_060082b4(0, 1);
        FUN_060082b4(0, 3);
        FUN_060082b4(1, 0);
        FUN_060082b4(2, 0);
        FUN_060082b4(3, 0);
        FUN_060082b4(3, 1);
        FUN_060082b4(3, 1);
        FUN_060082b4(3, 3);

        G_060A1448 = G_060A1448 + 1;
        G_060A144C = G_060A144C + 1;
        if ((G_060A144C & 3) == 3) {
            G_060A144C = G_060A144C + 1;
        }
    }

    FUN_060084e0(3);
    FUN_060084e0(4);

    if (G_060A48F0 == 0 && G_060A1454 == 0) {
        FUN_060084e0(0);
        if (G_060A1455 == 0) {
            FUN_060084e0(1);
        }
        FUN_060084e0(2);
    }

    ptrs = G_060A481C;
    if (G_060A48F0 == 0) {
        *(u32 *)(ptrs[2] + 0xF0) = 0;
        *(u32 *)(ptrs[1] + 0xF0) = 0;
        *(u32 *)(ptrs[0] + 0xF0) = 0;
        *(u32 *)(ptrs[2] + 0xF4) = 0;
        *(u32 *)(ptrs[1] + 0xF4) = 0;
        *(u32 *)(ptrs[0] + 0xF4) = 0;
    }

    FUN_0600545e(4);
    if (G_060A48F0 == 0) {
        FUN_0600545e(3);
    }

    if (G_060A48F0 == 0 && G_060A1454 == 0) {
        FUN_0600545e(0);
        if (G_060A1455 == 0 || G_0609AB09 != 0) {
            FUN_0600545e(1);
        }
        FUN_0600545e(2);
    }

    G_060A1368[18] = 0;
    G_060A1368[38] = 0;
    G_060A1368[58] = 0;
    G_060A1368[78] = 0;
    G_060A1368[98] = 0;
    G_060A1444 = 0;

    if (G_060A48C2 == 3) {
        FUN_0600c128(ptrs[0] + 20);
        FUN_0600c128(ptrs[1] + 20);
        FUN_0600c128(ptrs[2] + 20);
    }

    FUN_06008560(0);
    FUN_06008560(1);
    FUN_06008560(2);
    FUN_06008560(3);
    FUN_06008560(4);

    FUN_06008662(0);
    FUN_06008662(1);
    FUN_06008662(2);
    FUN_06008662(3);
    FUN_06008662(4);
}
