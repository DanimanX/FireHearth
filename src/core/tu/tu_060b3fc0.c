/* Translation unit tu_060b3fc0 (0x060B3FC0..0x060B4186, 454 bytes)
 *
 * Cinepak handle dispatch wrappers (virtual table slots +0x16C and +0x170).
 */
#include "sh2.h"

#define CALL_060B8BAE ((u32 (*)(s32))0x060B8BAE)
#define CALL_060B7DA4 ((void (*)(void))0x060B7DA4)
#define CALL_060B7C68 ((void (*)(s16))0x060B7C68)

/* ROM 0x060B3FC0 */
// @func 0x060B3FC0 DECOMPILED
void FUN_060b3fc0(u32 obj)
{
    s32 i;

    if (obj == 0) {
        for (i = 0; i < 32; i++) {
            obj = CALL_060B8BAE(i);
            if (obj != 0) {
                ((void (*)(u32))(*(u32 *)(*(u32 *)obj + 0x170)))(obj);
            }
        }
    } else {
        ((void (*)(u32))(*(u32 *)(*(u32 *)obj + 0x170)))(obj);
    }
}

/* ROM 0x060B400E */
// @func 0x060B400E DECOMPILED
void FUN_060b400e(void)
{
    CALL_060B7DA4();
}

/* ROM 0x060B4016 */
// @func 0x060B4016 DECOMPILED
void FUN_060b4016(u32 obj)
{
    if (obj == 0) {
        CALL_060B7C68(0x0504);
        return;
    }
    ((void (*)(u32))(*(vu32 *)(*(vu32 *)obj + 0x16C)))(obj);
}
