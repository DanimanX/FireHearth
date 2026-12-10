/* ROM 0x060B2B9E */
// @func 0x060B2B9E DECOMPILED
#include "sh2.h"

extern u8 FUN_060b391e(void);

/* Pointer slot in High Work RAM (pool literal 0x060C46C0); the service
 * status word is read from the slot itself. */
#define P_060C46C0 (*(u32 *)0x060C46C0)

/* The routine saves the interrupt mask with `stc sr` / `shlr2;shlr2;and #15`
 * and raises it to 15 with `and 0xFF0F` + `or #240`; the mask word 0xFF0F is
 * the mov.w pool word at 0x060B2BE0.  SH-2 status register access:
 * get_sr() executes `stc sr, r0`; set_sr(v) executes `ldc r4, sr`. */
extern u32 get_sr(void);
extern void set_sr(u32 v);

/* Queues a byte command.  The byte arrives in r4 and is spilled to the stack
 * before the mask is raised.  When FUN_060b391e() returns non-zero (u8 test)
 * the byte is written to ((u32 *)P_060C46C0)[0] + 2, the 16-bit word 0x8300
 * is stored at the base of that block (mov.l pool literal 0x00008300 at
 * 0x060B2C9C) and the routine returns 0; an empty queue returns 1.  The
 * saved mask is restored in both paths, `(sr & 0xFF0F) | (saved << 4)`. */
s32 FUN_060b2b9e(u32 cmd)
{
    u32 saved = (get_sr() >> 4) & 15;
    u32 byte = cmd & 0xFF;
    u32 r;
    u32 *pp;

    set_sr((get_sr() & 0xFF0F) | 0x00F0);
    r = FUN_060b391e();
    if ((u8)r == 0) {
        set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));
        return 1;
    }
    pp = (u32 *)P_060C46C0;
    ((u8 *)*pp)[2] = (u8)byte;
    pp = (u32 *)P_060C46C0;
    *(u16 *)pp = 0x8300;
    set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));
    return 0;
}
