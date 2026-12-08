/* ROM 0x060B7C68 */
// @func 0x060B7C68 DECOMPILED
#include "sh2.h"

#define G_060C5570 (*(volatile u32 *)0x060C5570)
#define G_060C5574 (*(volatile u32 *)0x060C5574)
#define G_060C5578 (*(volatile u32 *)0x060C5578)

/* Stores the argument, then, if a callback has been installed at
 * 0x060C5574, tail-calls it as cb(*(u32 *)0x060C5578, argument). */
void FUN_060b7c68(u32 arg)
{
    G_060C5570 = arg;
    if (G_060C5574 != 0)
        ((void (*)(u32, u32))G_060C5574)(G_060C5578, arg);
}
