/* ROM 0x060BACF2 */
// @func 0x060BACF2 DECOMPILED
#include "sh2.h"

extern u32 FUN_060badf0(u32 *ctx);
extern u32 FUN_060bae68(u32 *ctx);
extern u32 FUN_060bb144(u32 *ctx);
extern u32 FUN_060bb196(u32 *ctx);
extern u32 FUN_060bb278(u32 *ctx);
extern u32 FUN_060bb378(u32 *ctx);
extern u32 FUN_060baacc(u32 *ctx, u32 *arg5, u32 arg6);

#define POOL_060BADEC (*(u32 *)0x060BADEC)

void FUN_060bacf2(u32 *ctx, u32 *result_out)
{
    u32 *ctx_base;
    u32 zero;
    u32 result;
    u32 state;
    u32 field48;
    u32 field52;
    u32 field12;
    u32 field16;
    u32 field28;
    u32 field32;
    u32 field8;
    u32 temp;

    ctx_base = ctx + 27;
    zero = 0;
    result = zero;
    field48 = *(u32 *)((u8 *)ctx_base + 108);
    if ((s32)field48 > (s32)zero) {
        result = zero;
        goto store_result;
    }
    field52 = *(u32 *)((u8 *)ctx_base + 120);
    if (field52 != 0) {
        field52 = *(u32 *)((u8 *)ctx_base + 124);
        goto dispatch;
    }
    field52 = *(u32 *)((u8 *)ctx_base + 124);

dispatch:
    if (field52 == 0) {
        result = FUN_060badf0(ctx);
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        if (field12 == 0) {
            goto store_result;
        }
        state = 1;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bae68(ctx_base);
        field16 = *(u32 *)((u8 *)ctx_base + 28);
        if (field16 == 0) {
            goto store_result;
        }
        state = 2;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bb144(ctx_base);
        if (result == 0) {
            goto store_result;
        }
        state = 3;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bb196(ctx);
        if (result == 0) {
            goto store_result;
        }
        state = 4;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bb278(ctx_base);
        if ((s32)result < 0) {
            goto store_result;
        }
        result = 1;
        state = 5;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        field32 = *(u32 *)((u8 *)ctx_base + 44);
        field8 = *(u32 *)((u8 *)field12 + 8);
        if (field8 != field32) {
            field12 = *(u32 *)((u8 *)ctx_base + 24);
            temp = POOL_060BADEC;
            ((u32 (*)(u32 *, u32, u32))temp)(ctx, field12, (u32)-1);
            field12 = *(u32 *)((u8 *)ctx_base + 24);
            field12 = *(u32 *)field12;
            field28 = *(u32 *)((u8 *)ctx_base + 40);
            field28 = field28 + field12;
            *(u32 *)((u8 *)ctx_base + 40) = field28;
            *(u32 *)((u8 *)ctx_base + 24) = zero;
        }
        field16 = *(u32 *)((u8 *)ctx_base + 28);
        result = FUN_060bb378(ctx_base);
        *(u32 *)((u8 *)ctx_base + 28) = zero;
        field28 = *(u32 *)((u8 *)ctx_base + 40);
        temp = *(u32 *)((u8 *)ctx_base + 96);
        if ((s32)field28 >= (s32)temp) {
            state = 6;
            *(u32 *)((u8 *)ctx_base + 124) = state;
        } else {
            *(u32 *)((u8 *)ctx_base + 124) = zero;
        }
        goto store_result;
    }
    if (field52 == 1) {
        goto case_1;
    }
    if (field52 == 2) {
        goto case_2;
    }
    if (field52 == 3) {
        goto case_3;
    }
    if (field52 == 4) {
        goto case_4;
    }
    if (field52 == 5) {
        goto case_5;
    }

case_1:
    state = 1;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bae68(ctx_base);
    field16 = *(u32 *)((u8 *)ctx_base + 28);
    if (field16 == 0) {
        goto store_result;
    }
    goto case_2;

case_2:
    state = 2;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bb144(ctx_base);
    if (result == 0) {
        goto store_result;
    }
    goto case_3;

case_3:
    state = 3;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bb196(ctx);
    if (result == 0) {
        goto store_result;
    }
    goto case_4;

case_4:
    state = 4;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bb278(ctx_base);
    if ((s32)result < 0) {
        goto store_result;
    }
    goto case_5;

case_5:
    result = 1;
    state = 5;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    field12 = *(u32 *)((u8 *)ctx_base + 24);
    field32 = *(u32 *)((u8 *)ctx_base + 44);
    field8 = *(u32 *)((u8 *)field12 + 8);
    if (field8 != field32) {
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        temp = POOL_060BADEC;
        ((u32 (*)(u32 *, u32, u32))temp)(ctx, field12, (u32)-1);
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        field12 = *(u32 *)field12;
        field28 = *(u32 *)((u8 *)ctx_base + 40);
        field28 = field28 + field12;
        *(u32 *)((u8 *)ctx_base + 40) = field28;
        *(u32 *)((u8 *)ctx_base + 24) = zero;
    }
    field16 = *(u32 *)((u8 *)ctx_base + 28);
    result = FUN_060bb378(ctx_base);
    *(u32 *)((u8 *)ctx_base + 28) = zero;
    field28 = *(u32 *)((u8 *)ctx_base + 40);
    temp = *(u32 *)((u8 *)ctx_base + 96);
    if ((s32)field28 >= (s32)temp) {
        state = 6;
        *(u32 *)((u8 *)ctx_base + 124) = state;
    } else {
        *(u32 *)((u8 *)ctx_base + 124) = zero;
    }

store_result:
    *result_out = result;
}
