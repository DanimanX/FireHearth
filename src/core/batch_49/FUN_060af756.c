/* ROM 0x060AF756 */
// @func 0x060AF756 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(void *a, void *b, void *c);
extern void FUN_06042e04(void);
extern u16  FUN_060b0c30(u32 blocks);
extern void FUN_060a9b60(u32 dst, u32 src, u32 size);
extern void FUN_060a9c90(void);

void FUN_060af756(u16 char_no, u16 color_mode, u16 color,
                  u16 width, u16 height, const void *src)
{
    u32 bytes;
    u32 blocks;
    u32 half_size;
    u32 offset;
    u8 *entry;
    u32 dst;

    if ((s32)(u32)char_no >= *(s32 *)0x060C3BE4) {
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

    offset = (u32)char_no * 10U;
    entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);

    if (*(u16 *)entry == 0) {
        *(u16 *)entry = FUN_060b0c30(blocks);
        entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);
        if (*(u16 *)entry == 0) {
            FUN_06042e00((void *)0x060C58B4, (void *)0x060C5770, (void *)0x060C5790);
            FUN_06042e04();
        }
        entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);
        *(u16 *)(entry + 8) = (u16)blocks;
    }

    entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);
    if (blocks > (u32)*(u16 *)(entry + 8)) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5770, (void *)0x060C57A8);
        FUN_06042e04();
        return;
    }

    dst = *(u32 *)0x060C3C10 + ((u32)*(u16 *)entry << 3);
    if (src != (const void *)0) {
        FUN_060a9b60(dst, (u32)src, half_size << 1);
        FUN_060a9c90();
    }

    entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);
    *(u16 *)(entry + 4) = color_mode;
    *(u16 *)(entry + 6) = color;
    *(u16 *)(entry + 2) = (u16)(((u32)width << 5) + (u32)height);
}
