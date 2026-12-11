/* Translation unit tu_060bdc68 (0x060BDC68..0x060BDD00, 152 bytes) */
#include "sh2.h"

extern void FUN_060b7a48(void *record);
extern void FUN_060b7a5e(u32 size, void *record);
extern s32 FUN_060bdd00(void *cmd, void *out);

typedef struct {
    u8  tag;
    u8  unused_01;
    u16 word_02;
    u8  byte_04;
    u8  unused_05;
    u16 word_06;
} Desc060BDC68;

/* @func 0x060BDC68 DECOMPILED */
void FUN_060bdc68(u32 first_arg, u32 second_arg, u32 third_arg)
{
    Desc060BDC68 desc;

    FUN_060b7a48(&desc);
    desc.tag = 82;
    desc.word_02 = (u16)second_arg;
    desc.byte_04 = (u8)first_arg;
    desc.word_06 = (u16)third_arg;
    FUN_060b7a5e(64, &desc);
}

/* @func 0x060BDCB4 DECOMPILED */
s32 FUN_060bdcb4(u32 *rec)
{
    u8 cmd[8];
    u32 tmp[2];
    s32 r;

    FUN_060b7a48(cmd);
    cmd[0] = 83;
    r = FUN_060bdd00(cmd, tmp);
    *rec = tmp[0];
    *rec &= 0x00FFFFFFu;
    return r;
}
