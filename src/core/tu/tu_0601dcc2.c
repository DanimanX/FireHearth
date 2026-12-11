/* Translation unit tu_0601dcc2 (0x0601DCC2..0x0601DEEC, 554 bytes) */
#include "sh2.h"

extern u8 FUN_06015dce(void *obj, s32 cur_id, s32 req_id);

typedef struct {
    u8  pad00[12];  /* 0x00..0x0B */
    s8  f_0c;       /* 0x0C */
    u8  pad0d[11];  /* 0x0D..0x17 */
    u8  f_18;       /* 0x18 (24) */
    u8  pad19[11];  /* 0x19..0x23 */
    u32 f_24;       /* 0x24 (36) */
    u8  pad28[0xD4];/* 0x28..0xFB */
    s8  f_fc;       /* 0xFC */
    s8  f_fd;       /* 0xFD */
    s8  f_fe;       /* 0xFE */
} Obj_0601dcc2;

/* @func 0x0601DCC2 DECOMPILED */
s32 FUN_0601dcc2(Obj_0601dcc2 *a0)
{
    if (a0->f_24 == 0) {
        if (a0->f_0c == 1) {
            return 1;
        }
    }
    return 0;
}

/* @func 0x0601DCD8 DECOMPILED */
s32 FUN_0601dcd8(Obj_0601dcc2 *p, s8 id)
{
    if ((s32)p->f_18 == (s32)id) {
        p->f_fe = 0;
        return 1;
    }

    switch (p->f_fe) {
    case 0:
        p->f_fc = id;
        p->f_fd = 0;
        p->f_fe = 1;
        /* fall through */
    case 1:
        if (p->f_18 != p->f_fc) {
            if (++p->f_fd >= 1) {
                p->f_18 = FUN_06015dce(p, p->f_18, p->f_fc);
                p->f_fd = 0;
            }
        }
        break;
    default:
        break;
    }

    return 0;
}
