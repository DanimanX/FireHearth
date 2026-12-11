/* Translation unit tu_060bd498 (0x060BD498..0x060BD840) */
#include "sh2.h"

extern u32 FUN_060b2200(u32 a, u32 b);
extern u32 FUN_060b223c(u32 val);
extern u32 FUN_060b2284(u32 *pBuf, u32 *pSize, u32 *pOut);
extern u32 FUN_060bc840(u32 *p);
extern u32 FUN_060bd8ba(void);
extern u32 FUN_060be400(u32 *src, u32 *dst, u32 count, u32 param4, u32 param5, u32 param6);

u32 FUN_060bd810(u16 arg);

#define HIGH_WORK_RAM (*(u32 *)0x060C47F8)

#define STAGE1_STATE (*(u32 *)(HIGH_WORK_RAM + 0x6003))
#define STAGE1_PARAM (*(u16 *)(HIGH_WORK_RAM + 0x6005))
#define STAGE1_OUT   (*(u32 *)(HIGH_WORK_RAM + 0x600B))

#define STAGE2_STATE (*(u32 *)(HIGH_WORK_RAM + 0x6003))
#define STAGE2_PARAM (*(u16 *)(HIGH_WORK_RAM + 0x6002))
#define STAGE2_LIMIT (*(u16 *)(HIGH_WORK_RAM + 0xFFFF))

#define STAGE3_STATE (*(u32 *)(HIGH_WORK_RAM + 0x6003))
#define STAGE3_PARAM (*(u16 *)(HIGH_WORK_RAM + 0x6003))

#define STAGE4_STATE (*(u32 *)(HIGH_WORK_RAM + 0x6003))
#define STAGE4_PARAM (*(u16 *)(HIGH_WORK_RAM + 0x6003))
#define STAGE4_LIMIT (*(u16 *)(HIGH_WORK_RAM + 0xFFFF))

#define G_060BD778 (*(u16 *)0x060BD778)
#define G_060BD77A (*(u16 *)0x060BD77A)
#define G_060BD836 (*(u16 *)0x060BD836)
#define G_060BD838 (*(u16 *)0x060BD838)
#define G_060BD83A (*(u16 *)0x060BD83A)

/* @func 0x060BD498 DECOMPILED */
s32 FUN_060bd498(u32 *pArg)
{
    u32 *pLocalBase;
    u32 *pLocal4;
    u32 *pLocal8;
    u32 *pStage1Out;
    u32 *pStage1Size;
    s32 result;
    u32 allocResult;
    u32 stage1Param;
    u32 stage2Limit;
    u32 stage3Result;
    u32 stage3Byte;
    u32 stage4Result;

    pLocalBase = pArg;
    pLocal4 = pArg + 1;
    pLocal8 = pArg + 2;
    pStage1Out = &pArg[3];
    pStage1Size = &pArg[4];

    result = 0;

    /* Stage 1: if state == 1, allocate buffer */
    if (STAGE1_STATE == 1) {
        allocResult = FUN_060b2284(pLocalBase, pLocal4, pLocal8);
        if (allocResult == 0) {
            STAGE1_STATE = result;
            *(u32 *)STAGE1_OUT = (u32)-1;
            return -11;
        }
        /* Validate allocation against stage1Param */
        stage1Param = STAGE1_PARAM;
        if (stage1Param != 0 && stage1Param != 1) {
            if ((s32)stage1Param <= (s32)pLocalBase[0] &&
                (s32)stage1Param > (s32)(pLocalBase[0] + pLocal4[0])) {
                STAGE1_STATE = 3;
                goto stage2_check;
            }
        }
        /* Call validator with stage1Param */
        allocResult = FUN_060b223c(stage1Param);
        if (allocResult != 0) {
            STAGE1_STATE = result;
            *(u32 *)STAGE1_OUT = (u32)-1;
            return -11;
        }
        pStage1Out[0] = pStage1Out[0] + 1;
        STAGE2_STATE = 2;
    }

stage2_check:
    /* Stage 2: if state == 2, validate and allocate */
    if (STAGE2_STATE == 2) {
        allocResult = FUN_060bd810(STAGE2_PARAM);
        if (allocResult != 0) {
            allocResult = FUN_060b2284(pLocalBase, pLocal4, pLocal8);
            if (allocResult != 0) {
                STAGE2_STATE = result;
                *(u32 *)STAGE1_OUT = (u32)-1;
                return -11;
            }
            stage2Limit = STAGE2_LIMIT;
            if ((s32)stage2Limit >= (s32)pLocalBase[0] ||
                (s32)stage2Limit > (s32)(pLocalBase[0] + pLocal4[0])) {
                STAGE2_STATE = 3;
            }
        }
    }

    /* Stage 3: if state == 3, validate and process */
    if (STAGE3_STATE == 3) {
        stage3Result = FUN_060bc840(pLocalBase + 3);
        stage3Result = stage3Result & 0xFFFF;
        if (stage3Result & 0x20) {
            return -13;
        }
        stage3Byte = ((u8 *)pLocalBase)[12];
        stage3Byte = stage3Byte & 0xF;
        if (stage3Byte == 7) {
            return -14;
        }
        stage4Result = FUN_060b2200(STAGE3_PARAM, STAGE3_PARAM + 2);
        if (stage4Result != 0) {
            return 1;
        }
        FUN_060bd8ba();
        pStage1Out[0] = pStage1Out[0] + 1;
        STAGE4_STATE = 4;
    }

    /* Stage 4: if state == 4, validate and allocate */
    if (STAGE4_STATE == 4) {
        allocResult = FUN_060bd810(STAGE4_PARAM);
        if (allocResult != 0) {
            STAGE4_STATE = result;
            allocResult = FUN_060b2284(pLocalBase, pLocal4, pLocal8);
            if (allocResult != 0) {
                STAGE4_STATE = result;
                *(u32 *)STAGE1_OUT = (u32)-1;
                return -11;
            }
            STAGE4_STATE = 3;
        }
    }

    return result;
}

/* @func 0x060BD676 DECOMPILED */
/* Processes work RAM entries, calling FUN_060be400 for valid entries
   and copying data for others. */
void FUN_060bd676(u32 *p_output, u32 *p_arg1, u32 *p_arg2, u32 *p_arg3, u8 byte_val)
{
    u32 *work_base;
    u32 *entry;
    s32 entry_index;
    s32 entry_count;
    s32 copy_index;
    s32 default_val;
    s32 result;
    u32 *process_fn;
    s32 offset;
    s32 field_a;
    s32 field_b;
    s32 field_c;
    s32 temp;

    process_fn = (u32 *)0x060BE400;
    default_val = 2;
    copy_index = 1;
    work_base = (u32 *)0x060C47F8;
    entry_index = 0;

    goto loop_check;

loop_body:
    entry = work_base + G_060BD778 + (entry_index * 12);
    field_a = entry[1];

    if (field_a == -2) {
        copy_index = 0;
        field_b = default_val;
    } else {
        copy_index = copy_index;
        field_b = entry[1];
    }

    entry = work_base + G_060BD778 + (entry_index * 12);
    field_c = entry[2];

    if (field_c == -2) {
        copy_index = copy_index | default_val;
        entry = work_base + G_060BD778 + (entry_index * 12);
        field_c = entry[2];
    }

    entry = work_base + G_060BD778 + (entry_index * 12);
    result = FUN_060be400(entry, p_arg1, (u32)p_arg2, (u32)p_arg3, field_b, field_c);

    if (result != 0) {
        goto loop_check;
    }

    FUN_060bd8ba();
    (*p_output)++;
    entry_index++;

loop_check:
    entry_count = work_base[G_060BD77A >> 2];
    if (entry_index < entry_count) {
        goto loop_body;
    }

    entry_count = work_base[G_060BD77A >> 2];
    if (entry_index >= entry_count) {
        work_base[G_060BD77A >> 2] = 0;
        goto call_final;
    }

    {
        s32 copy_src;
        s32 copy_dst;
        s32 copy_count;

        copy_count = work_base[G_060BD838 >> 2];
        if (entry_index >= copy_count) {
            goto call_final;
        }

        do {
            offset = G_060BD836;
            field_a = entry_index * 12;
            field_b = copy_index * 12;
            field_c = entry_index * 12;

            temp = (s32)(work_base + offset + field_a);
            entry = work_base + offset + field_b;
            work_base[offset + field_b + 0] = work_base[offset + field_c + 0];
            work_base[offset + field_b + 4] = work_base[offset + field_c + 4];
            work_base[offset + field_b + 8] = work_base[offset + field_c + 8];

            entry_index++;
            copy_index++;

            copy_count = work_base[G_060BD838 >> 2];
        } while (entry_index < copy_count);

        work_base[G_060BD838 >> 2] = copy_index;
    }

call_final:
    FUN_060bd810(64);

    if (work_base[G_060BD838 >> 2] == 0) {
        work_base[G_060BD83A >> 2] = 0;
    }
}

/* @func 0x060BD810 DECOMPILED */
/* Tests whether any of the bits in `mask` is set in the status word that
 * FUN_060b780e reads (it returns *(volatile u16 *)0x25890008 and ignores
 * its argument registers).
 *   mov.w r4,@r15 (spill mask) ; jsr ; mov.w @r15,r0 ; extu.w both ; and
 *   tst r0,r0 ; bt -> mov #0,r0 ; else mov #1,r0
 * The mask is spilled to the stack before the call and read back after it
 * (mov.w r4,@r15 / mov.w @r15,r0); the volatile local keeps that spill.
 * FUN_060b780e takes no arguments - r4 happens to hold `mask` at the call
 * and is ignored by the callee. */
u32 FUN_060bd810(u16 arg)
{
    volatile u16 mask = arg;
    u16 status = ((u16 (*)(void))0x060b780e)();

    return (mask & status) ? 1 : 0;
}
