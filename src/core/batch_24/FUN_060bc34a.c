/* ROM 0x060BC34A */
// @func 0x060BC34A DECOMPILED
#include "sh2.h"

typedef struct {
    u8 pad[24];
    u8 flags[24];
} Obj_060bc34a;

#define G_060C47F8 (*(Obj_060bc34a **)0x060C47F8)

/* Claims the first free slot of the 24-byte flag array at G_060C47F8 + 24:
 *
 *   for (i = 0; i < 24; i++)
 *       if (G_060C47F8->flags[i] == 0) {
 *           G_060C47F8->flags[i] = 1;
 *           *out = i;
 *           return 0;
 *       }
 *   *out = -1;                 (`mov #-1,r2` sign-extends to 0xFFFFFFFF)
 *   return -3;
 *
 * The base pointer is re-loaded from 0x060C47F8 for the test and again for the
 * store (pool 0x060BC380), and the loop bound is `cmp/ge r7,r5` with r7 = 24. */
s32 FUN_060bc34a(s32 *out)
{
    s32 i;

    for (i = 0; i < 24; i++) {
        if (G_060C47F8->flags[i] == 0) {
            G_060C47F8->flags[i] = 1;
            *out = i;
            return 0;
        }
    }

    *out = -1;
    return -3;
}
