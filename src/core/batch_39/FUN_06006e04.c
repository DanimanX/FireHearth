/* ROM 0x06006E04 */
// @func 0x06006E04 DECOMPILED
#include "sh2.h"

extern void FUN_060b52c0(u32 *info);
extern void FUN_06042e00(u32 fmt, ...);
extern void FUN_06042e04(void);

void FUN_06006e04(u32 msg, u32 detail)
{
    u32 info[3];
    s32 err;
    u32 name_ptr;

    FUN_060b52c0(info);

    if (detail != 0) {
        FUN_06042e00(0x060A7288, msg, detail);
    } else {
        FUN_06042e00(0x060A7290, msg);
    }

    FUN_06042e00(0x060A7294, info[2]);

    err = -(s32)info[2];
    if (err > 0 && err < 25) {
        FUN_06042e00(((u32 *)0x06057AFC)[err]);
    }

    name_ptr = 0x0608F090;
    if (name_ptr == 0) {
        name_ptr = 0x060A72BC;
    }
    FUN_06042e00(0x060A72A4, name_ptr);
    FUN_06042e04();
}
