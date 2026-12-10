/* ROM 0x060A9C90 */
// @func 0x060A9C90 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b5cf4(u32 *stack_ptr);
extern u32 FUN_060b7c28(u32 arg1, u32 arg2);
extern u32 get_sr(void);     /* SH-2: stc sr,r0 */
extern void set_sr(u32 val); /* SH-2: ldc r4,sr */

#define G_060C0C79 (*(u8 *)0x060C0C79)
#define G_060C0C78 (*(u8 *)0x060C0C78)
#define G_060C0C74 (*(u32 *)0x060C0C74)
#define G_060C0C70 (*(u32 *)0x060C0C70)
#define G_060A9D48 (*(u16 *)0x060A9D48)

u32 FUN_060a9c90(void)
{
    u32 saved_r14;
    u32 saved_sr;
    u32 new_sr;
    u32 result;

    saved_sr = get_sr();
    saved_r14 = saved_sr & 0xF;

    new_sr = (saved_sr & G_060A9D48) | 0xF0;
    set_sr(new_sr);

    if (G_060C0C79 == 1) {
        result = 0;
    } else if (G_060C0C78 != 0) {
        result = FUN_060b5cf4((u32 *)(void *)0);
        if (result == 1) {
            result = 2;
        } else {
            result = FUN_060b7c28(G_060C0C74, G_060C0C70);
            result = 0;
        }
    } else {
        result = 0;
    }

    new_sr = (saved_sr & G_060A9D48) | (saved_r14 << 4);
    set_sr(new_sr);

    return result;
}
