/* ROM 0x060BA1FC */
// @func 0x060BA1FC DECOMPILED
#include "sh2.h"

/* FUN_060B4B4C takes five arguments: r4..r7 plus one stacked word at
 * sp+0 (`mov.l r3,@-r15` pushes the frame pointer of the status local, so it
 * is the 5th argument). FUN_060B4E82(a, d) sets up and returns a status. */
extern u32 gfs_get_file_info(u32 a, u32 b, u32 c, u32 d, u32 *out);
extern u32 FUN_060b4e82(u32 a, u32 d);
extern u32 FUN_060ba3a0(u32 a, u32 b, u32 c);
extern u32 FUN_060ba40e(u32 a, u32 b, u32 c);

/* Opens an object and dispatches it to one of the two per-kind starts.
 *
 *   if (a != 0) {                          (`tst r14,r14`, `bt/s` with
 *                                           `mov r5,r13` in the delay slot)
 *       gfs_get_file_info(a, 0, 0, 0, &status); (r5 = r6 = r7 = 0, the frame
 *                                           pointer pushed as argument 5)
 *       if ((status & 0x80) == 0)          (`mov.l @r15,r0`, `tst #128,r0`)
 *           return -6;                     (`mov #-6,r0` in the bra delay
 *                                           slot)
 *       r = FUN_060b4e82(a, d);            (r5 = *(u32 *)(sp+4), the saved
 *                                           third argument)
 *       if (r != 0) return r;
 *   }
 *   if (desc[0] == 0)                      (`mov.l @r13,r0`, r13 = the
 *                                           second argument)
 *       return FUN_060ba3a0(a, desc[2], desc[1]);
 *   return FUN_060ba40e(a, desc[2], desc[1]);
 *                                          (r5 = *(u32 *)(r13+8) = desc[2],
 *                                           r6 = *(u32 *)(r13+4) = desc[1])
 * The status local at sp+0 is uninitialised in this frame; only a write by
 * gfs_get_file_info makes it meaningful, exactly as in the original. */
u32 FUN_060ba1fc(u32 a, u32 *desc, u32 d)
{
    u32 status;
    u32 r;

    if (a != 0) {
        gfs_get_file_info(a, 0, 0, 0, &status);
        if ((status & 0x80) == 0)
            return 0xFFFFFFFAu;             /* -6 */
        r = FUN_060b4e82(a, d);
        if (r != 0)
            return r;
    }

    if (desc[0] == 0)
        return FUN_060ba3a0(a, desc[2], desc[1]);
    return FUN_060ba40e(a, desc[2], desc[1]);
}
