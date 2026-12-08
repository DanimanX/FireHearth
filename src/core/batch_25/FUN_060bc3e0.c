/* ROM 0x060BC3E0 */
// @func 0x060BC3E0 DECOMPILED
#include "sh2.h"

extern void FUN_060bc7be(u32 a, u32 b, u32 c);
extern void FUN_060bce22(u32 a);
extern s32 FUN_060bcc5c(u32 a);
extern s32 FUN_060bc818(u32 a);

/* Pointer slot in High Work RAM (pool literal 0x060C47F8); the byte array it
 * points at holds one state per index. */
#define P_060C47F8 (*(u32 *)0x060C47F8)

/* Runs one of the 24 slots.  Out-of-range indices (signed compare against 0
 * and 24) return -6, a slot whose byte is not 1 returns -7.  Then the slot
 * is armed with FUN_060bc7be(idx, 0, 0xFFFF) and the timeout 0x00030000 is
 * loaded (`mov.l` literal at 0x060BC464) before the first FUN_060bcc5c()
 * call.  The polling loop passes the previous result back in r4 (the value is
 * kept in r4 by the `mov r0,r4` in the bf/s delay slot), returns -12 on a 3
 * and -16 on a 2, and stops as soon as FUN_060bc818(idx) reports 1.  The
 * epilogue re-arms with FUN_060bce22(0), clears the slot byte and returns 0. */
s32 FUN_060bc3e0(u32 idx)
{
    u32 t;
    s32 r;

    if ((s32)idx < 0 || (s32)idx >= 24)
        return -6;
    if (((u8 *)P_060C47F8)[idx] != 1)
        return -7;
    FUN_060bc7be(idx, 0, 0xFFFF);
    FUN_060bce22(0x00030000);
    t = 0x00030000;
    for (;;) {
        r = FUN_060bcc5c(t);
        if (r == 3)
            return -12;
        if (r == 2)
            return -16;
        if (FUN_060bc818(idx) == 1)
            break;
        t = (u32)r;
    }
    FUN_060bce22(0);
    ((u8 *)P_060C47F8)[idx] = 0;
    return 0;
}
