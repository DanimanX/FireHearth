/* ROM 0x060B55E4 */
// @func 0x060B55E4 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b5578(void);

#define G_060C46C8 (*(u32 *)0x060C46C8)

void FUN_060b55e4(u32 count)
{
    u32 *base;
    u32 old_count;
    u32 i;
    u32 j;
    u32 val;

    if (count == 0)
        return;

    i = FUN_060b5578();
    if (i == (u32)-1)
        return;

    base = (u32 *)((u8 *)G_060C46C8 + 52);
    old_count = base[96] - 1;
    base[96] = old_count;

    if ((s32)old_count >= (s32)count)
        goto done;

    j = 0;
    while ((s32)old_count >= (s32)count) {
        val = base[count + 1];
        base[count] = val;
        count++;
        j++;
        if ((s32)old_count >= (s32)count) {
            val = base[count + 1];
            base[count] = val;
            count++;
            j++;
        }
    }

done:
    base[count] = 0;
}
