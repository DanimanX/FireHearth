/* ROM 0x0600C338 */
// @func 0x0600C338 DECOMPILED
#include "sh2.h"

/* Pass-through wrapper: hoists four fields (0x1C, 0x20 of each argument)
 * into the argument registers and tail-calls FUN_0600c34e. */
typedef struct {
    u32 pad00[7];   /* 0x00 .. 0x18 */
    u32 f_1c;       /* 0x1C */
    u32 f_20;       /* 0x20 */
} Blk_0600c338;

extern u32 FUN_0600c34e(u32 a0, u32 a1, u32 a2, u32 a3);

void FUN_0600c338(Blk_0600c338 *a0, Blk_0600c338 *a1)
{
    FUN_0600c34e(a0->f_1c, a0->f_20, a1->f_1c, a1->f_20);
}
