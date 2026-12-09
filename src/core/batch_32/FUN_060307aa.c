/* ROM 0x060307AA */
// @func 0x060307AA DECOMPILED
#include "sh2.h"

extern void FUN_060afdce(u16 *param_block, s16 param2);
extern s16 FUN_06030c1e(s16 a, s16 b);
extern s16 FUN_06030cec(s16 a, s16 b);

#define G_060A4938 (*(u16 *)0x060A4938)
#define G_060A48D2 (*(u16 *)0x060A48D2)
#define G_060A48C4 (*(u16 *)0x060A48C4)
#define G_060A493A (*(u16 *)0x060A493A)

void FUN_060307aa(u16 *param_block, s16 param2)
{
    u16 local_buf[4];
    s16 *dest_base;
    s16 *src_base;
    s16 *counter_ptr;
    s16 *counter_ptr2;
    s16 zero_val;
    s16 val;
    s16 val2;
    s16 result;

    local_buf[0] = param_block[0];
    local_buf[1] = param2;

    FUN_060afdce(local_buf, param2);

    counter_ptr = &G_060A4938;
    dest_base = &G_060A48D2;
    src_base = &G_060A48C4;

    /* First pair: offsets 4 and 6 */
    val = (s16)src_base[2];
    val2 = (s16)dest_base[2];

    if (val2 <= val) {
        dest_base[3] = val;
        dest_base[2] = (s16)src_base[2];
        *counter_ptr = 0;
    }

    val = (s16)src_base[3];
    val2 = (s16)dest_base[3];

    if (val2 <= val) {
        s16 counter = (s16)(*counter_ptr + 1);
        *counter_ptr = counter;

        if ((counter & 7) == 0) {
            dest_base[3] = (s16)(dest_base[3] + 1);
        }

        result = FUN_06030c1e((s16)src_base[2], (s16)dest_base[3]);
    } else {
        result = FUN_06030c1e((s16)src_base[2], 0);
        dest_base[3] = (s16)src_base[3];
    }

    /* Second pair: offsets 8 and 10 */
    counter_ptr2 = &G_060A493A;

    val = (s16)src_base[4];
    val2 = (s16)dest_base[4];

    if (val2 <= val) {
        dest_base[5] = val;
        dest_base[4] = (s16)src_base[4];
        *counter_ptr2 = 0;
    }

    val = (s16)src_base[5];
    val2 = (s16)dest_base[5];

    if (val2 <= val) {
        s16 counter = (s16)(*counter_ptr2 + 1);
        *counter_ptr2 = counter;

        if ((counter & 7) == 0) {
            dest_base[5] = (s16)(dest_base[5] + 1);
        }

        result = FUN_06030cec((s16)src_base[4], (s16)dest_base[5]);
    } else {
        result = FUN_06030cec((s16)src_base[4], 0);
    }
}
