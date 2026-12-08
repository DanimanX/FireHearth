/* ROM 0x060B5810 */
// @func 0x060B5810 DECOMPILED
#include "sh2.h"

/* FUN_060b5770(p) fills the two words at p/p+4 and returns 0 on success. */
extern u32 FUN_060b5770(u32 p);
extern u32 FUN_060b546e(void);
extern u32 FUN_060b5638(u32 a, u32 b, u32 c);
extern u32 FUN_060ba1fc(u32 a, u32 b, u32 c);
extern void FUN_060b4954(u32 a);

/* Base of the block whose flag word sits at +0x00C4 (pool literal 0x060C46C8,
 * mov.w pool word 0x00C4 at 0x060B5890). */
#define P_060C46C8 (*(u32 *)0x060C46C8)

/* Reads a resource through a 16-byte frame: sp+0 keeps the argument,
 * FUN_060b5770(sp+4) fills the words at sp+4/sp+8 (it takes the address, not
 * a size), and the condition is on its *return* value in r13: 0 means success
 * and runs FUN_060b5638(FUN_060b546e(), sp+4, 0), whose result becomes the
 * object in r14; a non-zero return leaves r14 = 0.  If bit 0 of the flag word
 * at P_060C46C8+0xC4 is set and there is no object, the r13 value is returned
 * (`bra` + `mov r13,r0`).  Otherwise FUN_060ba1fc(r14, sp+0, sp+8) overwrites
 * sp+0, r14 is released through FUN_060b4954() when non-null and the reloaded
 * sp+0 is returned. */
u32 FUN_060b5810(u32 arg)
{
    u32 frame[4];
    u32 r13;
    u32 r14;

    frame[0] = arg;
    r13 = FUN_060b5770((u32)(frame + 1));
    if (r13 == 0) {
        u32 t = FUN_060b546e();

        r14 = FUN_060b5638(t, (u32)(frame + 1), 0);
    } else {
        r14 = 0;
    }
    if ((*(u32 *)(P_060C46C8 + 0x00C4) & 1) != 0 && r14 == 0)
        return r13;
    frame[0] = FUN_060ba1fc(r14, frame[0], frame[2]);
    if (r14 != 0)
        FUN_060b4954(r14);
    return frame[0];
}
