/* Translation unit tu_060bd498 (0x060BD498..0x060BD840) */
#include "sh2.h"

extern u32 FUN_060b2200(s16 a, s16 b);
extern u32 FUN_060b223c(s32 a, s16 b);
extern u32 FUN_060b2284(s32 *p0, s32 *p1, s32 *p2);
extern u16 FUN_060b780e(void);
extern u16 FUN_060bc840(u8 *p);
extern void FUN_060bd8ba(void);
extern s32 FUN_060be400(s32 a, s16 b, s32 c, s32 d);

u32 FUN_060bd810(u16 arg);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Entry_060bd676;

typedef struct {
    u8 pad0[0x1DC];
    s32 count_1dc;
    s32 flag_1e0;
    Entry_060bd676 entries[31];
    u8 pad_358[8];
    s32 state;
    s16 param_364;
    s16 param_366;
    s32 *out_ptr;
} WorkRam_060bd498;

#define G_060C47F8 (*(WorkRam_060bd498 **)0x060C47F8)

/* @func 0x060BD498 DECOMPILED */
s32 FUN_060bd498(s32 *pArg)
{
    s32 local0;
    s32 local4;
    s32 local8;
    u8 local12[12];

    if (G_060C47F8->state == 1) {
        if (FUN_060b2284(&local0, &local4, &local8) != 0) {
            G_060C47F8->state = 0;
            *G_060C47F8->out_ptr = -1;
            return -11;
        }
        (*pArg)++;
        if (G_060C47F8->param_364 == 0 || G_060C47F8->param_364 == 1 ||
            (G_060C47F8->param_364 >= local0 && G_060C47F8->param_364 < local0 + local4)) {
            G_060C47F8->state = 3;
            goto stage3;
        }
        if (FUN_060b223c(23, G_060C47F8->param_364) != 0) {
            G_060C47F8->state = 0;
            *G_060C47F8->out_ptr = -1;
            return -11;
        }
        (*pArg)++;
        G_060C47F8->state = 2;
    }

    if (G_060C47F8->state == 2) {
        if (FUN_060bd810(0x200) != 0) {
            if (FUN_060b2284(&local0, &local4, &local8) != 0 ||
                (G_060C47F8->param_364 < local0 && G_060C47F8->param_364 >= local0 + local4)) {
                G_060C47F8->state = 0;
                *G_060C47F8->out_ptr = -1;
                return -11;
            }
            G_060C47F8->state = 3;
        }
    }

stage3:
    if (G_060C47F8->state == 3) {
        if (FUN_060bc840(local12) & 0x20) {
            return -13;
        }
        if ((local12[0] & 0x0F) == 7) {
            return -14;
        }
        if (FUN_060b2200(G_060C47F8->param_366, G_060C47F8->param_364) != 0) {
            return 1;
        }
        FUN_060bd8ba();
        (*pArg)++;
        G_060C47F8->state = 4;
    }

    if (G_060C47F8->state == 4) {
        if (FUN_060bd810(0x200) != 0) {
            G_060C47F8->state = 0;
            if (FUN_060b2284(&local0, &local4, &local8) != 0) {
                G_060C47F8->state = 0;
                *G_060C47F8->out_ptr = -1;
                return -11;
            }
            *G_060C47F8->out_ptr = local4;
        }
    }

    return G_060C47F8->state;
}

/* @func 0x060BD676 DECOMPILED */
s32 FUN_060bd676(s32 *p_output)
{
    s16 entry_index;
    s16 copy_index;
    s16 arg1;
    s32 arg2;
    s32 arg3;

    entry_index = 0;
    goto loop_check;

loop_body:
    if (G_060C47F8->entries[entry_index].f4 == -2) {
        arg1 = 0;
        arg2 = 0xFF;
    } else {
        arg1 = 1;
        arg2 = G_060C47F8->entries[entry_index].f4;
    }
    if (G_060C47F8->entries[entry_index].f8 == -2) {
        arg3 = 0xFF;
    } else {
        arg1 |= 2;
        arg3 = G_060C47F8->entries[entry_index].f8;
    }
    if (FUN_060be400(G_060C47F8->entries[entry_index].f0, arg1, arg2, arg3) != 0) {
        goto loop_done;
    }
    FUN_060bd8ba();
    (*p_output)++;
    entry_index++;

loop_check:
    if (entry_index < G_060C47F8->count_1dc) {
        goto loop_body;
    }

loop_done:
    if (entry_index >= G_060C47F8->count_1dc) {
        G_060C47F8->count_1dc = 0;
    } else {
        copy_index = 0;
        do {
            G_060C47F8->entries[copy_index].f0 = G_060C47F8->entries[entry_index].f0;
            G_060C47F8->entries[copy_index].f4 = G_060C47F8->entries[entry_index].f4;
            G_060C47F8->entries[copy_index].f8 = G_060C47F8->entries[entry_index].f8;
            entry_index++;
            copy_index++;
        } while (entry_index < G_060C47F8->count_1dc);
        G_060C47F8->count_1dc = copy_index;
    }

    if (FUN_060bd810(64) != 0) {
        if (G_060C47F8->count_1dc == 0) {
            G_060C47F8->flag_1e0 = 0;
        }
    }

    return G_060C47F8->count_1dc;
}

/* @func 0x060BD810 DECOMPILED */
u32 FUN_060bd810(u16 arg)
{
    u16 status = FUN_060b780e();

    return (arg & status) ? 1 : 0;
}
