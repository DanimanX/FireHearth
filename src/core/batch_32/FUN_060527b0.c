/* ROM 0x060527B0 */
// @func 0x060527B0 DECOMPILED
#include "sh2.h"

extern void FUN_06007bac(void);

typedef struct {
    u8 pad0[0xF4];
    u16 f_f4;
    u8 pad1[2];
    u16 *f_f8;
    u16 *f_fc;
    u16 *f_100;
    s16 f_104;
    s16 f_106;
} Unk060527b0;

s16 FUN_060527b0(Unk060527b0 *param_1, u16 *param_2)
{
    s32 ret;
    u16 cmd;
    s16 idx;
    u16 *src;
    u16 *dst;
    s32 i;

    if (param_1->f_106-- > 0) {
        return;
    }

    param_1->f_106 = param_1->f_104;
    cmd = param_2[param_1->f_f4];
    ret = (s16)cmd;

    switch (ret) {
    case -2:
        cmd = param_2[0];
        param_1->f_f4 = 1;
        break;
    case -1:
        return ret;
    default:
        param_1->f_f4++;
        break;
    }

    if ((s16)cmd == 64) {
        src = param_1->f_fc;
        idx = 0;
    } else {
        src = param_1->f_f8;
        idx = (cmd - 80) << 4;
    }

    dst = param_1->f_100;
    for (i = 0; i < 16; i++) {
        *dst++ = src[idx++];
    }

    FUN_06007bac();
    return ret;
}
