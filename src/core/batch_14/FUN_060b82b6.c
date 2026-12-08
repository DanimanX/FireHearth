/* ROM 0x060B82B6 */
// @func 0x060B82B6 DECOMPILED
#include "sh2.h"

extern void FUN_060b8198(void *);

/* Pumps the subsystem behind *handle while its pending word is non-zero.
 * The word is addressed as ((*handle)+0x34)+0xA0: 0x34 is held in a register
 * and 0xA0 comes from the literal pool because 0xA0 does not fit the signed
 * 8-bit `mov #imm`.
 *   mov r4,r13 / mov.l @r13,r4 / add #52,r12 ... loop: mov.w 0xA0,r0 /
 *   mov.l @(r0,r12),r0 / tst / bf loop with r4 = r13 restored in the delay
 *   slot, i.e. FUN_060b8198 receives the handle, not the object. */
void FUN_060b82b6(void **handle)
{
    u8 *obj = (u8 *)*handle;

    while (*(volatile u32 *)(obj + 0x34 + 0xa0) != 0)
        FUN_060b8198(handle);
}
