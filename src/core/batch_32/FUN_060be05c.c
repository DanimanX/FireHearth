/* ROM 0x060BE05C */
// @func 0x060BE05C DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *record);
extern s32 FUN_060b7a5e(u32 size, void *record);

typedef struct {
    u8  tag;
    u8  byte_01;
    u16 word_02;
    u8  byte_04;
    u8  unused_05;
    u16 word_06;
} Desc060BE05C;

s32 FUN_060be05c(u32 param1, u32 param2, u32 param3, u32 param4)
{
    Desc060BE05C desc;

    FUN_060b7a48(&desc);
    desc.tag = 102;
    desc.byte_01 = (u8)param4;
    desc.word_02 = (u16)param2;
    desc.byte_04 = (u8)param1;
    desc.word_06 = (u16)param3;
    return FUN_060b7a5e(0x0100, &desc);
}
