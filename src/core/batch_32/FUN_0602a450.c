/* ROM 0x0602A450 */
// @func 0x0602A450 DECOMPILED
#include "sh2.h"

extern void FUN_0602a3cc(u32);

#define G_0602A4DC (*(u16 *)0x0602A4DC)
#define G_0602A4DE (*(u16 *)0x0602A4DE)
#define G_0602A4F0 (*(u32 *)0x0602A4F0)

void FUN_0602a450(u32 *pEntry)
{
    s32 entryIndex = (s32)(s16)(u32)pEntry;
    u32 isNegative = ((u32)entryIndex == 0u) ? 0u : 1u;
    u32 isPositive = ((u32)entryIndex == 1u) ? 0u : 1u;
    u32 condition = isNegative & isPositive;

    if (condition) {
        u16 limit = G_0602A4DE;
        u32 zero = 0;
        u32 counter = 0;
        u32 offset = 0;

        pEntry[2] = zero;
        pEntry[1] = zero;
        pEntry[0] = zero;
        pEntry[3] = zero;
        pEntry[8] = zero;
        pEntry[12] = zero;
        pEntry[4] = zero;

        do {
            u32 baseOffset = G_0602A4DC;
            u32 writeOffset = offset + 16u;

            ((u16 *)pEntry)[baseOffset] = (u16)zero;
            pEntry[writeOffset] = zero;
            offset += 4u;

            writeOffset = offset + 16u;
            pEntry[writeOffset] = zero;
            offset += 4u;

            writeOffset = offset + 16u;
            pEntry[writeOffset] = zero;
            counter += 3u;
            offset += 4u;
        } while ((s32)counter < (s32)limit);
    }

    FUN_0602a3cc((u32)entryIndex);

    {
        u32 *workBase = (u32 *)G_0602A4F0;
        s32 wordIndex = (s32)(s16)entryIndex;
        u32 shiftedIndex = (u32)wordIndex << 2;

        workBase[4] = 0;
        workBase[0] = 0;
        workBase[2] = 0;
    }
}
