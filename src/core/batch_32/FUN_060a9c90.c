/* ROM 0x060A9C90 */
// @func 0x060A9C90 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b5cf4(u32 *stack_ptr);
extern u32 FUN_060b7c28(u32 arg1, u32 arg2);

#define G_060C0C79 (*(u8 *)0x060C0C79)
#define G_060C0C78 (*(u8 *)0x060C0C78)
#define G_060C0C74 (*(u32 *)0x060C0C74)
#define G_060C0C70 (*(u32 *)0x060C0C70)
#define G_060A9D48 (*(u16 *)0x060A9D48)

u32 FUN_060a9c90(void)
{
    u32 saved_r14;
    u32 pr;
    u32 saved_sr;
    u32 new_sr;
    u32 result;

    __asm__ volatile ("mov.l r14,@-r15" : : : "memory");
    __asm__ volatile ("sts.l pr,@-r15" : : : "memory");
    __asm__ volatile ("add #-4,r15" : : : "memory");

    __asm__ volatile ("stc sr,%0" : "=r"(saved_sr));
    saved_r14 = saved_sr & 0xF;

    new_sr = (saved_sr & G_060A9D48) | 0xF0;
    __asm__ volatile ("ldc %0,sr" : : "r"(new_sr));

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
    __asm__ volatile ("ldc %0,sr" : : "r"(new_sr));

    __asm__ volatile ("add #4,r15" : : : "memory");
    __asm__ volatile ("lds.l @r15+,pr" : : : "memory");
    __asm__ volatile ("mov.l @r15+,r14" : : : "memory");

    return result;
}
