/* ROM 0x06041174 */
// @func 0x06041174 DECOMPILED
#include "sh2.h"

extern void FUN_06005b24(void);

#define G_060A6968 (*(u32 *)0x060A6968)
#define G_060BFBB8 (*(u8  *)0x060BFBB8)
#define G_060A13D0 (*(u16 *)0x060A13D0)
#define G_06041230 (*(u16 *)0x06041230)
#define G_06041232 (*(u16 *)0x06041232)

/* Checks three work-RAM structures for a pending condition and calls a handler if needed. */
void FUN_06041174(void)
{
    u32 *base_a;
    u32 *base_b;
    u32 *base_c;
    u32 *ptr;
    s32 val;
    u16 flag;

    base_a = (u32 *)0x060A6968;
    base_b = (u32 *)(0x060A6968 + G_06041230);
    base_c = (u32 *)(0x060A6968 + G_06041232);

    if (G_060BFBB8) {
        goto check_b_flag;
    }

    /* Check structure A */
    ptr = base_a;
    if (*ptr != 0) {
        val = (s16)ptr[3];
        if (val >= 0) {
            FUN_06005b24();
            return;
        }
    }

    /* Check structure B */
    ptr = base_b;
    if (*ptr != 0) {
        val = (s16)ptr[3];
        if (val >= 0) {
            FUN_06005b24();
            return;
        }
    }

    /* Check structure C */
    ptr = base_c;
    if (*ptr != 0) {
        val = (s16)ptr[3];
        if (val >= 0) {
            FUN_06005b24();
            return;
        }
    }

    return;

check_b_flag:
    /* Check structure A */
    ptr = base_a;
    if (*ptr != 0) {
        val = (s16)ptr[3];
        if (val >= 0) {
            goto check_flag_bit;
        }
    }

    /* Check structure B */
    ptr = base_b;
    if (*ptr != 0) {
        val = (s16)ptr[3];
        if (val >= 0) {
            goto check_flag_bit;
        }
    }

    /* Check structure C */
    ptr = base_c;
    if (*ptr != 0) {
        val = (s16)ptr[3];
        if (val >= 0) {
            goto check_flag_bit;
        }
    }

    return;

check_flag_bit:
    flag = G_060A13D0;
    if (!((~flag) & 0x100)) {
        FUN_06005b24();
    }
}
