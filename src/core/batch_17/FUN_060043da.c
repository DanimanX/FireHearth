/* ROM 0x060043DA */
// @func 0x060043DA DECOMPILED
#include "sh2.h"

extern s32 FUN_060b242e(u8 *);

/* The pool at 0x06004480/84/88/8C holds FUN_060b242e, then the *addresses*
 * 0x06056A44 and 0x06056A48 (two words holding pointers) and the address
 * 0x0600026C, which holds a function pointer (BIOS reset/multiplayer vector).
 *
 * body: fill a 12-byte stack buffer with FUN_060b242e (CDC_GetCurStat); if it
 * reports success and the status nibble (byte 0 & 15) is 6 (tray open), clear
 * the bytes reached through the two pointers and call the handler stored at
 * 0x0600026C (`mov.l @r0,r2; jsr @r2`, single dereference). */
void FUN_060043da(void)
{
    u8 buf[12];

    if (FUN_060b242e(buf) != 0)
        return;
    if ((buf[0] & 15) != 6)
        return;

    *(u8 *)(*(u32 *)0x06056A44) = 0;
    *(u8 *)(*(u32 *)0x06056A48) = 0;
    (*(void (**)(void))0x0600026C)();
}
