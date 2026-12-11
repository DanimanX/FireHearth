/* Translation unit tu_060333d8 (0x060333D8..0x06033574, 412 bytes) */
#include "sh2.h"

#define G_06074430 (*(s16 *)0x06074430)
#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A6CE8 ((u32 *)0x060A6CE8)

typedef struct {
    s16 x;
    s16 y;
} Pos_06033488;

#define CALL_060acce8 ((void (*)(s32, s32))0x060acce8)
#define CALL_060ac868 ((void (*)(s32))0x060ac868)
#define CALL_060aca88 ((void (*)(s32, s32, s32))0x060aca88)
#define CALL_060acbcc ((void (*)(s32, s32, s32))0x060acbcc)
extern void FUN_060afb14(s32 a);
extern void FUN_060b0514(s32 a, s32 b, s32 c, u32 d, s32 e, Pos_06033488 *f, u32 g);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

/* ROM 0x060333D8 */
// @func 0x060333D8 DECOMPILED
void FUN_060333d8(void)
{
    G_06074430 = 1019;
    G_060A6CE8[G_0607AF8C++] = 0x000203FB;
    G_060A6CE8[G_0607AF8C++] = 0x000203FC;
    CALL_060acce8(0x0000FF00, 7);
    G_060A6CE8[G_0607AF8C++] = 0x000203FF;
    CALL_060ac868(0);
    G_060A6CE8[G_0607AF8C++] = 0x00020401;
    CALL_060aca88(3, 0, 0);
    G_060A6CE8[G_0607AF8C++] = 0x00020403;
    CALL_060acbcc(256, 1024, 0);
    G_060A6CE8[G_0607AF8C++] = 0x00020405;
    G_06074430 = 1030;
    G_060A6CE8[G_0607AF8C++] = 0x00020406;
}

/* ROM 0x06033488 */
// @func 0x06033488 DECOMPILED
void FUN_06033488(u32 flag)
{
    Pos_06033488 pos;

    G_06074430 = 1040;
    G_060A6CE8[G_0607AF8C++] = 0x00020410;
    FUN_060afb14(0);
    if (flag == 0) {
        pos.x = 100;
        pos.y = 92;
    } else {
        pos.x = 0;
        pos.y = 0;
    }
    FUN_060b0514(959, 0, 160, 0x0000FFFF, 0, &pos, 0x0000FFFF);
    FUN_060afbd8();
    FUN_060aeb48();
    G_06074430 = 1052;
    G_060A6CE8[G_0607AF8C++] = 0x0002041C;
}
