/* ROM 0x06038344 */
// @func 0x06038344 DECOMPILED
#include "sh2.h"

#define G_060A8FDC (*(u32 *)0x060A8FDC)
#define G_060ABE50 (*(u32 *)0x060ABE50)
#define G_06007BE6 (*(u32 *)0x06007BE6)
#define G_060C262C (*(u32 *)0x060C262C)
#define G_060AC868 (*(u32 *)0x060AC868)
#define G_060ACBCC (*(u32 *)0x060ACBCC)
#define G_060A14D0 (*(u32 *)0x060A14D0)
#define G_060AAD90 (*(u32 *)0x060AAD90)
#define G_060AADB4 (*(u32 *)0x060AADB4)
#define G_060A14E0 (*(u32 *)0x060A14E0)
#define G_060AB2E8 (*(u32 *)0x060AB2E8)
#define G_060A152C (*(u32 *)0x060A152C)
#define G_060AB330 (*(u32 *)0x060AB330)
#define G_060C2654 (*(u32 *)0x060C2654)
#define G_060C269C (*(u32 *)0x060C269C)
#define G_0602A1CA (*(u32 *)0x0602A1CA)
#define G_0602A14C (*(u32 *)0x0602A14C)

extern void FUN_060ABE50(void);
extern void FUN_06007BE6(u32);
extern void FUN_060AC868(u32);
extern void FUN_060ACBCC(u32, u32);
extern void FUN_060AAD90(u32);
extern void FUN_060AADB4(u32);
extern void FUN_060AB2E8(u32);
extern void FUN_060AB330(u32);
extern u32 FUN_0602A1CA(u32, u32);
extern u32 FUN_0602A14C(u32, u32);

void FUN_06038344(void)
{
    u32 *template_a;
    u32 *template_b;
    u32 *channel_a;
    u32 *channel_b;
    u32 *ctrl_block;
    u32 *ctrl_block2;
    u32 *smi_base;
    u32 *smi_regs;
    u32 *smi_regs2;
    u32 timer_val;
    u32 result;
    u32 zero;
    u32 one;
    u32 mask;
    u32 reg_val;
    u32 tmp;

    /* Copy 16 bytes of template data to stack */
    template_a = (u32 *)0x060A8FDC;
    {
        u32 stack_buf[4];
        stack_buf[0] = template_a[0];
        stack_buf[1] = template_a[1];
        stack_buf[2] = template_a[2];
        stack_buf[3] = template_a[3];
        template_a = stack_buf;
    }

    FUN_060ABE50();

    FUN_06007BE6(1);

    /* Read timer register, apply mask, store result */
    reg_val = *(u16 *)0x25F80000;
    mask = 0x0000FEFF;
    reg_val = reg_val & mask;
    *(u16 *)0x25F80000 = (u16)reg_val;
    *(u16 *)0x060C262C = (u16)reg_val;

    FUN_060AC868(0);

    /* Load two constants and call init */
    tmp = 0x0004;
    result = 0xFFFF;
    FUN_060ACBCC(tmp, result);

    FUN_060AAD90(0);

    /* Initialize channel A state */
    one = 1;
    zero = 0;
    channel_a = (u32 *)0x060A14D0;
    *(u8 *)(channel_a + 8) = (u8)one;
    FUN_060AADB4(one);
    *(u8 *)(channel_a + 9) = (u8)one;

    /* Initialize channel A descriptor at 0x060A14E0 */
    channel_a = (u32 *)0x060A14E0;
    FUN_060AB2E8(0);
    *(u8 *)channel_a = (u8)one;
    *(u8 *)(channel_a + 1) = (u8)zero;
    *(u8 *)(channel_a + 2) = (u8)zero;
    *(u8 *)(channel_a + 8) = (u8)one;
    *(u8 *)(channel_a + 3) = (u8)zero;
    *(u8 *)(channel_a + 5) = (u8)one;
    *(u8 *)(channel_a + 6) = (u8)zero;
    *(u8 *)(channel_a + 7) = (u8)zero;
    *(u32 *)(channel_a + 12) = 0x25E00000;
    *(u32 *)(channel_a + 16) = 0x25E04000;
    *(u32 *)(channel_a + 20) = 0x25E08000;
    *(u32 *)(channel_a + 24) = 0x25E0C000;

    /* Initialize channel B descriptor at 0x060A152C */
    channel_b = (u32 *)0x060A152C;
    *(u16 *)(channel_b + 10) = (u16)zero;
    FUN_060AB330(4);
    FUN_060AB2E8(0);
    *(u8 *)channel_b = (u8)one;
    *(u8 *)(channel_b + 1) = (u8)zero;
    *(u8 *)(channel_b + 2) = (u8)zero;
    *(u8 *)(channel_b + 8) = (u8)one;
    *(u8 *)(channel_b + 3) = (u8)zero;
    *(u8 *)(channel_b + 5) = (u8)one;
    *(u8 *)(channel_b + 6) = (u8)zero;
    *(u8 *)(channel_b + 7) = (u8)zero;
    *(u32 *)(channel_b + 12) = 0x25E00000;
    *(u32 *)(channel_b + 16) = 0x25E14000;
    *(u32 *)(channel_b + 20) = 0x25E18000;
    *(u32 *)(channel_b + 24) = 0x25E1C000;
    *(u16 *)(channel_b + 10) = (u16)zero;
    FUN_060AB330(8);

    /* Initialize SMI control block at 0x060C2654 */
    smi_base = (u32 *)0x060C2654;
    *(u16 *)(smi_base + 8) = (u16)zero;
    *(u16 *)(smi_base + 10) = (u16)zero;
    *(u16 *)(smi_base + 12) = (u16)zero;
    *(u16 *)(smi_base + 14) = (u16)zero;
    *(u16 *)(smi_base + 16) = (u16)zero;
    *(u16 *)(smi_base + 18) = (u16)zero;

    /* Initialize SMI registers at 0x060C269C */
    smi_regs = (u32 *)0x060C269C;
    *(u16 *)((u8 *)G_060C262C + 34) = (u16)zero;
    *(u16 *)((u8 *)G_060C262C + 36) = (u16)zero;
    *(u16 *)((u8 *)G_060C262C + 38) = (u16)zero;
    *(u32 *)smi_regs = zero;
    *(u32 *)(smi_regs + 4) = zero;
    *(u32 *)(smi_regs + 8) = 0x00010000;
    *(u32 *)(smi_regs + 12) = 0x00010000;
    *(u32 *)(smi_regs + 16) = zero;
    *(u32 *)(smi_regs + 20) = zero;
    *(u32 *)(smi_regs + 24) = 0x00010000;
    *(u32 *)(smi_regs + 28) = 0x00010000;
    *(u16 *)((u8 *)smi_regs + 32) = (u16)zero;
    *(u16 *)((u8 *)smi_regs + 34) = (u16)zero;
    *(u16 *)((u8 *)smi_regs + 36) = (u16)zero;
    *(u16 *)((u8 *)smi_regs + 38) = (u16)zero;
    *(u16 *)((u8 *)smi_regs + 40) = (u16)zero;
    *(u16 *)((u8 *)smi_regs + 42) = (u16)zero;
    *(u32 *)(smi_regs + 44) = zero;
    *(u32 *)(smi_regs + 48) = zero;
    *(u32 *)(smi_regs + 52) = zero;
    *(u32 *)(smi_regs + 56) = zero;
    *(u32 *)(smi_regs + 60) = zero;

    /* Call cleanup/registration functions */
    FUN_0602A1CA(zero, zero);
    FUN_0602A1CA(one, zero);
    FUN_0602A1CA(2, zero);
    FUN_0602A14C(3, zero);
    result = FUN_0602A14C(zero, zero);
    FUN_0602A14C(one, zero);
}
