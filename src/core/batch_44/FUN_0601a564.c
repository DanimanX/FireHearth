/* ROM 0x0601A564 */
// @func 0x0601A564 DECOMPILED
#include "sh2.h"

extern void FUN_060af756(u16 idx, s32 unk, u16 vram_off, s32 w, s32 h, u8 *data);

#define G_STR_BUF   ((volatile s8 *)0x060A77C0)
#define G_FONT_DATA ((const u8 *)0x0607AF8D)
#define G_CHAR_IDX  (*(volatile u16 *)0x060A1432)
#define G_START_IDX (*(volatile u16 *)0x0609AC38)

void FUN_0601a564(void)
{
    u8 tile[32];
    volatile s8 *str;
    const u8 *glyph;
    u8 *dst;
    s32 row;
    s32 bit;
    u8 px;
    u16 idx;

    G_START_IDX = G_CHAR_IDX;

    for (str = G_STR_BUF; *str != 0; str++) {
        glyph = G_FONT_DATA + (((s32)*str - 32) << 3);
        dst = tile;

        for (row = 8; row > 0; row--) {
            for (bit = 7; bit >= 0; bit--) {
                px = ((*glyph) & (1 << bit)) ? 7 : 0;
                if (bit & 1) {
                    *dst = (u8)(px << 4);
                } else {
                    *dst = (u8)(*dst | (px & 0x0F));
                    dst++;
                }
            }
            glyph++;
        }

        idx = G_CHAR_IDX;
        G_CHAR_IDX = (u16)(idx + 1);
        FUN_060af756(idx, 0, 0x53D0, 8, 8, tile);
    }
}
