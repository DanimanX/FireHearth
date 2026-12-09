/* ROM 0x0600B7C0 */
// @func 0x0600B7C0 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600c05c(u32 *p);
extern u32 FUN_0600b500(u32 *p, u32 b, u32 c, u32 d);
extern u32 FUN_0600ad84(u32 a);
extern u32 FUN_0600ada4(u32 a);
extern u32 FUN_0600be9c(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060b0514(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#define G_0600B816 (*(u16 *)0x0600B816)
#define G_0600B956 (*(u16 *)0x0600B956)
#define G_0600B95C (*(u32 *)0x0600B95C)
#define G_0600B960 (*(u32 *)0x0600B960)
#define G_060A1444 (*(u16 *)0x060A1444)

void FUN_0600b7c0(u32 *p, u32 b, u32 c, u32 d)
{
    u32 local0;
    u32 local2;
    u32 local4;
    u32 local6;
    u32 local8;
    u32 local10;
    u32 local12;
    u32 local14;
    u32 local16;
    u32 local18;
    u32 local20;
    u32 local22;
    u32 result;
    u32 val1;
    u32 val2;
    u32 flag1;
    u32 flag2;
    u32 diff1;
    u32 diff2;
    u32 base;
    u32 offset;
    u32 check;

    local0 = d;
    local2 = c;
    local4 = b;

    local6 = FUN_0600c05c(&local0);
    local8 = local6;
    local10 = local4;

    FUN_0600b500(&local8, local2, local0, local10);

    local12 = local8;
    val1 = FUN_0600ad84(local12);
    val2 = FUN_0600ada4(local12);

    flag1 = (p[G_0600B816] & 1) != 0;
    flag2 = (p[G_0600B956] & 2) != 0;

    if (flag1)
        diff1 = local4 - val1;
    else
        diff1 = local4 - val1;

    if (flag2)
        diff2 = local2 - val2;
    else
        diff2 = local2 - val2;

    base = diff2;
    offset = diff1;

    result = FUN_0600be9c(base, offset, val1, val2);

    if (result)
    {
        check = p[110] & 4;
        if (!check)
        {
            FUN_060b0514(val1, val2, local12, result, base, base + val2, offset);
            G_060A1444 = G_060A1444 + 1;
        }
    }
}
