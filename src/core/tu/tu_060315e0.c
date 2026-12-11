/* Translation unit tu_060315e0 (0x060315E0..0x060316F0, 272 bytes) */
#include "sh2.h"

extern void FUN_06056368(void);

#define CALL_06056368 ((void (*)(u8 *, void *))(void *)FUN_06056368)

/* ROM 0x060315E0 */
// @func 0x060315E0 DECOMPILED
s32 FUN_060315e0(s32 a, s32 b)
{
    switch (a) {
    case 3:  return -3;
    case 1:  return -1;
    case 2:  return -2;
    case 6:  return -4;
    case 5:  return -5;
    case 8:  return -6;
    case 7:  return -10;
    }

    switch (b) {
    case 1:  return -7;
    case 2:  return -8;
    case 3:  return -9;
    case 5:  return -10;
    case 4:  return -11;
    }

    return b;
}

/* ROM 0x06031654 */
// @func 0x06031654 DECOMPILED
u8 *FUN_06031654(u16 value)
{
    u8 *rec = (u8 *)0x060A49F0;
    s32 v;

    *(u16 *)0x06074430 = 0x0122;
    ((u32 *)0x060A6CE8)[(*(u8 *)0x0607AF8C)++] = 0x00020122u;

    CALL_06056368(rec, (void *)0x060A8AB8);

    v = (s32)value;
    if (v > 99) {
        rec[8] = (u8)((v / 100) + '0');
    }
    rec[9] = (u8)(((v % 100) / 10) + '0');
    rec[10] = (u8)((v % 10) + '0');

    return rec;
}
