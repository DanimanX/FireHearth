/* ROM 0x06032444 */
// @func 0x06032444 DECOMPILED
#include "sh2.h"

extern void FUN_060aeb48(void);
extern void FUN_06033abc(void);
extern s32  FUN_060311a0(s32 arg);
extern void FUN_060311ac(s32 arg);
extern s32  FUN_06031502(void *ptr);
extern void vdp2_enable_display(void);
extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_060342d8(s32 mode);
extern void FUN_060348b4(void);
extern void FUN_06034c72(s16 param);
extern void FUN_06034fec(void);
extern void FUN_06034d20(s16 param);
extern void FUN_06006a50(void);
extern void FUN_06034e8c(s16 param);
extern void FUN_060043da(void);
extern void FUN_06004490(void);

#define TRACE_LINE(n)                                                      \
    do {                                                                   \
        *trace_tag = (u16)(n);                                             \
        trace_buf[(*trace_idx)++] = 0x00020000U | (u32)(n);                \
    } while (0)

void FUN_06032444(void)
{
    register u8 *trace_idx = (u8 *)0x0607AF8C;
    register u32 *trace_buf = (u32 *)0x060A6CE8;
    register u16 *trace_tag = (u16 *)0x06074430;
    register s16 *state = (s16 *)0x060A49CE;
    register s16 *scroll_a = (s16 *)0x060A49D4;
    register s16 *scroll_b = (s16 *)0x060A49DA;
    register s16 state_5 = 5;

    TRACE_LINE(621);

    for (;;) {
        switch (*state) {
        case 0:
            TRACE_LINE(625);
            FUN_060aeb48();
            TRACE_LINE(627);
            TRACE_LINE(628);
            TRACE_LINE(629);
            TRACE_LINE(630);
            TRACE_LINE(631);
            TRACE_LINE(632);
            TRACE_LINE(633);
            FUN_06033abc();
            TRACE_LINE(635);
            TRACE_LINE(636);
            TRACE_LINE(637);
            TRACE_LINE(638);
            TRACE_LINE(639);
            TRACE_LINE(640);
            FUN_060aeb48();
            TRACE_LINE(642);
            TRACE_LINE(643);
            TRACE_LINE(644);
            TRACE_LINE(645);
            TRACE_LINE(646);
            TRACE_LINE(647);
            *state = 1;
            break;

        case 1:
            TRACE_LINE(651);
            if (FUN_060311a0(1) >= 1) {
                TRACE_LINE(653);
                FUN_060311ac(1);
                TRACE_LINE(655);
                if (FUN_06031502((void *)0x060A8AF0) >= 1) {
                    *state = 2;
                } else {
                    *state = state_5;
                    FUN_060311ac(0);
                }
                TRACE_LINE(662);
            } else {
                TRACE_LINE(664);
                *state = state_5;
                FUN_060311ac(0);
                TRACE_LINE(667);
            }
            TRACE_LINE(669);
            TRACE_LINE(670);
            TRACE_LINE(671);
            TRACE_LINE(672);
            vdp2_enable_display();
            TRACE_LINE(674);
            TRACE_LINE(675);
            TRACE_LINE(676);
            TRACE_LINE(677);
            FUN_060aeb48();
            TRACE_LINE(679);
            break;

        case 2:
            TRACE_LINE(682);
            if (*scroll_a >= 16) {
                *state = 3;
                FUN_0602c84c(0, 0, 0);
            } else {
                *scroll_a += 16;
            }
            TRACE_LINE(689);
            FUN_060342d8(0);
            TRACE_LINE(691);
            break;

        case 3:
            TRACE_LINE(694);
            FUN_060348b4();
            TRACE_LINE(696);
            FUN_06034c72(*(s16 *)0x060A49C4);
            TRACE_LINE(698);
            FUN_060342d8(1);
            TRACE_LINE(700);
            break;

        case 4:
            TRACE_LINE(703);
            if (*scroll_a <= -192) {
                *state = state_5;
                FUN_0602c84c(0, 1, 0);
            } else {
                *scroll_a -= 16;
            }
            TRACE_LINE(710);
            FUN_060342d8(0);
            TRACE_LINE(712);
            break;

        case 5:
            TRACE_LINE(715);
            if (*scroll_b >= 16) {
                FUN_06034fec();
                *state = 6;
                FUN_0602c84c(0, 0, 0);
            } else {
                *scroll_b += 16;
            }
            TRACE_LINE(723);
            FUN_060342d8(2);
            TRACE_LINE(725);
            break;

        case 6:
            TRACE_LINE(728);
            FUN_060348b4();
            TRACE_LINE(730);
            FUN_06034d20(*(s16 *)0x060A49C4);
            TRACE_LINE(732);
            FUN_060342d8(3);
            TRACE_LINE(734);
            break;

        case 7:
            TRACE_LINE(737);
            if (*scroll_b <= -192) {
                *state = (*(s8 *)0x060A49DC != 0) ? 2 : 8;
                TRACE_LINE(744);
                FUN_0602c84c(0, 1, 0);
            } else {
                *scroll_b -= 16;
            }
            TRACE_LINE(749);
            FUN_060342d8(2);
            TRACE_LINE(751);
            break;

        case 8:
            TRACE_LINE(754);
            FUN_06006a50();
            TRACE_LINE(756);
            FUN_06034e8c(*(s16 *)0x060A49D2);
            TRACE_LINE(758);
            return;

        default:
            break;
        }

        TRACE_LINE(762);
        FUN_060043da();
        TRACE_LINE(764);
        FUN_06004490();
        TRACE_LINE(766);
    }
}
