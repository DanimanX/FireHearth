/* ROM 0x0602D184 */
// @func 0x0602D184 DECOMPILED
#include "sh2.h"

extern void FUN_060b4954(u32 handle);
extern u8 FUN_060b34be(u8 *cmd);
extern s32 FUN_06006b28(void *info, u8 *name);
extern u32 FUN_060b48c4(s32 fid);
extern void FUN_06006e04(void *err, u8 *name);
extern void FUN_060b4ae8(u32 handle, s32 *sect_size, s32 *num_sects, s32 *rem_bytes);
extern void FUN_060b4e82(u32 handle, s32 sect_size);
extern void FUN_060b51fa(u32 handle, s32 mode);
extern void FUN_0602d148(void);

#define G_060A4920 (*(volatile u32 *)0x060A4920)
#define G_060A4924 (*(volatile u8 *)0x060A4924)
#define G_0609E1BC (*(volatile s32 *)0x0609E1BC)
#define G_060A7E48 ((u8 *)0x060A7E48)
#define G_2609D158 ((volatile u8 *)0x2609D158)

void FUN_0602d184(u16 arg0, u8 arg1, u8 arg2)
{
    s32 sect_size;
    s32 num_sects;
    s32 rem_bytes;
    u8 dir_info[4];
    u8 cmd[10];
    s32 i;
    u32 num;
    s32 fid;
    u32 handle;
    s32 total;

    if (G_060A4920 != 0) {
        FUN_060b4954(G_060A4920);
        G_060A4920 = 0;
    }

    G_2609D158[8] = arg1;
    G_2609D158[9] = arg1;
    G_2609D158[10] = 1;

    cmd[0] = 6;
    cmd[1] = 7;
    cmd[2] = arg2;
    cmd[3] = 0;
    *(u16 *)(cmd + 4) = 0x7800;
    cmd[6] = 2;
    cmd[7] = 0;
    cmd[8] = 2;
    cmd[9] = 0;

    for (i = 0; i < 100; i++) {
        if (FUN_060b34be(cmd) == 0) {
            break;
        }
    }

    num = (u32)arg0 + 1;
    G_060A7E48[4] = (u8)((num / 1000) + '0');
    G_060A7E48[5] = (u8)(((num / 100) % 10) + '0');
    G_060A7E48[6] = (u8)(((num % 100) / 10) + '0');
    G_060A7E48[7] = (u8)((num % 10) + '0');

    fid = FUN_06006b28(dir_info, G_060A7E48);
    if (fid < 0) {
        G_060A4924 = 1;
        return;
    }

    handle = FUN_060b48c4(fid);
    G_060A4920 = handle;
    if (handle == 0) {
        FUN_06006e04((void *)0x060A7E20, G_060A7E48);
    }

    FUN_060b4ae8(G_060A4920, &sect_size, &num_sects, &rem_bytes);
    FUN_060b4e82(G_060A4920, sect_size);
    FUN_060b51fa(G_060A4920, 1);

    *(volatile u32 *)(G_2609D158 + 0) = 0;
    total = sect_size * (num_sects - 1) + rem_bytes;
    G_0609E1BC = total;
    *(volatile s32 *)(G_2609D158 + 4) = total;

    FUN_0602d148();
    G_060A4924 = 0;
}
