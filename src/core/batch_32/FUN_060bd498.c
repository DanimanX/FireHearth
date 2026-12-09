/* ROM 0x060BD498 */
// @func 0x060BD498 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b2284(u32 *pBuf, u32 *pSize, u32 *pOut);
extern u32 FUN_060b223c(u32 val);
extern u32 FUN_060bd810(u32 param);
extern u32 FUN_060bc840(u32 *p);
extern u32 FUN_060b2200(u32 a, u32 b);
extern u32 FUN_060bd8ba(void);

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
