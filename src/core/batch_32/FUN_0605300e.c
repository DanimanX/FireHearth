/* ROM 0x0605300E */
// @func 0x0605300E DECOMPILED
#include "sh2.h"

#define G_06053060 (*(u16 *)0x06053060)
#define G_06053062 (*(u16 *)0x06053062)
#define G_06053064 (*(u16 *)0x06053064)
#define G_06053066 (*(u16 *)0x06053066)

/* Processes a 16-bit value from a table, updates a counter, and conditionally loads a 32-bit value. */
void FUN_0605300e(u16 *param_1, u16 *param_2, u16 *param_3)
{
    s16 counter;
    s16 table_value;
    s16 sign_extended;
    u16 offset;
    u16 index;
    u32 loaded_value;

    /* Decrement counter at offset G_06053060 from param_1 */
    counter = param_1[G_06053060];
    counter = counter - 1;
    param_1[G_06053060] = counter;

    /* If counter + 1 is non-negative, return early */
    if ((counter + 1) >= 0) {
        return;
    }

    /* Increment value at offset G_06053062 from param_1 by 2 */
    index = param_1[G_06053062];
    param_1[G_06053062 + 2] = param_1[index];

    /* Load table value using offset from G_06053064 */
    offset = param_1[G_06053064];
    table_value = param_2[offset << 1];
    sign_extended = (s16)table_value;

    if (sign_extended == -2) {
        /* Load directly from param_2 and set counter to 1 */
        table_value = *param_2;
        counter = 1;
        offset = G_06053064;
    } else if (sign_extended == -1) {
        return;
    } else {
        /* Increment counter at offset G_06053064 from param_1 */
        offset = G_06053064;
        counter = param_1[offset] + 1;
    }

    /* Store updated counter */
    param_1[offset] = counter;

    /* If sign-extended table value is not >= 64, return */
    if ((s16)table_value < 64) {
        return;
    }

    /* Load 32-bit value from offset G_06053066 relative to param_1 */
    loaded_value = *(u32 *)((u8 *)param_1 + G_06053066);
}
