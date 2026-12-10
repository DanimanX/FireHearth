/* Translation unit tu_06009e12 (0x06009E12..0x0600A0B4, 674 bytes)
 *
 * Sign-test predicate on object byte +0x89 and two negated predicate wrappers
 * over FUN_0600a0b4 and FUN_0600a1fe.
 */
#include "sh2.h"

extern s32 FUN_0600a0b4(void);
extern s32 FUN_0600a1fe(void);

/* ROM 0x06009E12 */
// @func 0x06009E12 DECOMPILED
s32 FUN_06009e12(u8 *base)
{
    if ((s8)base[0x89] <= 0) {
        return 1;
    }
    return 0;
}

/* ROM 0x06009E24 */
// @func 0x06009E24 DECOMPILED
s32 FUN_06009e24(void)
{
    return FUN_0600a0b4() == 0;
}

/* ROM 0x06009E32 */
// @func 0x06009E32 DECOMPILED
s32 FUN_06009e32(void)
{
    return FUN_0600a1fe() == 0;
}
