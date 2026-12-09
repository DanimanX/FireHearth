/* ROM 0x060AEC94 */
// @func 0x060AEC94 DECOMPILED
#include "sh2.h"

#define G_060C3BC0 (*(u32 *)0x060C3BC0)
#define G_060C3BCE (*(u16 *)0x060C3BCE)
#define G_25D00002 (*(u16 *)0x25D00002)
#define G_060C3BD0 (*(u32 *)0x060C3BD0)
#define G_25F80004 (*(u16 *)0x25F80004)
#define G_060C5508 (*(u32 *)0x060C5508)
#define G_060C5514 (*(u32 *)0x060C5514)
#define G_25D00010 (*(u16 *)0x25D00010)
#define G_060C550C (*(u32 *)0x060C550C)
#define G_060C3BCC (*(u32 *)0x060C3BCC)

void FUN_060aec94(void)
{
    u32 *dest_ptr;
    u16 *config_ptr;
    u16 *mode_ptr;
    u32 *source_ptr;
    u32 value;
    u32 result;

    dest_ptr = &G_060C3BC0;
    config_ptr = &G_060C3BCE;
    mode_ptr = &G_25D00002;
    source_ptr = &G_060C3BD0;

    value = *source_ptr;
    if (value == 0) {
        result = 0;
    } else {
        value = *(&G_25F80004);
        if ((value & 2) != 0) {
            result = *config_ptr | 12;
        } else {
            result = *config_ptr | 8;
        }
    }

    *mode_ptr = (u16)result;
    *dest_ptr = result;
    G_060C5508 = result;

    value = *source_ptr;
    if (value == 0) {
        return;
    }

    if (value == 2) {
        value = G_060C5514;
        if (value != 0) {
            value = G_25D00010;
            if ((value & 2) != 0) {
                G_060C550C = 1;
                return;
            }
        }
    }

    if (value == 3) {
        G_060C3BCC = 1;
    }
}
