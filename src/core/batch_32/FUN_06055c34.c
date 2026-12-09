/* ROM 0x06055C34 */
// @func 0x06055C34 DECOMPILED
#include "sh2.h"

/* Literal pool slot loaded in the bf delay slot; it holds the address of the
   HIGH_WORK_RAM handler table (0x06055C90). */
#define G_06055C44 (*(u32 *)0x06055C44)

/* Out-of-line path taken when the index is out of range. */
#define A_06055CD4 ((void (*)(void))0x06055CD4)

/* Dispatches through the HIGH_WORK_RAM handler table using index as a byte
   offset.  Offsets above 64 fall through to the out-of-line handler; otherwise
   control is transferred to the selected handler and never comes back. */
void FUN_06055c34(u32 index)
{
    u32 handler;

    if (index > 64u) {
        A_06055CD4();
        return;
    }

    handler = ((u32 *)G_06055C44)[index];
    ((void (*)(void))handler)();
}
