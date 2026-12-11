/* ROM 0x060BCFF4 */
// @func 0x060BCFF4 DECOMPILED
#include "sh2.h"

typedef struct {
    u8  pad0[0x304];
    u32 f304;
    u32 f308;
} Ctx_060bcff4;

#define G_060C47F8 (*(Ctx_060bcff4 * volatile *)0x060C47F8)

extern u32 FUN_060be100(u32 param);
extern void FUN_060bd8ba(void);
extern u32 FUN_060bd810(u32 count);

u32 FUN_060bcff4(u32 *counter_ptr)
{
    if (G_060C47F8->f304 == 1) {
        u32 ret = FUN_060be100(G_060C47F8->f308);
        *counter_ptr += 1;
        if (ret == 0) {
            G_060C47F8->f304 = 2;
        }
        FUN_060bd8ba();
    }

    if (G_060C47F8->f304 == 2) {
        if (FUN_060bd810(64) != 0) {
            G_060C47F8->f304 = 0;
        }
    }

    return G_060C47F8->f304;
}
