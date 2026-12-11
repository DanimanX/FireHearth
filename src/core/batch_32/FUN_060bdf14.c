/* ROM 0x060BDF14 */
// @func 0x060BDF14 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *record);
extern s32 FUN_060b7a5e(u32 size, void *record);

typedef struct {
    u8  tag;
    u8  unused_01;
    u16 word_02;
    u8  byte_04;
    u8  unused_05;
    u16 word_06;
} Desc060BDF14;

s32 FUN_060bdf14(u32 first, u32 second, u32 third)
{
    Desc060BDF14 desc;

    FUN_060b7a48(&desc);
    desc.tag = 98;
    desc.word_02 = (u16)second;
    desc.byte_04 = (u8)first;
    desc.word_06 = (u16)third;
    return FUN_060b7a5e(0x0080, &desc);
}
