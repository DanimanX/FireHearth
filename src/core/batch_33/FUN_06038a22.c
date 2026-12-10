/* ROM 0x06038A22 */
// @func 0x06038A22 DECOMPILED
#include "sh2.h"

#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A13D0 (*(u16 *)0x060A13D0)
#define G_060A4CC4 (*(u16 *)0x060A4CC4)
#define G_060A4932 (*(u16 *)0x060A4932)
#define G_060A4931 (*(u8  *)0x060A4931)
#define G_060A4930 (*(u8  *)0x060A4930)
#define G_060A4CC6 (*(u16 *)0x060A4CC6)

extern u32 FUN_0601dbae(u32 arg0);

void FUN_06038a22(void)
{
    u32 accumulator_zero = 0;
    u16 *ptr_a13d2 = (u16 *)0x060A13D2;
    u16 *ptr_a13d0 = (u16 *)0x060A13D0;
    u16 *ptr_a4cc4;
    u16 *ptr_a4932;
    u8  *ptr_a4931;
    u8  *ptr_a4930;
    u16 *ptr_a4cc6;
    u32 masked_a13d2;
    u32 masked_a13d0;
    u32 result_a4cc4;
    u32 result_a4932;
    u32 result_a4930;
    u32 result_a4cc6;
    u32 local_r4;
    u32 local_r5;
    u32 local_r6;
    u32 local_r14;
    u32 local_r13;
    u32 local_r12;
    u32 local_r11;
    u32 local_r10;
    u32 local_r9;
    u32 local_r8;
    u32 local_r7;
    u32 local_r3;
    u32 local_r2;
    u32 local_r1;
    u32 local_r0;
    u32 call_result;

    masked_a13d2 = G_060A13D2 & 127;
    masked_a13d0 = G_060A13D0 & 127;
    local_r5 = masked_a13d2;
    local_r6 = masked_a13d0;

    if ((masked_a13d2 & 0xFFFF) == 0) {
        ptr_a4cc4 = (u16 *)0x060A4CC4;
        *ptr_a4cc4 = 0;
        goto label_aaa;
    }

    local_r4 = 0;

    if ((masked_a13d0 & 0xFFFF) == 0) {
        goto label_aaa;
    }

    local_r3 = 30;
    ptr_a4cc4 = (u16 *)0x060A4CC4;
    result_a4cc4 = *ptr_a4cc4 + 1;
    *ptr_a4cc4 = result_a4cc4;

    if ((result_a4cc4 & 0xFFFF) < local_r3) {
        goto label_aaa;
    }

    local_r2 = 24;
    ptr_a4cc4 = (u16 *)0x060A4CC4;
    *ptr_a4cc4 = 24;

label_aaa:
    local_r14 = local_r5 & 0xFFFF;
    ptr_a4932 = (u16 *)0x060A4932;
    local_r3 = 64;

    if ((local_r14 & local_r3) != 0) {
        local_r6 = 8;
    } else {
        local_r2 = 32;
        if ((local_r14 & local_r2) == 0) {
            local_r6 = 8;
        }
        *ptr_a4932 = local_r6;
    }

    local_r3 = 16;
    if ((local_r14 & local_r3) != 0) {
        local_r5 = 1;
    } else {
        ptr_a4931 = (u8 *)0x060A4931;
        ptr_a4930 = (u8 *)0x060A4930;
        *ptr_a4930 = *ptr_a4931;
        *ptr_a4932 = local_r6;
    }

    local_r3 = local_r14;
    if ((local_r5 & local_r3) != 0) {
        local_r4 = local_r5;
    }

    local_r5 = 2;
    local_r3 = local_r14;
    if ((local_r5 & local_r3) != 0) {
        local_r4 = local_r5;
    }

    if ((local_r14 & local_r6) != 0) {
        local_r5 = 4;
        local_r4 = 3;
    }

    local_r3 = local_r14;
    if ((local_r5 & local_r3) != 0) {
        local_r4 = local_r5;
    }

    local_r0 = local_r4 & 0xFFFF;
    ptr_a4cc6 = (u16 *)0x060A4CC6;

    local_r12 = 1;
    local_r13 = 0x0601DBAE;
    local_r11 = 3;
    local_r10 = 10;
    local_r9 = 5;
    local_r8 = 9;

    ptr_a4930 = (u8 *)0x060A4930;
    result_a4930 = *ptr_a4930;
    *ptr_a4cc6 = result_a4930;

    if ((result_a4930 & 0xFF) == 0) {
        goto label_df8;
    }

    if ((local_r0 & 0xFFFF) == 0) {
        local_r11 = 0x6CF66DF6;
        local_r0 = local_r5;
        local_r1 = 11;

        if ((local_r0 & 0xFFFF) < local_r1) {
            local_r0 = local_r0 << 1;
            local_r1 = local_r0;
            local_r0 = (u32)((*(u16 *)(0x06038B70 + local_r1)) & 0xFFFF);
            if ((local_r0 & 1) == 0) {
                goto case_1_0;
            }
            goto case_1_1;
        }
        goto case_1_default;

    case_1_0:
        call_result = FUN_0601dbae(0x06038B8A);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        local_r2 = 2;
        *ptr_a4930 = local_r2;
        goto label_df8;

    case_1_1:
        call_result = FUN_0601dbae(0x06038B9E);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        local_r3 = 4;
        *ptr_a4930 = local_r3;
        goto label_df8;

    case_1_default:
        call_result = FUN_0601dbae(0x06038BB2);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        local_r2 = 6;
        *ptr_a4930 = local_r2;
        goto label_df8;
    }

    if ((local_r0 & 0xFFFF) == 1) {
        goto case_2_0;
    }

    if ((local_r0 & 0xFFFF) == 2) {
        local_r11 = 0x6CF66DF6;
        local_r0 = local_r5;
        local_r1 = 11;

        if ((local_r0 & 0xFFFF) < local_r1) {
            local_r0 = local_r0 << 1;
            local_r1 = local_r0;
            local_r0 = (u32)((*(u16 *)(0x06038BFC + local_r1)) & 0xFFFF);
            if ((local_r0 & 1) == 0) {
                goto case_2_0;
            }
            goto case_2_1;
        }
        goto case_2_default;

    case_2_0:
        call_result = FUN_0601dbae(0x06038C16);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        *ptr_a4930 = local_r8;
        goto label_df8;

    case_2_1:
        call_result = FUN_0601dbae(0x06038C28);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        *ptr_a4930 = local_r12;
        goto label_df8;

    case_2_default:
        call_result = FUN_0601dbae(0x06038C3A);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        *ptr_a4930 = local_r10;
        goto label_df8;
    }

    if ((local_r0 & 0xFFFF) == 3) {
        goto case_3_0;
    }

    if ((local_r0 & 0xFFFF) == 4) {
        local_r11 = 0x6CF66DF6;
        local_r0 = local_r5;
        local_r1 = 11;

        if ((local_r0 & 0xFFFF) < local_r1) {
            local_r0 = local_r0 << 1;
            local_r1 = local_r0;
            local_r0 = (u32)((*(u16 *)(0x06038C98 + local_r1)) & 0xFFFF);
            if ((local_r0 & 1) == 0) {
                goto case_3_0;
            }
            goto case_3_1;
        }
        goto case_3_default;

    case_3_0:
        call_result = FUN_0601dbae(0x06038CB2);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        local_r2 = 0;
        *ptr_a4930 = local_r2;
        goto label_df8;

    case_3_1:
        call_result = FUN_0601dbae(0x06038CC6);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        local_r3 = 2;
        *ptr_a4930 = local_r3;
        goto label_df8;

    case_3_default:
        call_result = FUN_0601dbae(0x06038CDA);
        if ((call_result & 0xFFFF) != 1) {
            goto label_df8;
        }
        *ptr_a4930 = local_r11;
        goto label_df8;
    }

    goto label_df8;

label_df8:
    return;
}
