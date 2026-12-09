/* ROM 0x06019F08 */
// @func 0x06019F08 DECOMPILED
#include "sh2.h"

extern s32 FUN_0600d10c(u32 *param1, u32 param2, u32 param3);
extern void FUN_060b1ba8(u32 param1);

#define G_0609AB0B (*(u8 *)0x0609AB0B)
#define G_00040000 (*(u32 *)0x00040000)
#define G_00016A09 (*(u32 *)0x00016A09)

void FUN_06019f08(u32 *record)
{
    u32 type;
    u32 param3;
    u32 param2;
    u32 param1;
    s32 result;

    type = record[3];

    if (type == 3) {
        param2 = 0x00030000;
        param3 = 0x00030000;
    } else if (type == 4 || type == 5 || type == 6) {
        if (record[4] == 3) {
            param2 = 0x00030000;
            param3 = 0x00030000;
        } else {
            param2 = 0x00020000;
            param3 = 0x00020000;
        }
    } else if (type == 8) {
        param2 = 0;
        param3 = 0;
    } else {
        param2 = 0x00020000;
        param3 = 0x00020000;
    }

    if (G_0609AB0B != 0 && type != 16) {
        param3 = G_00040000;
        param2 = G_00040000;
    }

    param1 = record[10];
    result = FUN_0600d10c((u32 *)&record[11], param2, param3);

    if (result != 0) {
        FUN_060b1ba8(G_00016A09);
    }
}
