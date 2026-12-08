/* ROM 0x060BCE2A */
// @func 0x060BCE2A DECOMPILED
#include "sh2.h"

extern void FUN_060bce22(u32 v);
extern s32  FUN_060bcc5c(void);

/* Configures the 0x00030000 region, then polls FUN_060bcc5c until it
 * returns something other than 1, programs 0 and returns the last poll
 * result.
 *
 * NOTE: config/symbols.txt gives this function 0x28 bytes, which cuts it at
 * the delay slot of the final `bsr` (0x060BCE52). The epilogue
 * (`mov r14,r0` / `lds.l @r15+,pr` / `rts` / pop r14) sits at
 * 0x060BCE54..0x060BCE5A and is part of this routine; the words
 * 0x060BCE46..0x060BCE4F are the literal pool, not code. */
s32 FUN_060bce2a(void)
{
    s32 r;

    FUN_060bce22(0x00030000);
    do {
        r = FUN_060bcc5c();
    } while (r == 1);
    FUN_060bce22(0);
    return r;
}
