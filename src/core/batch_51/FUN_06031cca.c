/* ROM 0x06031CCA */
// @func 0x06031CCA DECOMPILED
#include "sh2.h"

extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void vdp2_enable_display(void);
extern void vdp2_disable_display(void);
extern void FUN_06006b20(void *arg);
extern void FUN_0602e14c(void *arg);
extern void FUN_06032444(void);
extern void FUN_06032c74(void);
extern void FUN_06032dc4(void);
extern void FUN_06032f80(void);
extern void FUN_060332c0(void);
extern void FUN_06033574(void);
extern void FUN_06033e14(s32 counter);
extern void FUN_060348b4(void);
extern void FUN_06034b80(s32 arg);
extern void FUN_060aeb48(void);

#define TRACE_06031CCA(line) \
    do { \
        *trace_line = (u16)(line); \
        trace_log[(*trace_idx)++] = 0x00020000UL | (u32)(u16)(line); \
    } while (0)

void FUN_06031cca(void)
{
    register u8 *trace_idx = (u8 *)0x0607AF8C;
    register u16 *trace_line = (u16 *)0x06074430;
    register u32 *trace_log = (u32 *)0x060A6CE8;
    register s16 *state = (s16 *)0x060A49CA;
    register s32 zero;
    register void (*fn_disable)(void) = vdp2_disable_display;
    register void (*fn_aeb48)(void) = FUN_060aeb48;
    s32 counter;

    zero = 0;
    counter = zero;
    TRACE_06031CCA(0x01F1);

    for (;;) {
        switch (*state) {
        case 0:
            TRACE_06031CCA(0x01F5);
            TRACE_06031CCA(0x01F6);
            TRACE_06031CCA(0x01F7);
            TRACE_06031CCA(0x01F8);
            FUN_06033574();
            TRACE_06031CCA(0x01FA);
            TRACE_06031CCA(0x01FB);
            TRACE_06031CCA(0x01FC);
            TRACE_06031CCA(0x01FD);
            fn_aeb48();
            *state = 1;
            TRACE_06031CCA(0x0200);
            break;

        case 1:
            vdp2_enable_display();
            TRACE_06031CCA(0x0204);
            TRACE_06031CCA(0x0205);
            TRACE_06031CCA(0x0206);
            TRACE_06031CCA(0x0207);
            fn_aeb48();
            TRACE_06031CCA(0x0209);
            *state = 2;
            break;

        case 2:
            TRACE_06031CCA(0x020D);
            FUN_060348b4();
            TRACE_06031CCA(0x020F);
            FUN_06034b80(*(s16 *)0x060A49C4);
            TRACE_06031CCA(0x0211);
            FUN_06033e14(counter);
            TRACE_06031CCA(0x0213);
            counter++;
            break;

        case 4:
            TRACE_06031CCA(0x0217);
            TRACE_06031CCA(0x0218);
            TRACE_06031CCA(0x0219);
            TRACE_06031CCA(0x021A);
            TRACE_06031CCA(0x021B);
            FUN_06032f80();
            TRACE_06031CCA(0x021D);
            TRACE_06031CCA(0x021E);
            TRACE_06031CCA(0x021F);
            TRACE_06031CCA(0x0220);
            TRACE_06031CCA(0x0221);
            FUN_06032444();
            TRACE_06031CCA(0x0223);
            TRACE_06031CCA(0x0224);
            TRACE_06031CCA(0x0225);
            TRACE_06031CCA(0x0226);
            TRACE_06031CCA(0x0227);
            FUN_060332c0();
            TRACE_06031CCA(0x0229);
            TRACE_06031CCA(0x022A);
            TRACE_06031CCA(0x022B);
            TRACE_06031CCA(0x022C);
            TRACE_06031CCA(0x022D);
            return;

        case 3:
            TRACE_06031CCA(0x0231);
            TRACE_06031CCA(0x0232);
            TRACE_06031CCA(0x0233);
            TRACE_06031CCA(0x0234);
            TRACE_06031CCA(0x0235);
            FUN_06032f80();
            TRACE_06031CCA(0x0237);
            FUN_0602e14c((void *)0x060A8AFC);
            TRACE_06031CCA(0x0239);
            TRACE_06031CCA(0x023A);
            TRACE_06031CCA(0x023B);
            TRACE_06031CCA(0x023C);
            TRACE_06031CCA(0x023D);
            FUN_060332c0();
            TRACE_06031CCA(0x023F);
            TRACE_06031CCA(0x0240);
            TRACE_06031CCA(0x0241);
            TRACE_06031CCA(0x0242);
            TRACE_06031CCA(0x0243);
            return;

        case 5:
            TRACE_06031CCA(0x0247);
            fn_disable();
            TRACE_06031CCA(0x0249);
            FUN_06032dc4();
            TRACE_06031CCA(0x024B);
            FUN_06032f80();
            TRACE_06031CCA(0x024D);
            FUN_06006b20((void *)0x060A8AD0);
            TRACE_06031CCA(0x024F);
            *state = (s16)zero;
            break;

        case 6:
            TRACE_06031CCA(0x0253);
            fn_disable();
            TRACE_06031CCA(0x0255);
            FUN_06032c74();
            TRACE_06031CCA(0x0257);
            FUN_06032f80();
            TRACE_06031CCA(0x0259);
            FUN_06006b20((void *)0x060A8AD0);
            TRACE_06031CCA(0x025B);
            *state = (s16)zero;
            break;

        default:
            break;
        }

        TRACE_06031CCA(0x025F);
        FUN_060043da();
        TRACE_06031CCA(0x0261);
        FUN_06004490();
        TRACE_06031CCA(0x0263);
    }
}
