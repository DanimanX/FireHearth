/* ROM 0x060BF7D8 */
// @func 0x060BF7D8 DECOMPILED
#include "sh2.h"

extern int  get_imask(void);
extern void set_imask(int mask);
extern void FUN_060bf390(s32 count);
extern void FUN_060bf4ac(volatile u8 *dst, const u8 *src, s32 len);

/* Submits a 3-byte SCSP command (opcode 0x86) to the sound command block for
 * the given handle, polling until the command byte clears while managing
 * interrupt masking around SCSP RAM accesses. */
void FUN_060bf7d8(u8 **handle_ptr)
{
    u8 *handle;
    int old_imask;
    volatile u8 *cmd;
    u8 buf[4];

    handle = *handle_ptr;
    if (*(u32 *)(handle + 52 + 108) == 0) {
        return;
    }

    old_imask = get_imask();
    set_imask(15);

    cmd = (volatile u8 *)(0x25A00000u + *(volatile u32 *)0x25A00404u + (*(u32 *)(handle + 24) << 4));

    while (*cmd != 0) {
        set_imask(old_imask);
        FUN_060bf390(100);
        set_imask(15);
    }

    buf[2] = (u8)(*(u32 *)(handle + 28) & 7u);
    FUN_060bf4ac(cmd, buf, 3);
    *cmd = 0x86u;

    set_imask(old_imask);
}
