/* ROM 0x0601DCD8 */
// @func 0x0601DCD8 DECOMPILED
#include "sh2.h"

extern u32 FUN_06015dce(u8 *p, u32 a, u32 b);

/* State fields of the object: the current animation id at +24 and the
 * sub-state block at +0xFC (source id), +0xFD (frame counter) and +0xFE
 * (mode).  The three displacements are mov.w pool words at 0x0601DDBE
 * (0x00FE), 0x0601DDC0 (0x00FC) and 0x0601DDC2 (0x00FD). */
#define B_ID(p)       (*(u8 *)((p) + 24))
#define B_MODE(p)     (*(u8 *)((p) + 0xFE))
#define B_SRC(p)      (*(u8 *)((p) + 0xFC))
#define B_FRAME(p)    (*(u8 *)((p) + 0xFD))

/* Animation state machine.  If the requested id already equals the current
 * one the mode is cleared and 1 is returned (idle).  Otherwise mode 0 starts
 * the sequence (store the id, clear the frame counter, set the mode to 1),
 * mode 1 continues it and any other mode returns 0.  In mode 1 a pending
 * request different from the current id is applied through
 * FUN_06015dce(obj, current_id, requested_id) once the frame counter (a
 * signed byte) has counted up to at least 1; the new id goes back to +24 and
 * the counter is cleared.  r5 is sign-extended (`exts.b`) for the compare
 * with the zero-extended byte field, while the +0xFC byte is loaded with
 * `mov.b` and therefore carries its own sign extension into the compare and
 * into the third call argument.  The counter is re-extended with `exts.b`
 * after the increment, so 127 wraps to -128 and returns 0. */
s32 FUN_0601dcd8(u8 *p, u32 id)
{
    s32 want = (s8)id;
    s32 frame;

    if ((s32)(u8)B_ID(p) == want) {
        B_MODE(p) = 0;
        return 1;
    }
    if (B_MODE(p) == 0) {
        B_SRC(p) = (u8)id;
        B_FRAME(p) = 0;
        B_MODE(p) = 1;
    } else if (B_MODE(p) != 1) {
        return 0;
    }
    if ((s32)(s8)B_SRC(p) == (s32)(u8)B_ID(p))
        return 0;
    frame = (s8)B_FRAME(p) + 1;
    B_FRAME(p) = (u8)frame;
    if ((s32)(s8)(u8)frame < 1)
        return 0;
    B_ID(p) = (u8)FUN_06015dce(p, (u32)(u8)B_ID(p), (u32)(s32)(s8)B_SRC(p));
    B_FRAME(p) = 0;
    return 0;
}
