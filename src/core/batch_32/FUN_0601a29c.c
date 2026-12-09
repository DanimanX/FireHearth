/* ROM 0x0601A29C */
// @func 0x0601A29C DECOMPILED
#include "sh2.h"

#define G_060A48C1 (*(u8 *)0x060A48C1)
#define G_060A1453 (*(u8 *)0x060A1453)

extern void FUN_060b03a4(void);

void FUN_0601a29c(void)
{
    u16 local_buf[6];
    u16 param_a;
    u16 param_b;
    u16 param_c;
    u16 param_d;
    u16 param_e;
    u16 param_f;

    param_a = *(u16 *)0x0601A344;
    param_b = *(u16 *)0x0601A346;
    param_c = *(u16 *)0x0601A348;
    param_d = *(u16 *)0x0601A34A;
    param_e = *(u16 *)0x0601A34C;
    param_f = *(u16 *)0x0601A34E;

    if (G_060A48C1) {
        local_buf[0] = param_a;
        local_buf[1] = 10;
        local_buf[2] = local_buf[0] + 8;
        local_buf[3] = local_buf[1] + 8;
        local_buf[4] = local_buf[0];
        local_buf[5] = local_buf[1] + 8;
        FUN_060b03a4();
    }

    if (G_060A1453) {
        local_buf[0] = param_e;
        local_buf[1] = 10;
        local_buf[2] = local_buf[0] + 8;
        local_buf[3] = local_buf[1] + 8;
        local_buf[4] = local_buf[0];
        local_buf[5] = local_buf[1] + 8;
        FUN_060b03a4();
    }
}
