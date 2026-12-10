/* ROM 0x06034B80 */
// @func 0x06034B80 DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a, s32 b, s32 c);

void FUN_06034b80(s16 cmd)
{
    u8 *log_idx_ptr;
    u8 idx;
    s16 *state_ptr;
    s16 old_state;
    s8 flag;

    *(u16 *)0x06074430 = 0x0703;
    log_idx_ptr = (u8 *)0x0607AF8C;
    idx = *log_idx_ptr;
    *log_idx_ptr = (u8)(idx + 1);
    ((u32 *)0x060A6CE8)[idx] = 0x00020703;

    state_ptr = (s16 *)0x060A49CC;
    old_state = *state_ptr;

    switch ((s32)cmd) {
    case 1:
        switch ((s32)old_state) {
        case 1:
            if (*(s8 *)0x060A49C7 > 0) {
                *state_ptr = 0;
            }
            break;
        case 2:
            *state_ptr = 1;
            break;
        case 3:
            *state_ptr = 2;
            break;
        default:
            break;
        }
        break;
    case 2:
        flag = *(s8 *)0x060A49C6;
        switch ((s32)old_state) {
        case 0:
            *state_ptr = 1;
            break;
        case 1:
            if (flag > 0) {
                *state_ptr = 2;
            }
            break;
        case 2:
            if (flag > 0) {
                *state_ptr = 3;
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    if (old_state != *state_ptr) {
        FUN_0602c84c(0, 15, 0);
    }

    *(u16 *)0x06074430 = 0x072D;
    idx = *log_idx_ptr;
    *log_idx_ptr = (u8)(idx + 1);
    ((u32 *)0x060A6CE8)[idx] = 0x0002072D;
}
