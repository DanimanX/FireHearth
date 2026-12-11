/* Translation unit tu_060421e8 (0x060421E8..0x06042338, 336 bytes)
 *
 * 8x8 bitmap text box renderer in VDP1 VRAM: initialize a text box sprite,
 * draw a single character (handling '\n' and 0x10..0x1F color codes), and
 * print a NUL-terminated string.
 */
#include "sh2.h"

extern void FUN_060af756(void);
extern void FUN_060afa2c(void);

typedef struct {
    u32 *vram;   /* +0x00 */
    u8   width;  /* +0x04 */
    u8   height; /* +0x05 */
    u8   col;    /* +0x06 */
    u8   row;    /* +0x07 */
    u8   color;  /* +0x08 */
} TextBox;

#define G_060A6CD4 (*(s16 *)0x060A6CD4)
#define VDP1_VRAM  ((u8 *)0x25C00000)
#define FONT_GLYPH ((const u8 *)0x0607AF8D)
#define FONT_LUT   ((const u32 *)0x0607AB58)

#define CALL_060AF756 ((void (*)(s16, s32, s32, s32, s32, s32))(void *)FUN_060af756)
#define CALL_060AFA2C ((u16 (*)(s16))(void *)FUN_060afa2c)

void FUN_0604226e(TextBox *tb, u8 ch);

/* ROM 0x060421E8 */
// @func 0x060421E8 DECOMPILED
void FUN_060421e8(TextBox *tb, u8 width, u8 height)
{
    s16 *idx = (s16 *)0x060A6CD4;
    u32 *dst;
    s32 count;

    CALL_060AF756(*idx, 0, 1008, (s32)width * 8, (s32)height * 8, 0);
    dst = (u32 *)(VDP1_VRAM + ((u32)CALL_060AFA2C((*idx)++) << 3));
    tb->vram = dst;
    count = (s32)((u32)width * (u32)height * 8);
    while (count != 0) {
        count--;
        *dst++ = 0;
    }
    tb->width = width;
    tb->height = height;
    tb->col = 0;
    tb->row = 0;
    tb->color = 1;
}

/* ROM 0x0604226E */
// @func 0x0604226E DECOMPILED
void FUN_0604226e(TextBox *tb, u8 ch)
{
    const u8 *glyph;
    u32 *dst;
    u32 stride;
    u32 color;
    s32 i;

    if (ch == '\n') {
        tb->col = 0;
        tb->row++;
        return;
    }
    if (ch >= 16 && ch < 32) {
        tb->color = (u8)(ch + 240);
        return;
    }

    glyph = FONT_GLYPH + ((s32)ch - 32) * 8;
    dst = tb->vram + ((u32)tb->row * (u32)tb->width * 8 + tb->col++);
    stride = tb->width;
    color = tb->color;
    i = 8;
    while (i != 0) {
        i--;
        *dst = FONT_LUT[*glyph++] * color;
        dst += stride;
    }
}

/* ROM 0x060422F4 */
// @func 0x060422F4 DECOMPILED
s8 *FUN_060422f4(TextBox *tb, s8 *s)
{
    s8 c;

    while ((c = *s++) != 0) {
        FUN_0604226e(tb, c);
    }
    return s;
}
