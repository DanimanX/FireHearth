/* ROM 0x060AA95C */
// @func 0x060AA95C DECOMPILED
#include "sh2.h"

#define G_060C0CB0 (*(u32 *)0x060C0CB0)
#define G_060C0CAC (*(u32 *)0x060C0CAC)
#define G_060C0CE8 (*(u32 *)0x060C0CE8)
#define G_060C0CE4 (*(u32 *)0x060C0CE4)
#define G_060C0CA4 (*(u32 *)0x060C0CA4)
#define G_060C0CFC (*(u32 *)0x060C0CFC)

extern u32 FUN_060aa9a6(u32 *work_pointers);

/* Collects six work-RAM pointers into a local table, runs the worker on it
   and, when the worker reports a zero status byte, runs it once more. */
u32 FUN_060aa95c(void)
{
    u32 *work_pointers[6];
    u32 status;
    u32 status_byte;

    work_pointers[0] = (u32 *)G_060C0CB0;
    work_pointers[1] = (u32 *)G_060C0CAC;
    work_pointers[2] = (u32 *)G_060C0CE8;
    work_pointers[3] = (u32 *)G_060C0CE4;
    work_pointers[4] = (u32 *)G_060C0CA4;
    work_pointers[5] = (u32 *)G_060C0CFC;

    status = FUN_060aa9a6((u32 *)work_pointers);
    status_byte = status & 0xFFu;

    if (status_byte != 0u)
        return status_byte;

    return FUN_060aa9a6((u32 *)work_pointers);
}
