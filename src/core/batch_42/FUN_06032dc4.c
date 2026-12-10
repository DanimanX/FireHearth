/* ROM 0x06032DC4 */
// @func 0x06032DC4 DECOMPILED
#include "sh2.h"

extern void FUN_060338a8(void);
extern void FUN_06006b20(u32 ptr);
extern void FUN_060aeb48(void);
extern void vdp2_enable_display(void);
extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void FUN_060341b8(void);
extern void FUN_06034846(void);
extern void FUN_0602c818(void);
extern void FUN_0602bf8e(s32 track);
extern void scsp_cmd_dispatch(s32 arg0, s32 arg1);
extern void vdp2_disable_display(void);

/* Sound test menu loop: copies the 35-entry (70-byte) sound table from
 * 0x060A8B0E, logs entry/exit markers, writes "SOUND", and polls controller
 * input at 0x060A13D2 to play/stop tracks until exiting. */
void FUN_06032dc4(void)
{
    s8 tbl[70];
    s32 i;
    u8 idx;
    u16 pad;
    s16 state;
    s16 sel;

    for (i = 0; i < 70; i++) {
        tbl[i] = *(s8 *)(0x060A8B0E + (u32)i);
    }

    *(s16 *)0x06074430 = 0x035A;
    idx = *(u8 *)0x0607AF8C;
    *(u8 *)0x0607AF8C = (u8)(idx + 1);
    *(u32 *)(0x060A6CE8 + ((u32)idx << 2)) = 0x0002035A;

    FUN_060338a8();

    *(s8 *)(0x060BFBCC + 10) = 83; /* 'S' */
    *(s8 *)(0x060BFBCC + 11) = 79; /* 'O' */
    *(s8 *)(0x060BFBCC + 12) = 85; /* 'U' */
    *(s8 *)(0x060BFBCC + 13) = 78; /* 'N' */
    *(s8 *)(0x060BFBCC + 14) = 68; /* 'D' */
    *(s8 *)(0x060BFBCC + 15) = 0;

    FUN_06006b20(0x060A8B08);

    *(s16 *)0x060A49EE = 1;
    FUN_060aeb48();
    vdp2_enable_display();

    do {
        FUN_060043da();
        FUN_06004490();
        FUN_060341b8();
        FUN_06034846();

        pad = *(u16 *)0x060A13D2;
        if ((pad & 64) != 0 || (pad & 32) != 0) {
            state = *(s16 *)0x060A49EE;
            if (state == 0) {
                FUN_0602c818();
                sel = *(s16 *)0x060A49EC;
                FUN_0602bf8e((s32)tbl[(s32)sel * 2]);
                sel = *(s16 *)0x060A49EC;
                scsp_cmd_dispatch((s32)tbl[(s32)sel * 2 + 1], 0);
            } else if (state == 1) {
                sel = *(s16 *)0x060A49EC;
                FUN_0602bf8e((s32)tbl[(s32)sel * 2]);
                sel = *(s16 *)0x060A49EC;
                scsp_cmd_dispatch((s32)tbl[(s32)sel * 2 + 1], 0);
                *(s16 *)0x060A49EE = 0;
            }
        }

        if ((*(u16 *)0x060A13D2 & 16) != 0) {
            state = *(s16 *)0x060A49EE;
            if (state == 0) {
                FUN_0602c818();
                *(s16 *)0x060A49EE = 1;
            } else if (state == 1) {
                *(s16 *)0x060A49EE = 2;
            }
        }
    } while (*(s16 *)0x060A49EE < 2);

    vdp2_disable_display();

    *(s16 *)0x06074430 = 0x0386;
    idx = *(u8 *)0x0607AF8C;
    *(u8 *)0x0607AF8C = (u8)(idx + 1);
    *(u32 *)(0x060A6CE8 + ((u32)idx << 2)) = 0x00020386;
}
