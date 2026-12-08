/* ROM 0x060043DA */
// @func 0x060043DA DECOMPILED
#include "sh2.h"

extern s32 FUN_060b242e(u8 *);

/* The pool at 0x06004480/84/88/8C holds FUN_060b242e, then the *addresses*
 * 0x06056A44 and 0x06056A48 (two words holding pointers) and the address
 * 0x0600026C, which holds a function pointer (same vector table region as
 * FUN_0600ae10's 0x06000300/0x06000344).
 *
 * body: fill a 12-byte stack buffer with FUN_060b242e; if it reports success
 * and the type nibble (byte 0 & 15) is 6, clear the bytes reached through the
 * two pointers and tail-call the handler in 0x0600026C. */
void FUN_060043da(void)
{
    u8 buf[12];

    if (FUN_060b242e(buf) != 0)
        return;
    if (((u8)buf[0] & 15) != 6)
        return;

    *(vu8 *)(*(vu32 *)0x06056A44) = 0;
    *(vu8 *)(*(vu32 *)0x06056A48) = 0;
    (*(void (**)(void))(*(vu32 *)0x0600026C))();
}
