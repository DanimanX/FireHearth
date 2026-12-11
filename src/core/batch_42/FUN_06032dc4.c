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
struct sound_entry {
    s8 track;
    s8 cmd;
};

struct sound_table {
    struct sound_entry entries[35];
};

void FUN_06032dc4(void)
{
    struct sound_table tbl;
    s8 *str;

    tbl = *(struct sound_table *)0x060A8B0E;

    *(s16 *)0x06074430 = 0x035A;
    ((u32 *)0x060A6CE8)[(*(u8 *)0x0607AF8C)++] = 0x0002035A;

    FUN_060338a8();

    str = (s8 *)0x060BFBCC;
    str[10] = 'S';
    str[11] = 'O';
    str[12] = 'U';
    str[13] = 'N';
    str[14] = 'D';
    str[15] = 0;

    FUN_06006b20(0x060A8B08);

    *(s16 *)0x060A49EE = 1;
    FUN_060aeb48();
    vdp2_enable_display();

    do {
        FUN_060043da();
        FUN_06004490();
        FUN_060341b8();
        FUN_06034846();

        if ((*(u16 *)0x060A13D2 & 64) != 0 || (*(u16 *)0x060A13D2 & 32) != 0) {
            switch (*(s16 *)0x060A49EE) {
            case 0:
                FUN_0602c818();
                FUN_0602bf8e((s32)tbl.entries[*(s16 *)0x060A49EC].track);
                scsp_cmd_dispatch((s32)tbl.entries[*(s16 *)0x060A49EC].cmd, 0);
                break;
            case 1:
                FUN_0602bf8e((s32)tbl.entries[*(s16 *)0x060A49EC].track);
                scsp_cmd_dispatch((s32)tbl.entries[*(s16 *)0x060A49EC].cmd, 0);
                *(s16 *)0x060A49EE = 0;
                break;
            }
        }

        if ((*(u16 *)0x060A13D2 & 16) != 0) {
            switch (*(s16 *)0x060A49EE) {
            case 0:
                FUN_0602c818();
                *(s16 *)0x060A49EE = 1;
                break;
            case 1:
                *(s16 *)0x060A49EE = 2;
                break;
            }
        }
    } while (*(s16 *)0x060A49EE < 2);

    vdp2_disable_display();

    *(s16 *)0x06074430 = 0x0386;
    ((u32 *)0x060A6CE8)[(*(u8 *)0x0607AF8C)++] = 0x00020386;
}
