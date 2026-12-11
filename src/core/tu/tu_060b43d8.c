/* Translation unit tu_060b43d8 (0x060B43D8..0x060B4510, 312 bytes)
 *
 * Record field-8 clearer (single handle or all 32 slots), unnamed forwarder
 * at 0x060B4420, and FUN_060b7ca4 wrapper.
 */
#include "sh2.h"

extern u32  FUN_060b8bae(u32 index);
extern u32  FUN_060b817c(u32 a0);
extern void FUN_060b7ca4(u32 a, u32 b);

/* ROM 0x060B43D8 */
// @func 0x060B43D8 DECOMPILED
void FUN_060b43d8(u32 a0)
{
    s32 i;
    u32 h;
    u32 rec;

    if (a0 == 0) {
        i = 0;
        do {
            h = FUN_060b8bae((u32)i);
            if (h != 0) {
                rec = FUN_060b817c(h);
                *(u32 *)(rec + 8) = 0;
            }
            i++;
        } while (i < 32);
    } else {
        rec = FUN_060b817c(a0);
        *(u32 *)(rec + 8) = 0;
    }
}

extern u32  FUN_060b7c90(void);

/* ROM 0x060B4420 (unnamed function in symbols.txt) */
u32 FUN_060b4420(void)
{
    return FUN_060b7c90();
}

/* ROM 0x060B4428 */
// @func 0x060B4428 DECOMPILED
void FUN_060b4428(u32 a, u32 b)
{
    FUN_060b7ca4(a, b);
}
