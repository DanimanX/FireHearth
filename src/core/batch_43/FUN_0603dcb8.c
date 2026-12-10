/* ROM 0x0603DCB8 */
// @func 0x0603DCB8 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(s32 x, s32 y, s32 id);
extern void FUN_060b0514(s32 z_val, s32 dir, s32 draw_mode, u32 color,
                         s32 char_no, const s16 *xy, u32 gouraud_no);

void FUN_0603dcb8(void)
{
    u8 *counts;
    s16 *base_x;
    s16 *base_y;
    s32 i;
    s32 x_off;
    s16 xy[2];
    s32 char_no;

    counts = (u8 *)0x060BFC42;
    base_x = (s16 *)0x060A4D56;
    base_y = (s16 *)0x060A4D58;

    x_off = 0;
    for (i = 0; i < 7; i++) {
        if (counts[i] > 0) {
            FUN_0603bdbc((s32)(*base_x) + x_off + 16, (s32)(*base_y) + 16, 60 + i);
            xy[0] = (s16)(*base_x + (s16)x_off + 32);
            xy[1] = (s16)(*base_y + 32);
            char_no = (s32)(*(s16 *)0x060A48EC) + (s32)counts[i] + 34;
            FUN_060b0514(959, 0, 128, 0x0000FFFFU, char_no, xy, 0x0000FFFFU);
        }
        x_off += 32;
    }
}
