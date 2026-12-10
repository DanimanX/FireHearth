/* ROM 0x06004C60 */
// @func 0x06004C60 DECOMPILED
#include "sh2.h"

#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_06083F24 (*(u32 *)0x06083F24)
#define G_060A13D8 (*(u32 *)0x060A13D8)

#define CALL_BIOS_06000344 (*(void (**)(s32, s32, s32))0x06000344)
#define CALL_BIOS_06000300 (*(void (**)(s32, s32, s32))0x06000300)
extern void FUN_060a9d64(s32, s32, s32);
extern void FUN_06055fbc(s32, s32, s32);
extern void FUN_06006654(s32, s32, s32);
extern void FUN_060067cc(s32, s32, s32);
extern void FUN_0602bc70(s32, s32, s32);
extern void mkr_rand_seed(s32, s32, s32);
extern void FUN_06031064(s32, s32, s32);

void FUN_06004c60(void)
{
    u32 *cmd_table = &G_060A6CE8;
    u8 *cmd_counter = &G_0607AF8C;
    u32 cmd_index;
    u32 *flag_ptr;
    u32 cmd_val;

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010246;

    flag_ptr = &G_06083F24;
    if (*flag_ptr != 0) {
        goto skip_init;
    }

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001024A;
    CALL_BIOS_06000344(-1, 0, 0);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001024C;
    CALL_BIOS_06000300(65, 0, 0);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001024E;
    cmd_val = 0x00010253;

    do {
        flag_ptr = &G_06083F24;
        if (*flag_ptr == 0) {
            G_0607AF8C = (u8)(G_0607AF8C + 1);
            cmd_index = (u32)G_0607AF8C;
            cmd_table[cmd_index] = 0x00010256;
            FUN_060a9d64(3, 2, G_060A13D8);
            G_0607AF8C = (u8)(G_0607AF8C + 1);
            cmd_index = (u32)G_0607AF8C;
            cmd_table[cmd_index] = 0x00010258;
        } else {
            G_0607AF8C = (u8)(G_0607AF8C + 1);
            cmd_index = (u32)G_0607AF8C;
            cmd_table[cmd_index] = cmd_val;
        }
    } while (*flag_ptr != 0);

skip_init:
    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001026C;
    FUN_06055fbc(0x0023E000, 0, 0x00025800);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001026E;
    FUN_06006654(0x0023E000, 0, 0x00025800);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010270;
    cmd_table[cmd_index + 1] = 0x00010272;
    FUN_06055fbc(0x0020E000, 0, 0x00030000);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010274;
    FUN_06006654(0x0020E000, 0, 0x00030000);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010276;
    cmd_table[cmd_index + 1] = 0x00010279;
    FUN_06055fbc(0x060E8000, 0, 0x00018000);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001027B;
    FUN_06006654(0x060E8000, 0, 0x00018000);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001027D;
    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010281;
    FUN_060067cc(0, 0, 1);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010283;
    FUN_0602bc70(0, 0, 0);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x00010287;
    mkr_rand_seed(0, 0, (s32)0xAA55AA55);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001028B;
    FUN_06031064(0, 0, 0);

    G_0607AF8C = (u8)(G_0607AF8C + 1);
    cmd_index = (u32)G_0607AF8C;
    cmd_table[cmd_index] = 0x0001028E;
}
