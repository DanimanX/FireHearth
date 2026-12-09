/* ROM 0x060AEBB0 */
// @func 0x060AEBB0 DECOMPILED
#include "sh2.h"

#define G_060C3BC0 (*(u32 *)0x060C3BC0)
#define G_060C5508 (*(u32 *)0x060C5508)
#define G_060C5504 (*(u32 *)0x060C5504)
#define G_060C54F8 (*(u16 *)0x060C54F8)
#define G_060C3BCE (*(u16 *)0x060C3BCE)
#define G_060C3BCC (*(u16 *)0x060C3BCC)
#define G_060C54FC (*(u32 *)0x060C54FC)
#define G_060C5500 (*(u32 *)0x060C5500)

extern void FUN_060ac7b2(u32 param);

void FUN_060aebb0(void)
{
    u32 *state_ptr;
    u32 *counter_ptr;
    u32 *result_ptr;
    u32 *config_ptr;
    u16 *param1_ptr;
    u16 *param2_ptr;
    u32 temp;
    u32 temp2;

    config_ptr = (u32 *)0x060C3BC0;
    counter_ptr = (u32 *)0x060C5508;
    param1_ptr = (u16 *)0x060C3BCE;
    param2_ptr = (u16 *)0x060C5504;
    state_ptr = (u32 *)0x060C54F8;

    if (G_060C54F8 != 2) {
        if (G_060C54F8 != 3) {
            if (G_060C54F8 != 0) {
                temp = *param2_ptr;
                temp = temp + 1;
                *param2_ptr = temp;

                if (G_060C54FC == 1) {
                    temp2 = *param2_ptr;
                    temp2 = temp2 - 1;
                    if ((s32)temp2 <= (s32)*counter_ptr) {
                        temp = *param1_ptr;
                        temp = temp | 2;
                        *param1_ptr = (u16)temp;
                    }
                }
            } else {
                FUN_060ac7b2(0);
                *counter_ptr = 0;
            }
        } else {
            if (*counter_ptr == 0) {
                return;
            }
            temp = G_060C3BCC;
            temp = temp | 8;
            G_060C3BCC = (u16)temp;
            temp = *param1_ptr;
            temp = temp | 3;
            FUN_060ac7b2(temp);
            *config_ptr = 3;
        }
    } else {
        if (*counter_ptr == 0) {
            return;
        }
        FUN_060ac7b2(0);
        *config_ptr = 2;
    }
}
