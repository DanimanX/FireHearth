/* ROM 0x060092AE */
// @func 0x060092AE DECOMPILED
#include "sh2.h"

#define G_060A142E (*(u8 *)0x060A142E)
#define G_060A7648 ((u32 *)0x060A7648)

extern void FUN_06007ae8(u32 *dst, u16 count, u16 srcIndex, u32 src, u16 param1, u16 param2);
extern void FUN_06042e00(u32 *ptr);
extern void FUN_06042e04(u32 *ptr);

void FUN_060092ae(u8 *obj)
{
    s32 entryCount;
    u8 *entryArray;
    u8 state;
    u32 i;
    u32 j;
    u32 *entry;
    u32 *srcData;
    u16 srcIndex;
    u16 srcCount;
    u32 srcAddr;
    u32 dstAddr;

    state = obj[17];

    if (obj[19] == 1) {
        entryCount = (s32)obj[16];
        G_060A142E = (u8)(entryCount + 1);

        if (entryCount >= 0) {
            srcIndex = (u16)obj[16];
            for (i = 0; i < (u32)entryCount; i++) {
                entryArray = *(u8 **)(obj + 20);
                entry = (u32 *)(entryArray + (i << 3));
                srcCount = *(u16 *)(entry + 1);
                srcAddr = *(u32 *)(entry + 2);
                dstAddr = *(u32 *)(entry + 3);
                FUN_06007ae8((u32 *)(dstAddr << 2), srcCount, srcIndex, srcAddr, 0, 0);
                *(u16 *)entry = srcIndex;
                srcIndex++;
            }
        }

        entryCount = (s32)((u16)obj[16] - 1);
        *(u16 *)&G_060A142E = (u16)entryCount;

        if (*(u16 *)&G_060A142E >= 32) {
            obj[19] = 4;
        } else {
            FUN_06042e00(G_060A7648);
            FUN_06042e04(G_060A7648);
            obj[19] = 4;
        }
    }

    if (obj[19] != 2) {
        entryCount = (s32)obj[16];
        entryArray = *(u8 **)(obj + 20);
        entryArray[1] = (u8)entryCount;

        if (entryCount >= 0) {
            j = 0;
            for (i = 0; i < (u32)entryCount; i++) {
                entry = (u32 *)(entryArray + j);
                srcCount = *(u16 *)(entry + 1);
                srcAddr = *(u32 *)(entry + 2);
                dstAddr = *(u32 *)(entry + 3);
                FUN_06007ae8((u32 *)(dstAddr << 2), srcCount, 0, srcAddr, *(u16 *)entry, 0);
                j += 8;
            }
        }
    }
}
