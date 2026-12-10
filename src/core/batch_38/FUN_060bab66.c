/* ROM 0x060BAB66 */
// @func 0x060BAB66 DECOMPILED
#include "sh2.h"

extern void FUN_060bacf2(u32 handle, u32 *status);
extern void FUN_060baacc(u32 handle, u32 node, u32 arg2);
extern void FUN_060bb378(u32 sub, u32 node);

#define P_060C46C8 (*(u32 *)0x060C46C8)

/* Polls FUN_060bacf2 until the sub-object at (handle + 108) reaches state
 * 0, 6, or 7 (or until the global retry counter at *(u32*)0x060C46C8 + 0xC8
 * exceeds 0x00600000), then flushes any pending nodes at +12 and +16 and
 * sets the state at +52 to 6. */
void FUN_060bab66(u32 handle, u32 arg2)
{
    u32 status;
    u32 sub;
    u32 state;
    s32 cnt;
    u32 node;

    sub = handle + 108;
    *(u32 *)(P_060C46C8 + 0xC8) = 0;

    for (;;) {
        state = *(u32 *)(sub + 52);
        if (state == 0 || state == 6 || state == 7) {
            break;
        }
        FUN_060bacf2(handle, &status);
        cnt = *(s32 *)(P_060C46C8 + 0xC8) + 1;
        *(s32 *)(P_060C46C8 + 0xC8) = cnt;
        if (cnt > 0x00600000) {
            break;
        }
    }

    if (*(u32 *)(sub + 12) != 0) {
        FUN_060baacc(handle, *(u32 *)(sub + 12), arg2);
        node = *(u32 *)(sub + 12);
        *(u32 *)(sub + 28) += *(u32 *)(node + 12);
        *(u32 *)(sub + 12) = 0;
    }

    if (*(u32 *)(sub + 16) != 0) {
        FUN_060bb378(sub, *(u32 *)(sub + 16));
        *(u32 *)(sub + 16) = 0;
    }

    *(u32 *)(sub + 52) = 6;
}
