/* ROM 0x0600B8088 */
// @func 0x060B8088 DECOMPILED
#include "sh2.h"

/* Advances two timers of the record held by the handle at r4.
 *
 * The handle's first word is a pointer; 52 is added to it and the two words at
 * +72 and +80 are both increased by the second argument.  When +80 has caught
 * up with the limit at +92 (unsigned cmp/hs) and the signed word at +4 is at
 * least 3, +80 is rewound by the value at +100 (a wrap-around instead of
 * clamping).  Offsets are the immediate displacements of the listing. */
void FUN_060b8088(u32 *handle, u32 delta)
{
    u8 *record = (u8 *)*handle + 52;

    *(volatile u32 *)(record + 72) += delta;
    *(volatile u32 *)(record + 80) += delta;

    if (*(volatile u32 *)(record + 80) >= *(const volatile u32 *)(record + 92)) {
        if ((s32)*(const volatile u32 *)(record + 4) >= 3)
            *(volatile u32 *)(record + 80) -= *(const volatile u32 *)(record + 100);
    }
}
