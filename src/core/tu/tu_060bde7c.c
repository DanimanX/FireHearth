/* Translation unit tu_060bde7c (0x060BDE7C..0x060BDF14, 152 bytes) */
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
} Desc060BDEBC;

/* @func 0x060BDE7C DECOMPILED */
s32 FUN_060bde7c(u32 a, u32 b)
{
    u8 cmd[8];

    FUN_060b7a48(cmd);
    cmd[0] = 96;
    cmd[1] = (u8)a;
    cmd[2] = (u8)b;
    return FUN_060b7a5e(64, cmd);
}

/* @func 0x060BDEBC DECOMPILED */
s32 FUN_060bdebc(u32 first, u32 second, u32 third)
{
    Desc060BDEBC desc;

    FUN_060b7a48(&desc);
    desc.tag = 97;
    desc.word_02 = (u16)second;
    desc.byte_04 = (u8)first;
    desc.word_06 = (u16)third;
    return FUN_060b7a5e(0x0080, &desc);
}
