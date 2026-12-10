/* ROM 0x06016EC6 */
// @func 0x06016EC6 DECOMPILED
#include "sh2.h"

#define G_060A4864 (*(u8 *)0x060A4864)
#define G_0609AAFC (*(u8 *)0x0609AAFC)
#define G_060A4862 (*(u8 *)0x060A4862)
#define G_060A4860 (*(u8 *)0x060A4860)
#define G_060A4863 (*(u8 *)0x060A4863)
#define G_0609AAFD (*(s8 *)0x0609AAFD)

extern u32 mkr_opposite_dir(u32);
extern u32 FUN_06016e54(u32, u32);

u32 FUN_06016ec6(u32 *p_struct)
{
    u32 field_36;
    u8 field_12;
    s8 range_value;
    u8 flag_a4862;
    u8 flag_a4860;
    u8 flag_a4863;
    s8 range_aafd;
    u32 result;
    u32 counter;

    field_36 = p_struct[9];
    if (field_36 != 0) {
        result = 0;
        G_060A4864 = (u8)result;
        return result;
    }

    field_12 = *(u8 *)((u8 *)p_struct + 12);
    if (field_12 != 1 && field_12 != 2 && field_12 != 3) {
        result = 0;
        G_060A4864 = (u8)result;
        return result;
    }

    range_value = G_0609AAFC;
    if (range_value >= 0 && range_value <= 3) {
        result = 1;
    } else {
        result = 0;
    }

    if (result == 0) {
        result = 0;
        G_060A4864 = (u8)result;
        return result;
    }

    flag_a4862 = G_060A4862;
    if (flag_a4862 != 0) {
        counter = G_060A4864 + 1;
        G_060A4864 = (u8)counter;
        return counter;
    }

    flag_a4860 = G_060A4860;
    if (flag_a4860 == 0) {
        result = 0;
        G_060A4864 = (u8)result;
        return result;
    }

    flag_a4863 = G_060A4863;
    if (flag_a4863 == 0) {
        result = 0;
        G_060A4864 = (u8)result;
        return result;
    }

    range_aafd = G_0609AAFD;
    if (range_aafd >= 0 && range_aafd <= 3) {
        result = mkr_opposite_dir((u32)range_aafd);
        result = FUN_06016e54(result, (u32)G_0609AAFD);
        if (result != 0) {
            counter = G_060A4864 + 1;
            G_060A4864 = (u8)counter;
            return counter;
        }
    }

    result = 0;
    G_060A4864 = (u8)result;
    return result;
}
