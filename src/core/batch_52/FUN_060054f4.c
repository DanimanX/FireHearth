/* ROM 0x060054F4 */
// @func 0x060054F4 DECOMPILED
#include "sh2.h"

/* Main gameplay mode state machine loop (runs while G_MAIN_MODE == 2).
 * Sub-states:
 *   0: System & memory heap initialization
 *   1: Stage/level setup and resource loading
 *   2: Transition wait, scene/object setup, and start callback
 *   3: Per-frame gameplay update, render, and debug overlay toggles
 *   4: Stage teardown and transition back to sub-state 1 */
extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void sys_push_vblank_handlers(void *a0, void *a1);
extern void vdp2_disable_display(void);
extern void FUN_060051ac(void);
extern void FUN_06005992(void);
extern void FUN_06005a10(void);
extern void FUN_06005c98(void);
extern void FUN_06005dc0(void);
extern void FUN_06005e20(void);
extern void FUN_06005fb6(void);
extern void FUN_06005fd0(void);
extern void FUN_060060e0(s32 a0, s32 a1, s32 a2);
extern void FUN_06006106(s32 a0, s32 a1, s32 a2);
extern void FUN_060064ac(void);
extern void FUN_06006654(void *base, u32 size, s32 heap_id);
extern void FUN_06006b20(void *a0);
extern void FUN_06006fe0(void);
extern void FUN_06007818(void);
extern void FUN_06007a80(s32 a0, s32 a1, s32 a2);
extern void FUN_06007be6(s32 a0);
extern void FUN_06008008(void);
extern void FUN_06008100(void);
extern void FUN_0600884c(void);
extern void FUN_06008cce(void);
extern void FUN_06009136(void);
extern void FUN_060091be(void);
extern void FUN_0600b3d4(void);
extern void FUN_0600e200(void);
extern void FUN_0600e220(void);
extern void FUN_0600e61a(void);
extern void FUN_0600e670(void);
extern void FUN_0600ea06(void);
extern void FUN_0600ebb8(void);
extern void FUN_0600ec38(void);
extern void FUN_060193a2(void);
extern void FUN_0601957e(void);
extern void FUN_0601a564(void);
extern void FUN_0601b6fa(void);
extern void FUN_0601cd1c(void);
extern void FUN_0601d280(void);
extern void FUN_0601d43a(void);
extern void FUN_0601d746(void);
extern void FUN_0601d74e(void);
extern void FUN_0601dbf4(void);
extern void thunk_thunk_FUN_0602c4fc(void);
extern void FUN_060265aa(void);
extern void FUN_06026884(void);
extern void FUN_06026914(void);
extern void FUN_0602835c(void);
extern void FUN_06028846(void);
extern void FUN_060288f8(void);
extern void FUN_06029516(void);
extern void FUN_0602a90e(void);
extern void FUN_0602bf32(void);
extern void scsp_cmd_flush(s32 a0, s32 a1);
extern void FUN_0602c920(void);
extern void FUN_0602cfe6(void);
extern void FUN_0602d316(void);
extern void FUN_0602de62(void);
extern void FUN_060306a2(void);
extern void FUN_06039f52(void);
extern void FUN_06039fba(void);
extern void FUN_0603dfe6(void);
extern void FUN_0603ed24(void);
extern void FUN_0603f7a4(void);
extern void FUN_0604152c(void);
extern void FUN_06041538(void);
extern void FUN_060416c4(void);
extern void FUN_06055fbc(void *dst, s32 val, u32 size);
extern void FUN_060aeb48(void);
extern void FUN_060af43c(void);
extern void FUN_060af984(void);
extern void FUN_060afb14(s32 a0);
extern void FUN_060afbd8(void);

typedef s32 (*poll_cb_t)(void);
typedef void (*void_cb_t)(void);

#define G_CB_3F28       (*(volatile void_cb_t *)0x06083F28)
#define G_CB_3F2C       (*(volatile void_cb_t *)0x06083F2C)
#define G_CB_3F30       (*(volatile poll_cb_t *)0x06083F30)
#define G_CB_3F34       (*(volatile poll_cb_t *)0x06083F34)

#define G_MAIN_MODE     (*(volatile s32 *)0x060A13CC)
#define G_PAD_HELD      (*(volatile u16 *)0x060A13D0)
#define G_PAD_TRIG      (*(volatile u16 *)0x060A13D2)
#define G_CNT_1418      (*(volatile u16 *)0x060A1418)
#define G_SUB_STATE     (*(volatile s32 *)0x060A141C)
#define G_FRAME_COUNTER (*(volatile s32 *)0x060A1424)
#define G_CNT_142C      (*(volatile u16 *)0x060A142C)
#define G_DBG_ENABLE_B8 (*(volatile s8 *)0x060BFBB8)
#define G_DBG_FLAG_B9   (*(volatile s8 *)0x060BFBB9)
#define G_DBG_FLAG_BA   (*(volatile s8 *)0x060BFBBA)

void FUN_060054f4(void)
{
    G_SUB_STATE = 0;

    while (G_MAIN_MODE == 2) {
        switch (G_SUB_STATE) {
        case 0:
            vdp2_disable_display();
            FUN_06055fbc((void *)0x0023E000, 0, 0x00025800UL);
            FUN_06006654((void *)0x0023E000, 0x00025800UL, 2);
            FUN_06055fbc((void *)0x0020E000, 0, 0x00030000UL);
            FUN_06006654((void *)0x0020E000, 0x00030000UL, 0);
            FUN_06007a80(0, 64, 0x7FFF);
            FUN_0601cd1c();
            FUN_0600e200();
            FUN_0600e61a();
            FUN_06005e20();
            sys_push_vblank_handlers((void *)0x06006412, (void *)0x06006438);
            FUN_06005fd0();
            FUN_06005fb6();
            FUN_06007be6(0);
            FUN_06039f52();
            FUN_0602cfe6();
            FUN_0604152c();
            G_SUB_STATE = 1;
            break;

        case 1:
            FUN_06026884();
            FUN_06009136();
            FUN_06055fbc((void *)0x0023E000, 0, 0x00025800UL);
            FUN_06006654((void *)0x0023E000, 0x00025800UL, 2);
            FUN_060265aa();
            FUN_06005a10();
            FUN_06005992();
            FUN_060af984();
            FUN_060060e0(0, 0, 0);
            FUN_06006106(0, 0, 0);
            FUN_0602bf32();
            FUN_0600b3d4();
            FUN_060afb14(1);
            FUN_06005dc0();
            FUN_060051ac();
            FUN_06005c98();
            FUN_0601a564();
            FUN_0600884c();
            FUN_0600e670();
            FUN_06026914();
            FUN_0601d746();
            FUN_06041538();
            FUN_0600ea06();
            FUN_0600ebb8();
            FUN_060afbd8();
            G_SUB_STATE = 2;
            break;

        case 2:
            while (G_CB_3F30() != 1) {
                FUN_060aeb48();
            }
            FUN_0602c920();
            G_CB_3F2C();
            while (G_CB_3F34() != 1) {
                FUN_060aeb48();
            }
            FUN_060afb14(1);
            FUN_06007a80(0, 48, 0x7FFF);
            FUN_0602835c();
            FUN_0601d74e();
            FUN_060091be();
            FUN_0602a90e();
            FUN_06006fe0();
            FUN_06008cce();
            FUN_06029516();
            FUN_0600ec38();
            FUN_06008008();
            FUN_060306a2();
            FUN_060af43c();
            FUN_0601b6fa();
            FUN_060afbd8();
            FUN_06006b20((void *)0x060BFBD6);
            G_CB_3F28();
            G_SUB_STATE = 3;
            break;

        case 3:
            FUN_060afb14(1);
            FUN_06029516();
            FUN_0601d280();
            FUN_06008100();
            FUN_06039fba();
            FUN_060306a2();
            FUN_0603f7a4();
            FUN_0603dfe6();
            FUN_0600e220();
            FUN_0601957e();
            FUN_060af43c();
            FUN_0601b6fa();
            FUN_060288f8();
            if ((G_DBG_FLAG_B9 & G_DBG_ENABLE_B8) != 0) {
                FUN_060064ac();
            }
            FUN_060afbd8();
            if (G_DBG_ENABLE_B8 != 0) {
                if ((G_PAD_HELD & 0x0800) != 0 && (G_PAD_TRIG & 0x0100) != 0) {
                    G_DBG_FLAG_B9 = (s8)(G_DBG_FLAG_B9 == 0);
                }
                if ((G_PAD_HELD & 0x0800) != 0 && (G_PAD_TRIG & 0x0400) != 0) {
                    G_DBG_FLAG_BA = (s8)(G_DBG_FLAG_BA == 0);
                    G_DBG_FLAG_B9 = 0;
                }
            }
            FUN_060193a2();
            break;

        case 4:
            G_CB_3F2C();
            while (G_CB_3F34() != 1) {
                FUN_060aeb48();
            }
            scsp_cmd_flush(0, 127);
            FUN_06028846();
            FUN_0601dbf4();
            thunk_thunk_FUN_0602c4fc();
            G_SUB_STATE = 1;
            break;

        default:
            break;
        }

        FUN_0602d316();
        FUN_060aeb48();
        if (G_DBG_ENABLE_B8 != 0) {
            G_CNT_142C = G_CNT_1418;
        }
        FUN_060416c4();
        FUN_0602de62();
        FUN_0603ed24();
        FUN_0601d43a();
        FUN_06007818();
        FUN_060043da();
        FUN_06004490();
        G_FRAME_COUNTER++;
    }
}
