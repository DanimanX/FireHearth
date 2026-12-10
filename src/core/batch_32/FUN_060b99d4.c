/* ROM 0x060B99D4 */
// @func 0x060B99D4 DECOMPILED
#include "sh2.h"

#define G_060B9A74 (*(u16 *)0x060B9A74)
#define G_060B9A76 (*(u16 *)0x060B9A76)

extern u32 FUN_060b998c(void);
extern u32 get_sr(void);
extern void set_sr(u32 status);

/* Loads the object pointer from the argument, switches the status register to
   the stack area selected by bits 4-7 = 0xF, calls FUN_060b998c, stores the
   returned value at offset 52 + G_060B9A76 of that object, then restores the
   previous stack-area selection. */
void FUN_060b99d4(u32 **object_slot)
{
    u32 object;
    u32 object_plus_52;
    u32 saved_stack_bits;
    u32 status;
    u32 result;

    object = (u32)*object_slot;
    object_plus_52 = object + 52;

    status = get_sr();
    saved_stack_bits = (status >> 4) & 15;
    set_sr((status & G_060B9A74) | 240);

    result = FUN_060b998c();

    *(u32 *)(object_plus_52 + G_060B9A76) = result;

    status = get_sr();
    set_sr((saved_stack_bits << 4) | (status & G_060B9A74));
}
