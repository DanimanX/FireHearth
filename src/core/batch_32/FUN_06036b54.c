/* ROM 0x06036B54 */
// @func 0x06036B54 DECOMPILED
#include "sh2.h"

extern void FUN_06006664(u32 a, u32 b, u32 c, u32 d);

#define G_06036C1C (*(u16 *)0x06036C1C)
#define G_06036C1E (*(u16 *)0x06036C1E)
#define G_06036C20 (*(u16 *)0x06036C20)
#define G_06036C2C (*(u32 *)0x06036C2C)
#define G_06036C30 (*(u32 *)0x06036C30)
#define G_06036C34 (*(u32 *)0x06036C34)
#define G_06036C38 (*(u32 *)0x06036C38)
#define G_06036C3C (*(u32 *)0x06036C3C)
#define G_06036C40 (*(u32 *)0x06036C40)
#define G_06036C44 (*(u32 *)0x06036C44)

void FUN_06036b54(u32 *param4, u32 param5, u32 param6, u32 param7)
{
    u32 saved_r14;
    u32 saved_r13;
    u32 saved_pr;
    u32 local_r4;
    u32 local_r5;
    u32 local_r7;
    u32 local_r0;
    u32 local_r2;
    u32 local_r3;
    u32 local_r6;
    u32 local_r1;
    u32 local_r14;
    u32 local_r13;
    u16 loop_count;

    saved_r14 = param6;
    local_r14 = param6;

    if (G_06036C1C == local_r14) {
        local_r4 = G_06036C2C;
        FUN_06006664(0, (u32)param4, param5, param7);
        local_r14 = G_06036C34 & local_r14;
    } else {
        local_r0 = param7 & 3;
        if (local_r0 == 0) {
            local_r4 = G_06036C38;
        } else if (local_r0 == 1) {
            local_r4 = G_06036C3C;
        } else if (local_r0 == 2) {
            local_r4 = G_06036C40;
        } else if (local_r0 == 3) {
            local_r4 = G_06036C44;
        } else {
            goto store_dest;
        }
        goto store_dest;
    }

store_dest:
    local_r14 = (local_r14 << 8) << 2;
    local_r14 = local_r14 << 1;
    local_r7 = param7;
    local_r7 = local_r7 >> 1;
    local_r7 = local_r7 >> 1;
    local_r7 = local_r7 >> 1;
    local_r7 = local_r7 >> 1;
    local_r7 = local_r7 >> 1;
    local_r5 = (u32)param4;
    local_r2 = *(u32 *)(local_r5 + 32);
    local_r2 = (local_r2 + 16) >> 1;
    local_r2 = (s16)local_r2;
    local_r2 = local_r2 << 1;
    local_r5 = local_r5 + local_r2;
    local_r6 = G_06036C20;

    if (local_r0 & 16) {
        local_r7 = local_r7 + local_r14;
        local_r13 = 64;
        local_r14 = 64;
        do {
            local_r6 = local_r14 - 2;
            do {
                local_r3 = *(u16 *)local_r5;
                local_r5 += 2;
                local_r3 = local_r3 + local_r7;
                *(u32 *)local_r4 = local_r3;
                local_r4 += 4;
                local_r3 = *(u16 *)local_r5;
                local_r5 += 2;
                local_r3 = local_r3 + local_r7;
                *(u32 *)local_r4 = local_r3;
                local_r4 += 4;
                local_r6 = local_r6 - 1;
            } while ((s32)local_r6 >= 0);
            local_r13 = local_r13 - 1;
        } while ((s32)local_r13 != 0);
    } else {
        do {
            local_r3 = *(u16 *)local_r5;
            local_r5 += 2;
            local_r3 = local_r3 + local_r7;
            *(u32 *)local_r4 = local_r3;
            local_r4 += 4;
            local_r6 = local_r6 - 1;
        } while ((s32)local_r6 >= 0);
    }
}
