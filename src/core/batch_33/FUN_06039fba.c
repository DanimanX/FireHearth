/* ROM 0x06039FBA */
// @func 0x06039FBA DECOMPILED
#include "sh2.h"

#define G_060A4CEC (*(u16 *)0x060A4CEC)
#define G_060BFC30 (*(u32 *)0x060BFC30)
#define G_060A4CF0 (*(u32 *)0x060A4CF0)
#define G_060A4D0A (*(u8  *)0x060A4D0A)
#define G_060A48F3 (*(u8  *)0x060A48F3)
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060A48F0 (*(u16 *)0x060A48F0)
#define G_060A4D66 (*(u16 *)0x060A4D66)

extern u32 FUN_060416be(void);
extern u32 FUN_06018e5a(void);
extern u32 FUN_0601dbae(u16 param);
extern u32 FUN_0600613c(void);
extern u32 FUN_06006144(void);
extern u32 FUN_06030e6e(void);
extern u32 FUN_06030e7e(void);
extern void FUN_06030e88(void);
extern void FUN_0603a4e8(void);
extern void FUN_0603a2d4(void);
extern void FUN_0603992c(void);
extern void FUN_060399b8(void);
extern void FUN_06039a44(void);
extern void FUN_0603a54c(void);
extern void FUN_0603a574(void);
extern void FUN_06039ea4(void);
extern u32 FUN_060418ac(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern u32 FUN_060419b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern u32 FUN_060419ec(void);

void FUN_06039fba(void)
{
    u16 state;
    u32 result;
    u16 loop_counter;
    u32 loop_index;
    u32 loop_base;
    u32 loop_value;
    u32 loop_shifted;
    u32 loop_param;
    u32 loop_result;

    state = G_060A4CEC;

    if (state == 0) {
        goto case_0;
    }
    if (state == 1) {
        goto case_1;
    }
    if (state == 2) {
        goto case_2;
    }
    if (state == 3) {
        goto case_3;
    }
    if (state == 4) {
        goto case_4;
    }
    if (state == 5) {
        goto case_5;
    }
    goto default_case;

case_0:
    result = FUN_060416be();
    if (result == 0) {
        goto default_case;
    }
    result = FUN_06018e5a();
    if (result == 0) {
        goto default_case;
    }
    result = FUN_0601dbae((u16)0x0603A10C);
    if (result != 1) {
        goto default_case;
    }
    result = FUN_0600613c();
    if (result != 1) {
        goto default_case;
    }
    result = FUN_06006144();
    if (result != 1) {
        goto default_case;
    }
    if (G_060A48F3 != 2) {
        goto default_case;
    }
    if ((G_060A13D2 & 0x0080) == 0) {
        goto default_case;
    }
    if (G_060BFBCC == 0) {
        goto default_case;
    }
    if ((G_060A4928 == 0) != 0) {
        goto default_case;
    }
    FUN_06030e6e();
    G_060A4CEC = 1;
    G_060A48F0 = 1;
    goto default_case;

case_1:
    result = FUN_06030e7e();
    if (result == 0) {
        goto default_case;
    }
    G_060A4CEC = 2;
    goto case_2;

case_2:
    FUN_0603a2d4();
    FUN_0603992c();
    FUN_060399b8();
    FUN_06039a44();
    FUN_0603a54c();
    loop_base = G_060A4CF0;
    loop_index = 0;
    do {
        loop_param = loop_index;
        loop_value = loop_index * 16;
        loop_shifted = loop_value + 60;
        FUN_060418ac(loop_base, 0, 6, loop_value, 24, 0);
        FUN_060419b8(loop_base, 0, 6, loop_value, 0, 0);
        loop_index++;
        loop_param = loop_index;
        loop_value = loop_index * 16;
        loop_shifted = loop_value + 60;
        FUN_060418ac(loop_base, 0, 6, loop_value, 40, 0);
        FUN_060419b8(loop_base, 0, 6, loop_value, 0, 0);
        loop_index++;
        loop_param = loop_index;
        loop_value = loop_index * 16;
        loop_shifted = loop_value + 60;
        FUN_060418ac(loop_base, 0, 6, loop_value, 40, 0);
        FUN_060419b8(loop_base, 0, 6, loop_value, 0, 0);
        loop_index++;
    } while (loop_index < 6);
    goto default_case;

case_3:
    FUN_0603a574();
    G_060A4D0A++;
    goto default_case;

case_4:
    FUN_060419ec();
    FUN_06039ea4();
    FUN_06030e88();
    goto default_case;

case_5:
    goto default_case;

default_case:
    return;
}
