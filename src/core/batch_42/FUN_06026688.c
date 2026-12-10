/* ROM 0x06026688 */
// @func 0x06026688 DECOMPILED
#include "sh2.h"

extern void FUN_0602a1ca(s32 ch, s32 val);
extern void FUN_0602a14c(s32 ch, s32 val);
extern void FUN_0602a06e(s32 ch, s32 val);
extern void FUN_0602a024(s32 ch, s32 val);
extern void FUN_0602a450(s32 ch, u32 tbl);
extern void FUN_060af1fa(void);
extern void FUN_060aed60(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern void FUN_060aeb48(void);

/* Resets VDP2 scroll/background state blocks at 0x060C2654, 0x060C262C,
 * 0x060C269C, 0x060A1950, and 0x060A3260, resets all four scroll layers,
 * clears window/effect registers, and syncs VDP state. */
void FUN_06026688(void)
{
    u32 p;
    u32 p1;
    u32 p2;

    p = 0x060C2654;
    *(u16 *)(p + 8) = 0;
    *(u16 *)(p + 10) = 0;
    *(u16 *)(p + 12) = 0;
    *(u16 *)(p + 14) = 0;
    *(u16 *)(p + 16) = 0;
    *(u16 *)(p + 18) = 0;

    p = 0x060C262C;
    *(u16 *)(p + 34) = 0;
    *(u16 *)(p + 36) = 0;
    *(u16 *)(p + 38) = 0;

    p = 0x060C269C;
    *(u32 *)(p + 0) = 0;
    *(u32 *)(p + 4) = 0;
    *(u32 *)(p + 8) = 0x00010000;
    *(u32 *)(p + 12) = 0x00010000;
    *(u32 *)(p + 16) = 0;
    *(u32 *)(p + 20) = 0;
    *(u32 *)(p + 24) = 0x00010000;
    *(u32 *)(p + 28) = 0x00010000;
    *(u16 *)(p + 32) = 0;
    *(u16 *)(p + 34) = 0;
    *(u16 *)(p + 36) = 0;
    *(u16 *)(p + 38) = 0;
    *(u16 *)(p + 40) = 0;
    *(u16 *)(p + 42) = 0;
    *(u32 *)(p + 44) = 0;
    *(u32 *)(p + 48) = 0;
    *(u32 *)(p + 52) = 0;
    *(u32 *)(p + 56) = 0;
    *(u32 *)(p + 60) = 0;

    FUN_0602a1ca(0, 0);
    FUN_0602a1ca(1, 0);
    FUN_0602a1ca(2, 0);
    FUN_0602a1ca(3, 0);

    FUN_0602a14c(0, 0);
    FUN_0602a14c(1, 0);
    FUN_0602a14c(2, 0);
    FUN_0602a14c(3, 0);

    FUN_0602a06e(0, 32);
    FUN_0602a06e(1, 32);
    FUN_0602a06e(2, 32);
    FUN_0602a06e(3, 32);

    *(u8 *)0x060C3568 = (u8)(*(u8 *)0x060C3568 | 0x80);
    *(u16 *)(0x060C3528 + 12) = (u16)(*(u16 *)(0x060C3528 + 12) & 0xFBFF);

    FUN_0602a024(0, 0);
    FUN_0602a024(1, 0);
    FUN_0602a024(2, 0);
    FUN_0602a024(3, 0);

    p = 0x060A1950;
    *(u8 *)(p + 0) = 0;
    *(u8 *)(p + 2) = 0;
    *(u8 *)(p + 1) = 0;
    *(u8 *)(p + 3) = 0;
    *(u8 *)(p + 4) = 0;
    *(u32 *)(p + 8) = 0x25E60000;
    *(u32 *)(p + 12) = 0x25E60000;

    p1 = 0x060A3260;
    p2 = p1 + 0x0A94;
    *(u8 *)(p1 + 0) = 0;
    *(u8 *)(p1 + 2) = 0;
    *(u8 *)(p1 + 1) = 0;
    *(u8 *)(p1 + 4) = 0;
    *(u32 *)(p1 + 8) = 0x25E60000;

    *(u8 *)(p2 + 0) = 0;
    *(u8 *)(p2 + 2) = 0;
    *(u8 *)(p2 + 1) = 0;
    *(u8 *)(p2 + 4) = 0;
    *(u32 *)(p2 + 8) = 0x25E60000;

    FUN_0602a450(0, p1);
    FUN_0602a450(1, p2);
    FUN_0602a450(0, p1);
    FUN_0602a450(1, p2);

    FUN_060af1fa();

    if (*(s16 *)0x060C54D8 == 0) {
        *(s16 *)0x060C54D8 = 1;
    }

    FUN_060aed60(0, 0, 0, 0, 0, 0, 0, 0);
    FUN_060aeb48();
    FUN_060aeb48();
}
