/* Translation unit tu_0601ae0c (0x0601AE0C..0x0601B160, 852 bytes) */
#include "sh2.h"

typedef struct {
    u8 pad00[0x0C];
    u16 rest;
    u16 max;
} CellInfo_0601ae0c;

extern void FUN_060afa6a(CellInfo_0601ae0c *info);
extern void FUN_060b0514(s32 a0, s32 a1, s32 a2, s32 a3, s32 tile, s16 *pos, s32 a6);

void FUN_0601afd6(s32 x, s32 y, u32 ch);
void FUN_0601b10c(u32 *arr, u32 value, u32 radix);

/* @func 0x0601AE0C DECOMPILED */
void FUN_0601ae0c(void)
{
    u32 digits[8];
    volatile u16 val;
    CellInfo_0601ae0c info;
    s32 y;

    y = 0xD0;
    FUN_0601afd6(16, y, 'D');
    FUN_0601afd6(24, y, 'S');
    FUN_0601afd6(32, y, 'P');
    FUN_0601afd6(40, y, 'S');
    FUN_0601afd6(48, y, 'P');
    FUN_0601afd6(56, y, '=');

    FUN_0601b10c(digits, *(u16 *)0x060A1444, 10);
    FUN_0601afd6(64, y, digits[4]);
    FUN_0601afd6(72, y, digits[3]);
    FUN_0601afd6(80, y, digits[2]);
    FUN_0601afd6(88, y, digits[1]);
    FUN_0601afd6(96, y, digits[0]);

    FUN_0601afd6(112, y, 'C');
    FUN_0601afd6(120, y, 'E');
    FUN_0601afd6(128, y, 'L');
    FUN_0601afd6(136, y, 'L');
    FUN_0601afd6(144, y, ':');
    FUN_0601afd6(152, y, 'M');
    FUN_0601afd6(160, y, 'A');
    FUN_0601afd6(168, y, 'X');
    FUN_0601afd6(176, y, '=');

    FUN_060afa6a(&info);
    val = info.max;
    FUN_0601b10c(digits, val, 10);
    FUN_0601afd6(0xB8, y, digits[4]);
    FUN_0601afd6(0xC0, y, digits[3]);
    FUN_0601afd6(0xC8, y, digits[2]);
    FUN_0601afd6(0xD0, y, digits[1]);
    FUN_0601afd6(0xD8, y, digits[0]);

    FUN_0601afd6(0xE0, y, '/');
    FUN_0601afd6(0xE8, y, 'R');
    FUN_0601afd6(0xF0, y, 'E');
    FUN_0601afd6(0xF8, y, 'S');
    FUN_0601afd6(0x100, y, 'T');
    FUN_0601afd6(0x108, y, '=');

    FUN_060afa6a(&info);
    val = info.rest;
    FUN_0601b10c(digits, val, 10);
    FUN_0601afd6(0x110, y, digits[4]);
    FUN_0601afd6(0x118, y, digits[3]);
    FUN_0601afd6(0x120, y, digits[2]);
    FUN_0601afd6(0x128, y, digits[1]);
    FUN_0601afd6(0x130, y, digits[0]);
}

/* @func 0x0601AFD6 DECOMPILED */
void FUN_0601afd6(s32 x, s32 y, u32 ch)
{
    s16 pos[2];
    s32 base;
    s32 tile;

    base = *(s16 *)0x0609AC38;
    if (ch <= 15) {
        tile = ch + base;
    } else {
        switch (ch) {
        case 'A': tile = base + 10; break;
        case 'B': tile = base + 11; break;
        case 'C': tile = base + 12; break;
        case 'D': tile = base + 13; break;
        case 'E': tile = base + 14; break;
        case 'P': tile = base + 16; break;
        case 'S': tile = base + 17; break;
        case '=': tile = base + 18; break;
        case ':': tile = base + 19; break;
        case 'M': tile = base + 20; break;
        case '.': tile = base + 21; break;
        case 'O': tile = base + 22; break;
        case 'L': tile = base + 23; break;
        case 'T': tile = base + 24; break;
        case 'I': tile = base + 25; break;
        case 'N': tile = base + 26; break;
        case 'G': tile = base + 27; break;
        case 'R': tile = base + 28; break;
        case 'X': tile = base + 29; break;
        case '/': tile = base + 30; break;
        default:
            for (;;) {
            }
        }
    }

    pos[0] = (s16)x;
    pos[1] = (s16)y;
    FUN_060b0514(0x03C1, 0, 0x80, 0xFFFF, tile, pos, 0xFFFF);
}

/* @func 0x0601B10C DECOMPILED */
void FUN_0601b10c(u32 *arr, u32 value, u32 radix)
{
    s32 i;

    arr[7] = 0;
    arr[6] = 0;
    arr[5] = 0;
    arr[4] = 0;
    arr[3] = 0;
    arr[2] = 0;
    arr[1] = 0;
    arr[0] = 0;

    i = 0;
    do {
        arr[i++] = value % radix;
        value /= radix;
    } while (value > 0);
}
