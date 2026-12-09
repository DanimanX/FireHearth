/* ROM 0x06004B74 */
// @func 0x06004b74 DECOMPILED
#include "sh2.h"

/* Base of the four-byte slot table written by this routine. */
#define SLOT_TABLE_060A6CE8   ((u32 *)0x060A6CE8)
/* Byte counter in high work RAM that is bumped twice per call. */
#define COUNTER_0607AF8C      (*(u8 *)0x0607AF8C)
/* Hardware register whose low bits are cleared each call. */
#define REGISTER_25F80000     (*(u16 *)0x25F80000)
/* Work RAM copy of the masked register value. */
#define MIRROR_060C262C       (*(u16 *)0x060C262C)
/* Mask applied to the hardware register. */
#define REGISTER_MASK_06004C30 (*(u16 *)0x06004C30)

/* Bumps the work RAM counter twice, tagging the slot it points at with a
   BIOS-style tag each time, and clears the masked bits of a hardware
   register while mirroring the result into work RAM. */
void FUN_06004b74(void)
{
    u8  counter;
    u32 slot_index;
    u16 masked_value;

    counter = COUNTER_0607AF8C;
    counter = counter + 1;
    COUNTER_0607AF8C = counter;

    slot_index = (counter - 1) & 0xFF;
    SLOT_TABLE_060A6CE8[slot_index] = 0x000101F9;

    masked_value = REGISTER_25F80000;
    masked_value &= REGISTER_MASK_06004C30;
    REGISTER_25F80000 = masked_value;
    MIRROR_060C262C = masked_value;

    counter = counter + 1;
    COUNTER_0607AF8C = counter;

    slot_index = (counter - 1) & 0xFF;
    SLOT_TABLE_060A6CE8[slot_index] = 0x000101FD;
}
