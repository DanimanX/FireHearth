/* ROM 0x060341B8 */
// @func 0x060341B8 DECOMPILED
#include "sh2.h"

#define G_06074430 (*(s16 *)0x06074430)
#define G_060A6CE8 ((u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A49C0 (*(s16 *)0x060A49C0)
#define G_060A49EC (*(s16 *)0x060A49EC)

typedef struct {
    s16 x;
    s16 y;
} Pos_060341b8;

extern void FUN_060afb14(s32);
extern void FUN_060b0514(s32, s32, s32, u32, s32, Pos_060341b8 *, u32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

void FUN_060341b8(void)
{
    Pos_060341b8 pos;

    G_06074430 = 1494;
    G_060A6CE8[G_0607AF8C++] = 0x000205D6;
    G_060A6CE8[G_0607AF8C++] = 0x000205D7;
    FUN_060afb14(0);

    pos.x = 0;
    pos.y = 0;
    FUN_060b0514(959, 0, 160, 0x0000FFFF, 0, &pos, 0x0000FFFF);

    pos.x = 128;
    pos.y = 80;
    FUN_060b0514(959, 0, 160, 0x0000FFFF, G_060A49C0 + 35, &pos, 0x0000FFFF);

    pos.x = 80;
    pos.y = 112;
    FUN_060b0514(959, 0, 160, 0x0000FFFF, G_060A49EC + G_060A49C0, &pos, 0x0000FFFF);

    FUN_060afbd8();
    FUN_060aeb48();

    G_06074430 = 1514;
    G_060A6CE8[G_0607AF8C++] = 0x000205EA;
}
