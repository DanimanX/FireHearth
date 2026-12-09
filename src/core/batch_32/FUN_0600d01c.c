/* ROM 0x0600D01C */
// @func 0x0600D01C DECOMPILED
#include "sh2.h"

#define G_060B1BA8 (*(u32 *)0x060B1BA8)

extern u32 FUN_060b1ba8(u32 arg);

/*
 * Dispatches on operation type (0-7) to compute a result from two input
 * values, with optional sign inversion controlled by a flag.
 *
 * opType:       operation selector (0-7)
 * pOutA:        pointer to first output value
 * pOutB:        pointer to second output value
 * pInA:         pointer to first input value
 * pInB:         pointer to second input value
 * invertFlag:   sign-inversion flag (nonzero triggers special handling)
 */
u32 FUN_0600d01c(s32 opType, u32 *pOutA, u32 *pOutB, u32 *pInA, u32 *pInB, s32 invertFlag)
{
    u32 valA;
    u32 valB;
    u32 negValA;
    u32 negValB;
    u32 result;
    s32 flag;
    u32 zero;
    u32 callResult;

    valA = *pInA;
    negValA = (u32)(-(s32)valA);
    valB = *pInB;
    negValB = (u32)(-(s32)valB);
    zero = 0;
    flag = (s32)(s8)invertFlag;

    switch (opType) {
    case 0:
        *pOutA = zero;
        *pOutB = negValB;
        break;

    case 1:
        *pOutA = zero;
        break;

    case 2:
        *pOutB = zero;
        break;

    case 3:
        *pOutA = negValA;
        break;

    case 4:
        if (flag != 0) {
            callResult = FUN_060b1ba8(negValA);
            result = (u32)(-(s32)callResult);
            *pOutA = result;
            callResult = FUN_060b1ba8(*pInB);
            *pOutB = callResult;
        } else {
            *pOutA = negValA;
            *pOutB = negValB;
        }
        break;

    case 5:
        if (flag != 0) {
            callResult = FUN_060b1ba8(negValA);
            *pOutA = (u32)(-(s32)callResult);
            callResult = FUN_060b1ba8(*pInB);
            *pOutB = callResult;
        } else {
            *pOutA = negValA;
        }
        break;

    case 6:
        if (flag != 0) {
            callResult = FUN_060b1ba8(negValA);
            *pOutA = callResult;
            callResult = FUN_060b1ba8(*pInB);
            *pOutB = (u32)(-(s32)callResult);
        } else {
            *pOutA = negValA;
            *pOutB = negValB;
        }
        break;

    case 7:
        if (flag != 0) {
            callResult = FUN_060b1ba8(negValA);
            *pOutA = callResult;
            callResult = FUN_060b1ba8(*pInB);
            *pOutB = callResult;
        } else {
            *pOutA = negValA;
        }
        break;

    default:
        *pOutA = zero;
        break;
    }

    if (flag != 0) {
        *pOutA = (u32)(-(s32)(*pOutA));
        *pOutB = (u32)(-(s32)(*pOutB));
    }

    return 27;
}
