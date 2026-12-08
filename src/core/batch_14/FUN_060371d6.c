/* ROM 0x060371D6 */
// @func 0x060371D6 DECOMPILED
#include "sh2.h"

extern void FUN_060ac318(u32);
extern s32 FUN_060ac44e(s32, s32, s32);
extern void FUN_060ac32c(void);

/* Two passes over the same sequence: select channel 4, program the pair of
 * constants, commit; then the same for channel 8.  The constants are pool
 * words 0xCCCD (r4) and 0xEE15 (r5) sign-extended by `mov.w`, hence the
 * 0xFFFF.... values; r6 is 0. */
#define K_06037254 ((s32)0xffffcccd)   /* mov.w @0x06037254,r4 */
#define K_06037252 ((s32)0xffffee15)   /* mov.w @0x06037252,r5 */

void FUN_060371d6(void)
{
    FUN_060ac318(4);
    FUN_060ac44e(K_06037254, K_06037252, 0);
    FUN_060ac32c();
    FUN_060ac318(8);
    FUN_060ac44e(K_06037254, K_06037252, 0);
    FUN_060ac32c();
}
