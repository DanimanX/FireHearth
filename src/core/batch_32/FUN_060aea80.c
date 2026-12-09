/* ROM 0x060AEA80 */
// @func 0x060AEA80 DECOMPILED
#include "sh2.h"

#define G_060C5500 (*(u32 *)0x060C5500)
#define G_060C3BCE (*(u16 *)0x060C3BCE)
#define G_060C54F8 (*(u16 *)0x060C54F8)
#define G_060C54FC (*(u32 *)0x060C54FC)
#define G_060AEB26 (*(u16 *)0x060AEB26)

void FUN_060aea80(u32 arg0)
{
    u32 arg0_ext;
    u32 or_result;
    u32 and_result;
    u32 masked_value;
    u32 store_value;

    arg0_ext = arg0 & 0xFFFF;

    if (arg0_ext == 0x0000FFFF) {
        G_060C54F8 = 2;
        G_060C54FC = 0;
        or_result = (G_060C3BCE & 0xFFFF) | 3;
        G_060C5500 = or_result & 0xFFFF;
        G_060C5500 = arg0_ext;
    } else if (arg0_ext == 0x0000FFFE) {
        G_060C54F8 = 3;
        G_060C54FC = 0;
        or_result = (G_060C3BCE & 0xFFFF) | 3;
        G_060C5500 = or_result & 0xFFFF;
        G_060C5500 = arg0_ext;
    } else {
        and_result = arg0_ext & 0x00008000;
        if (and_result != 0) {
            G_060C54FC = 1;
        } else {
            G_060C54FC = 0;
        }
        masked_value = arg0_ext & G_060AEB26;
        if (masked_value != 0) {
            if ((masked_value & 0xFFFF) == 1) {
                store_value = 0;
            } else {
                store_value = 1;
            }
            G_060C54F8 = (u16)store_value;
        } else {
            G_060C54F8 = (u16)0;
        }
        G_060C5500 = masked_value;
        if ((G_060C54F8 & 0xFFFF) == 0) {
            G_060C5500 = (G_060C3BCE & 0xFFFF) | 3;
        } else {
            or_result = (G_060C3BCE & 0xFFFF) | 3;
            G_060C5500 = or_result & 0xFFFF;
        }
    }
}
