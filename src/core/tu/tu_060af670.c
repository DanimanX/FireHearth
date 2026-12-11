/* Translation unit tu_060af670 (0x060AF670..0x060AF91C, 684 bytes)
 *
 * VDP1/SPR library helpers: thunk_thunk_FUN_060af2b8, FUN_060af676,
 * FUN_060af68a, static gap helpers (0x060AF6BC, 0x060AF716), and
 * FUN_060af756 (character pattern registration).
 */
#include "sh2.h"

typedef struct {
    u16 addr;
    u16 xy;
    u16 mode;
    u16 color;
    u16 size;
} CharTbl_af670;

#define G_060C3BC6 (*(s16 *)0x060C3BC6)
#define G_060C3BCA (*(s16 *)0x060C3BCA)
#define G_060C3BE0 (*(CharTbl_af670 **)0x060C3BE0)
#define G_060C3BE4 (*(s32 *)0x060C3BE4)
#define G_060C3C10 (*(u32 *)0x060C3C10)
#define G_060C3C14 (*(u32 *)0x060C3C14)
#define G_060C3C20 (*(u16 *)0x060C3C20)
#define G_060C3C24 (*(u16 *)0x060C3C24)
#define G_060C3C28 (*(u32 *)0x060C3C28)
#define G_060C3C5C (*(s16 *)0x060C3C5C)
#define G_060C3C5E (*(u16 *)0x060C3C5E)

extern void FUN_060af2b8(u32 mode, u32 index, s32 enable);
extern void FUN_060aea80(u32 a0);
extern void FUN_060af3b2(s16, s16, s16, s32, s32);
extern void FUN_06042e00(void *a, void *b, void *c);
extern void FUN_06042e04(void);
extern void FUN_06055f78(u32 dst, const void *src, u32 size);
extern u16  vdp1_vram_alloc(u32 blocks);
extern void FUN_060a9b60(u32 dst, u32 src, u32 size);
extern void FUN_060a9c90(void);

/* ROM 0x060AF670 */
// @func 0x060AF670 DECOMPILED
void thunk_thunk_FUN_060af2b8(u32 mode, u32 index, s32 enable)
{
    ((void (*)(u32, u32, s32))(void *)FUN_060af2b8)(mode, index, enable);
}

/* ROM 0x060AF676 */
// @func 0x060AF676 DECOMPILED
void FUN_060af676(u16 a0)
{
    G_060C3C5E = a0;
    ((void (*)(u32))(void *)FUN_060aea80)(a0);
}

/* ROM 0x060AF68A */
// @func 0x060AF68A DECOMPILED
void FUN_060af68a(s16 value)
{
    FUN_060af3b2(value, 0, 0, G_060C3BC6 + 0xFFFF, G_060C3BCA + 0xFFFF);
    G_060C3C5C = value;
}

/* ROM 0x060AF6BC (unreferenced SPR_2SetGourTbl in TU) */
void FUN_060af6bc(u16 no, const u16 *tbl)
{
    u16 *dst;

    if (no >= G_060C3C20) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5720, (void *)0x060C5730);
        FUN_06042e04();
    }
    dst = (u16 *)(*(u32 *)(0x060C3C40 + (G_060C3C14 << 4)) + ((u32)no << 3));
    *dst++ = *tbl++;
    *dst++ = *tbl++;
    *dst++ = *tbl++;
    *dst = *tbl;
}

/* ROM 0x060AF716 (unreferenced SPR_2SetLookupTbl in TU) */
void FUN_060af716(u16 no, const void *tbl)
{
    if (no >= G_060C3C24) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5748, (void *)0x060C5758);
        FUN_06042e04();
    }
    FUN_06055f78(G_060C3C28 + ((u32)no << 5), tbl, 32);
}

/* ROM 0x060AF756 */
// @func 0x060AF756 DECOMPILED
void FUN_060af756(u16 char_no, u16 color_mode, u16 color,
                  u16 width, u16 height, const void *src)
{
    u32 bytes;
    u32 blocks;
    u32 half_size;
    u32 dst;

    if ((s32)(u32)char_no >= G_060C3BE4) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5770, (void *)0x060C577C);
        FUN_06042e04();
    }

    bytes = (u32)width * (u32)height;
    if ((s32)(u32)color_mode >= 40) {
        bytes <<= 1;
    } else if ((s32)(u32)color_mode <= 8) {
        bytes >>= 1;
    }

    blocks = (bytes + 31U) >> 5;
    half_size = blocks << 4;

    if (G_060C3BE0[char_no].addr == 0) {
        G_060C3BE0[char_no].addr = vdp1_vram_alloc(blocks);
        if (G_060C3BE0[char_no].addr == 0) {
            FUN_06042e00((void *)0x060C58B4, (void *)0x060C5770, (void *)0x060C5790);
            FUN_06042e04();
        }
        G_060C3BE0[char_no].size = (u16)blocks;
    }

    if (blocks <= (u32)G_060C3BE0[char_no].size) {
        dst = G_060C3C10 + ((u32)G_060C3BE0[char_no].addr << 3);
        if (src != (const void *)0) {
            FUN_060a9b60(dst, (u32)src, half_size << 1);
            FUN_060a9c90();
        }
        G_060C3BE0[char_no].mode = color_mode;
        G_060C3BE0[char_no].color = color;
        G_060C3BE0[char_no].xy = (u16)(((u32)width << 5) + (u32)height);
    } else {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5770, (void *)0x060C57A8);
        FUN_06042e04();
    }
}
