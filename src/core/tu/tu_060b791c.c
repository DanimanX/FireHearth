/* Translation unit tu_060b791c (0x060B791C..0x060B7A24, 264 bytes)
 *
 * Sega Saturn CDC low-level command submission:
 *   - FUN_060b791c: CDC command issue & response check
 *   - FUN_060b79c4: HIRQ polling loop (0x25890008)
 *   - FUN_060b79f6: CR1..CR4 register write (0x25890018, stride 4)
 */
#include "sh2.h"

extern void FUN_060b7828(u16 mask);
extern void FUN_060b7a24(void *resp);

s32  FUN_060b79c4(u16 mask, u16 *out);
void FUN_060b79f6(u16 *src);

#define G_060C4744 (*(volatile u16 *)0x060C4744)
#define CDC_HIRQ   (*(volatile u16 *)0x25890008)

/* ROM 0x060B791C */
// @func 0x060B791C DECOMPILED
s32 FUN_060b791c(u32 port_mask, u16 *cmd, u8 *resp)
{
    s32 status;
    u16 hirq;
    u8  st;

    G_060C4744 |= CDC_HIRQ;
    if ((G_060C4744 & port_mask) != port_mask)
        return -1;
    if ((G_060C4744 & 1) == 0)
        return -2;

    FUN_060b7828((u16)~(port_mask | 1));
    G_060C4744 &= (u16)~1;

    FUN_060b79f6(cmd);
    status = FUN_060b79c4(1, &hirq);
    if (status != 0)
        return status;

    FUN_060b7a24(resp);
    st = resp[0];
    if (st == 0xFF) {
        status = -5;
    } else if ((st & 0x80) != 0) {
        status = -6;
    }

    if (status == 0)
        G_060C4744 &= (u16)~port_mask;

    return status;
}

/* ROM 0x060B79C4 */
// @func 0x060B79C4 DECOMPILED
s32 FUN_060b79c4(u16 mask, u16 *out)
{
    s32 i;
    s32 ret = -3;
    u16 v;

    for (i = 0; i < 0x00240000; i++) {
        v = CDC_HIRQ;
        if ((v & mask) != 0) {
            *out = v;
            ret = 0;
            break;
        }
    }
    return ret;
}

/* ROM 0x060B79F6 */
// @func 0x060B79F6 DECOMPILED
void FUN_060b79f6(u16 *src)
{
    typedef struct {
        volatile u16 cr1; u16 p1;
        volatile u16 cr2; u16 p2;
        volatile u16 cr3; u16 p3;
        volatile u16 cr4;
    } cdc_cr_t;
    cdc_cr_t *cr = (cdc_cr_t *)0x25890018;

    cr->cr1 = src[0];
    cr->cr2 = src[1];
    cr->cr3 = src[2];
    cr->cr4 = src[3];
}
