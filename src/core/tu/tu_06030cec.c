/* Translation unit tu_06030cec (0x06030CEC..0x06030DD4, 232 bytes) */
#include "sh2.h"

typedef struct {
    s16 x;
    s16 y;
} Pos30d8a;

extern void FUN_06030dd4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void FUN_060b0514(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, Pos30d8a *pos, s32 a7);

void FUN_06030d8a(s16 x, s16 y, s16 tile);

/* @func 0x06030CEC DECOMPILED */
void FUN_06030cec(s16 a, s16 b)
{
    s16 i;
    s16 n;

    if (a > 0) {
        FUN_06030dd4(0, 0, 5, -2, a, 12);
    }
    n = b / 4;
    for (i = 0; i < n; i++) {
        FUN_06030d8a((i * 32) / 2, 0, 14);
    }
    for (i = n * 4; i < b; i++) {
        FUN_06030d8a((i * 8) / 2, 0, 13);
    }
}

/* @func 0x06030D8A DECOMPILED */
void FUN_06030d8a(s16 x, s16 y, s16 tile)
{
    Pos30d8a pos;

    pos.x = x;
    pos.y = y;
    FUN_060b0514(0x03BF, 0, 0x0080, 0xFFFF,
                 tile + *(s16 *)0x060A48EC, &pos, 0xFFFF);
}
