/* ROM 0x0603A574 */
// @func 0x0603A574 DECOMPILED
#include "sh2.h"

#define G_060A4CF4 (*(u16 *)0x060A4CF4)
#define G_060A4CEC (*(u16 *)0x060A4CEC)
#define G_060A4CF6 (*(u16 *)0x060A4CF6)
#define G_060A4CFA (*(u16 *)0x060A4CFA)
#define G_060A4D0C (*(u8  *)0x060A4D0C)
#define G_060A4D0B (*(u8  *)0x060A4D0B)
#define G_060BFC32 (*(u8  *)0x060BFC32)
#define G_060BFC31 (*(u8  *)0x060BFC31)
#define G_060A4D02 (*(u16 *)0x060A4D02)

extern void FUN_06041938(u32 arg0, u32 arg1);
extern void FUN_0602c84c(void);
extern void FUN_0603a808(void);
extern void FUN_0603afb4(void);
extern void FUN_0603e06c(void);
extern void FUN_0603c2a0(void);
extern void FUN_0603c2f4(void);
extern void FUN_06039eec(void);
extern void FUN_060399b8(void);
extern void FUN_06039a44(void);
extern void FUN_06039b08(void);
extern void FUN_06039e04(void);
extern void FUN_06039c08(void);
extern void FUN_0603bd3c(u32 arg0);
extern void FUN_0603c3cc(void);
extern void FUN_0603be50(void);
extern void FUN_0603be9c(void);
extern void FUN_0603bf28(void);
extern void FUN_0603bf92(void);
extern void FUN_0603bfd6(void);
extern void FUN_0603c064(void);
extern void FUN_0603a9ae(void);
extern void FUN_0603c0a8(void);
extern void FUN_0603c0c4(void);
extern void FUN_0603e4b4(void);
extern void FUN_0603c0fc(void);
extern void FUN_0603c116(void);
extern void FUN_0603c48e(void);
extern void FUN_0603c188(void);
extern void FUN_0603c1b4(void);
extern void FUN_0603c450(void);

static const u16 jump_table_0603A5AC[29] = {
    0x0072, 0x00e8, 0x00f2, 0x0110, 0x0150, 0x0178,
    0x0182, 0x01b0, 0x01ba, 0x01c8, 0x01d2, 0x05e4,
    0x05fe, 0x0608, 0x0612, 0x0626, 0x0646, 0x0688,
    0x0692, 0x069c, 0x06a6, 0x06b0, 0x06ba, 0x06c4,
    0x06ce, 0x06dc, 0x06e6, 0x06f0, 0x0704
};

void FUN_0603a574(void)
{
    u16 *state_ptr;
    u16 state_value;
    u32 case_index;
    u32 case_offset;
    void (*func_ptr)(void);
    u32 loop_var;
    u32 loop_limit;
    u32 case_arg;
    u32 case_flag;
    u32 temp_val;

    state_ptr = (u16 *)0x060A4CF4;
    func_ptr = (void (*)(void))0x0602c84c;

    state_value = G_060A4CF4;

    if (state_value > 28u) {
        goto return_label;
    }

    case_index = (u32)state_value << 1;
    case_offset = jump_table_0603A5AC[case_index];

    switch (case_offset) {
    case 0x0072:
        FUN_0603a808();
        FUN_0603afb4();
        ((void (*)(void))0x0603E06C)();
        G_060A4CF4 = 1;
        loop_var = 0;
        loop_limit = 0;
        case_arg = 0;
        goto dispatch_loop;

    case 0x00e8:
        ((void (*)(void))0x0603C2A0)();
        goto return_label;

    case 0x00f2:
        ((void (*)(void))0x0603C2F4)();
        goto return_label;

    case 0x0110:
        G_060A4CF4 = 0;
        G_060A4CF6 = 0;
        G_060A4CEC = 4;
        case_flag = 1;
        case_arg = 0;
        goto dispatch_loop;

    case 0x0150:
        FUN_06039eec();
        FUN_060399b8();
        FUN_06039a44();
        FUN_0603afb4();
        G_060A4CF4 = 7;
        G_060A4CF6 = 0;
        case_flag = 1;
        case_arg = 0;
        goto dispatch_loop;

    case 0x0178:
        FUN_06039eec();
        FUN_06039b08();
        if (G_060A4CFA == 6) {
            FUN_06039e04();
        } else {
            FUN_06039c08();
        }
        G_060A4D0C = G_060BFC32;
        G_060A4D0B = G_060BFC31;
        ((void (*)(u32))0x0603BD3C)((u32)G_060A4CFA);
        loop_var = 0;
        loop_limit = 0;
        case_arg = 0;
        goto dispatch_loop;

    case 0x0182:
        dispatch_loop:
        ((void (*)(void))0x0602C84C)();
        goto return_label;

    case 0x01b0:
        ((void (*)(void))0x0603C3CC)();
        goto loop_exit_label;

    case 0x01ba:
        ((void (*)(void))0x0603BE50)();
        goto return_label;

    case 0x01c8:
        ((void (*)(void))0x0603BE9C)();
        goto return_label;

    case 0x01d2:
        ((void (*)(void))0x0603BF28)();
        goto return_label;

    case 0x05e4:
        ((void (*)(void))0x0603BF92)();
        goto return_label;

    case 0x05fe:
        ((void (*)(void))0x0603BFD6)();
        goto return_label;

    case 0x0608:
        ((void (*)(void))0x0603C064)();
        goto return_label;

    case 0x0612:
        FUN_0603a9ae();
        FUN_06041938(28, 6);
        goto return_label;

    case 0x0626:
        ((void (*)(void))0x0603C0A8)();
        goto return_label;

    case 0x0646:
        ((void (*)(void))0x0603C0C4)();
        goto return_label;

    case 0x0688:
        FUN_06041938(29, 6);
        ((void (*)(void))0x0603E4B4)();
        FUN_0603a9ae();
        goto return_label;

    case 0x0692:
        ((void (*)(void))0x0603C0FC)();
        goto return_label;

    case 0x069c:
        ((void (*)(void))0x0603C116)();
        goto return_label;

    case 0x06a6:
        ((void (*)(void))0x0603C48E)();
        goto loop_exit_label;

    case 0x06b0:
        ((void (*)(void))0x0603C188)();
        goto return_label;

    case 0x06ba:
        ((void (*)(void))0x0603C1B4)();
        goto return_label;

    case 0x06c4:
        ((void (*)(u32))0x0603C450)((u32)G_060A4D02);
        FUN_0603a9ae();
        goto return_label;

    case 0x06ce:
    case 0x06dc:
    case 0x06e6:
    case 0x06f0:
    case 0x0704:
    default:
        break;
    }

    loop_exit_label:

    return_label:
    return;
}
