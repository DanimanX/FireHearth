/* ROM 0x060A9C90 */
// @func 0x060A9C90 DECOMPILED
#include "sh2.h"

extern void FUN_060b5cf4(u32 *out, u32 idx);
extern void FUN_060b7c28(u32 addr, u32 len);
extern int  _builtin_get_imask(void);
extern void _builtin_set_imask(int mask);

#define G_060C0C79 (*(u8 *)0x060C0C79)
#define G_060C0C78 (*(u8 *)0x060C0C78)
#define G_060C0C74 (*(u32 *)0x060C0C74)
#define G_060C0C70 (*(u32 *)0x060C0C70)

u32 FUN_060a9c90(void)
{
    int saved_imask;
    u32 local_var;

    saved_imask = _builtin_get_imask();
    _builtin_set_imask(15);

    if (G_060C0C79 != 1) {
        _builtin_set_imask(saved_imask);
        return 0;
    }
    if (G_060C0C78 == 0) {
        _builtin_set_imask(saved_imask);
        return 0;
    }

    FUN_060b5cf4(&local_var, 0);
    if (local_var == 1) {
        _builtin_set_imask(saved_imask);
        return 2;
    }

    FUN_060b7c28(G_060C0C70, G_060C0C74);
    _builtin_set_imask(saved_imask);
    return 0;
}
