/* Translation unit tu_06034b80 (0x06034B80..0x06034D20, 416 bytes)
 *
 * Menu/option state transition handlers with debug trace ring-buffer logging:
 * FUN_06034b80 and FUN_06034c72.
 */
#include "sh2.h"

#define G_06074430 (*(u16 *)0x06074430)
#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A6CE8 ((u32 *)0x060A6CE8)
#define G_060A49C6 (*(s8 *)0x060A49C6)
#define G_060A49C7 (*(s8 *)0x060A49C7)
#define G_060A49CC (*(s16 *)0x060A49CC)
#define G_060A49D0 (*(s16 *)0x060A49D0)

extern void FUN_0602c84c(s32 a, s32 b, s32 c);

/* ROM 0x06034B80 */
// @func 0x06034B80 DECOMPILED
void FUN_06034b80(s16 cmd)
{
    s16 old_state;

    G_06074430 = 0x0703;
    G_060A6CE8[G_0607AF8C++] = 0x00020703UL;

    old_state = G_060A49CC;
    switch (cmd) {
    case 0:
        break;
    case 1:
        switch (old_state) {
        case 0:
            break;
        case 1:
            if (G_060A49C7 > 0) {
                G_060A49CC = 0;
            }
            break;
        case 2:
            G_060A49CC = 1;
            break;
        case 3:
            G_060A49CC = 2;
            break;
        }
        break;
    case 2:
        switch (old_state) {
        case 0:
            G_060A49CC = 1;
            break;
        case 1:
            if (G_060A49C6 > 0) {
                G_060A49CC = 2;
            }
            break;
        case 2:
            if (G_060A49C6 > 0) {
                G_060A49CC = 3;
            }
            break;
        case 3:
            break;
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }

    if (old_state != G_060A49CC) {
        FUN_0602c84c(0, 15, 0);
    }

    G_06074430 = 0x072D;
    G_060A6CE8[G_0607AF8C++] = 0x0002072DUL;
}

/* ROM 0x06034C72 */
// @func 0x06034C72 DECOMPILED
void FUN_06034c72(s16 mode)
{
    s16 prev;

    G_06074430 = 0x0737;
    G_060A6CE8[G_0607AF8C++] = 0x00020737UL;

    prev = G_060A49D0;
    switch (mode) {
    case 0:
        break;
    case 1:
        if (prev == 1) {
            G_060A49D0 = 0;
        }
        break;
    case 2:
        if (prev == 0) {
            G_060A49D0 = 1;
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }

    if (prev != G_060A49D0) {
        FUN_0602c84c(0, 15, 0);
    }

    G_06074430 = 0x074C;
    G_060A6CE8[G_0607AF8C++] = 0x0002074CUL;
}
