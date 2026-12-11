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

typedef struct {
    u16 pad0[4];
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
} Vdp2State0;

typedef struct {
    u16 pad0[17];
    u16 f22;
    u16 f24;
    u16 f26;
} Vdp2State1;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2a;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3c;
} Vdp2State2;

typedef struct {
    u16 pad0[6];
    u16 f0c;
} Vdp2RegBlock;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 pad5[3];
    u32 f08;
    u32 f0c;
} Vdp2ScrollState0;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 pad5[3];
    u32 f08;
    u8 padc[0x0A94 - 12];
} Vdp2ScrollState1;

/* Resets VDP2 scroll/background state blocks at 0x060C2654, 0x060C262C,
 * 0x060C269C, 0x060A1950, and 0x060A3260, resets all four scroll layers,
 * clears window/effect registers, and syncs VDP state. */
void FUN_06026688(void)
{
    Vdp2State0 *s0 = (Vdp2State0 *)0x060C2654;
    Vdp2State1 *s1 = (Vdp2State1 *)0x060C262C;
    Vdp2State2 *s2 = (Vdp2State2 *)0x060C269C;
    Vdp2RegBlock *reg = (Vdp2RegBlock *)0x060C3528;
    Vdp2ScrollState0 *sc0 = (Vdp2ScrollState0 *)0x060A1950;
    Vdp2ScrollState1 *arr = (Vdp2ScrollState1 *)0x060A3260;
    Vdp2ScrollState1 *p1;
    Vdp2ScrollState1 *p2;

    s0->f08 = 0;
    s0->f0a = 0;
    s0->f0c = 0;
    s0->f0e = 0;
    s0->f10 = 0;
    s0->f12 = 0;

    s1->f22 = 0;
    s1->f24 = 0;
    s1->f26 = 0;

    s2->f00 = 0;
    s2->f04 = 0;
    s2->f08 = 0x00010000;
    s2->f0c = 0x00010000;
    s2->f10 = 0;
    s2->f14 = 0;
    s2->f18 = 0x00010000;
    s2->f1c = 0x00010000;
    s2->f20 = 0;
    s2->f22 = 0;
    s2->f24 = 0;
    s2->f26 = 0;
    s2->f28 = 0;
    s2->f2a = 0;
    s2->f2c = 0;
    s2->f30 = 0;
    s2->f34 = 0;
    s2->f38 = 0;
    s2->f3c = 0;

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
    reg->f0c = (u16)(reg->f0c & 0xFBFF);

    FUN_0602a024(0, 0);
    FUN_0602a024(1, 0);
    FUN_0602a024(2, 0);
    FUN_0602a024(3, 0);

    sc0->f00 = 0;
    sc0->f02 = 0;
    sc0->f01 = 0;
    sc0->f03 = 0;
    sc0->f04 = 0;
    sc0->f08 = 0x25E60000;
    sc0->f0c = 0x25E60000;

    p1 = &arr[0];
    p2 = &arr[1];
    p1->f00 = 0;
    p1->f02 = 0;
    p1->f01 = 0;
    p1->f04 = 0;
    p1->f08 = 0x25E60000;

    p2->f00 = 0;
    p2->f02 = 0;
    p2->f01 = 0;
    p2->f04 = 0;
    p2->f08 = 0x25E60000;

    FUN_0602a450(0, (u32)p1);
    FUN_0602a450(1, (u32)p2);
    FUN_0602a450(0, (u32)p1);
    FUN_0602a450(1, (u32)p2);

    FUN_060af1fa();

    if (*(s16 *)0x060C54D8 == 0) {
        *(s16 *)0x060C54D8 = 1;
    }

    FUN_060aed60(0, 0, 0, 0, 0, 0, 0, 0);
    FUN_060aeb48();
    FUN_060aeb48();
}
