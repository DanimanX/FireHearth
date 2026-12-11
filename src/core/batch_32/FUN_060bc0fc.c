/* ROM 0x060BC0FC */
// @func 0x060BC0FC DECOMPILED
#include "sh2.h"

extern u32 FUN_060bd840(u32 arg4);
extern u32 FUN_060bc840(u8 *buf);
extern u16 FUN_060b780e(void);
extern u32 FUN_060b23ac(void);
extern u32 FUN_060b2610(u32 a, u32 b, u32 c, u32 d);
extern s32 FUN_060bde7c(u32 a, u32 b);
extern u32 FUN_060bd810(u32 a);
extern void FUN_060b7814(u32 a);
extern void FUN_060b273c(u32 *a);
extern u32 FUN_060b2564(u32 *a);
extern void FUN_060b25bc(u32 a, u8 *b);
extern u32 FUN_060be4b8(u32 a, u32 b);

#define G_060C47F8 (*(u8 **)0x060C47F8)
#define G_060C46C8 (*(u8 **)0x060C46C8)

s32 FUN_060bc0fc(u32 arg4, u32 arg5)
{
    u32 temp;
    u32 ses_word;
    u8 *ses_bytes = (u8 *)&ses_word;
    u8 local_buf[12];
    s32 loop_index;
    u32 done;
    u32 *entry_ptr;
    u32 val;

    G_060C47F8 = (u8 *)arg4;
    FUN_060bd840(arg4);

    if (arg5 != 0) {
        G_060C47F8[23] = 1;
        ((s8 *)G_060C47F8)[47] = 1;
    } else {
        G_060C47F8[23] = 0;
        ((s8 *)G_060C47F8)[47] = 0;
    }

    FUN_060bc840(local_buf);
    switch (local_buf[0] & 15) {
    case 6:
        return -13;
    case 7:
        return -14;
    case 9:
        return -10;
    case 10:
        return -16;
    }

    if (FUN_060b780e() & 32) {
        return -13;
    }

    FUN_060b23ac();
    temp = FUN_060b2610(0, 0, 4, 15);
    if (temp != 0) {
        return -2;
    }

    loop_index = 0;
    while (1) {
        temp = FUN_060bde7c(0, 255);
        if (temp == 0) {
            *(u32 *)(G_060C47F8 + 60) = 0x00030000;
            break;
        }
        if ((s32)temp != -1 || loop_index > 0x00030000) {
            return -2;
        }
        loop_index++;
    }

    while (FUN_060bd810(64) == 0) {
        val = *(u32 *)(G_060C47F8 + 60);
        val--;
        *(u32 *)(G_060C47F8 + 60) = val;
        if (val == 0) {
            return -2;
        }
    }

    *(u32 *)(G_060C47F8 + 60) = 0;
    FUN_060b7814(0x0000FFE7);

    loop_index = 0;
    done = 0;
    while (!done) {
        if (FUN_060bd810(0x0400) != 0) {
            FUN_060b7814(0x0000FBFF);
            loop_index++;
            if (loop_index > 600) {
                return -2;
            }
            FUN_060bc840(local_buf);
            switch (local_buf[0] & 15) {
            case 1:
            case 2:
                done = 1;
                break;
            case 9:
                return -10;
            case 10:
                return -16;
            }
        }
    }

    FUN_060b273c(&temp);
    entry_ptr = (u32 *)(G_060C46C8 + 0x0460);
    temp = FUN_060b2564(entry_ptr);
    if (temp != 0) {
        return -2;
    }

    FUN_060b25bc(0, ses_bytes);
    FUN_060b25bc(ses_bytes[0], ses_bytes);
    val = entry_ptr[ses_bytes[0] - 1] & 0x40000000;
    if (val == 0) {
        return -15;
    }

    temp = FUN_060be4b8(252, 255);
    *(u32 *)(G_060C47F8 + 60) = 0x00030000;

    while (FUN_060bd810(64) == 0) {
        val = *(u32 *)(G_060C47F8 + 60);
        val--;
        *(u32 *)(G_060C47F8 + 60) = val;
        if (val == 0) {
            return -2;
        }
    }

    *(u32 *)(G_060C47F8 + 60) = 0;
    FUN_060bc840(G_060C47F8 + 64);
    return 0;
}
