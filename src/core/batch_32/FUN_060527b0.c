/* ROM 0x060527B0 */
// @func 0x060527B0 DECOMPILED
#include "sh2.h"

#define G_0605280E (*(u16 *)0x0605280E)
#define G_06052810 (*(u16 *)0x06052810)
#define G_06052812 (*(u16 *)0x06052812)
#define G_06052814 (*(u16 *)0x06052814)
#define G_0605287A (*(u16 *)0x0605287A)
#define G_0605287C (*(u16 *)0x0605287C)

void FUN_060527b0(u16 *param_1, u16 *param_2)
{
    s16 counter;
    s16 index;
    s16 sign_value;
    s16 offset;
    s32 result;

    counter = G_0605280E;
    counter = counter - 1;
    G_0605280E = counter;
    counter = counter + 1;
    sign_value = (s16)counter;

    if (sign_value >= 0) {
        index = *(param_1 + G_06052810);
        *(param_1 + G_06052810 + 1) = index;
        index = (s16)(*(u16 *)(param_1 + G_06052812));
        offset = index << 1;
        sign_value = (s16)param_2[offset];

        if (sign_value == -2) {
            sign_value = *param_2;
            index = G_06052812;
            counter = 1;
            goto store_counter;
        }
        if (sign_value == -1) {
            return;
        }

        index = G_06052812;
        counter = *(param_1 + G_06052812);
        counter = counter + 1;
store_counter:
        *(param_1 + index) = counter;
    } else {
        index = G_06052812;
        counter = *(param_1 + G_06052812);
        counter = counter + 1;
        *(param_1 + index) = counter;
    }

    result = (s32)(s16)sign_value;
    if (result >= 64) {
        offset = G_06052814;
        result = *(s32 *)(param_1 + offset);
    } else {
        offset = G_0605287A;
        result = *(s32 *)(param_1 + offset);
        result = result - 80;
        result = result << 2;
        result = result << 2;
    }

    offset = G_0605287C;
}
