/* ROM 0x0602650C */
// @func 0x0602650C DECOMPILED
#include "sh2.h"

extern void FUN_06055cf4(u32 *dest, u32 src, u32 count);
extern s32 FUN_0601dbae(u16 key_code);
extern void FUN_0602bf8e(void);
extern void scsp_cmd_dispatch(u32 arg4, u32 arg5, u32 arg6);

#define G_060A7CD0 (*(u32 *)0x060A7CD0)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060265EA (*(u16 *)0x060265EA)
#define G_060265EC (*(u16 *)0x060265EC)
#define G_060265EE (*(u16 *)0x060265EE)
#define G_060265F0 (*(u16 *)0x060265F0)
#define G_060265F2 (*(u16 *)0x060265F2)

void FUN_0602650c(void)
{
    u32 local_buf[22];
    u16 *key_ptr;
    u16 key_code;
    u8 byte_val;
    s32 result;
    s32 output_code;
    s32 mode = 0;

    FUN_06055cf4(&local_buf[1], G_060A7CD0, 82);

    key_ptr = (u16 *)0x060BFBCC;
    key_code = *key_ptr;
    byte_val = *(u8 *)(&local_buf[1] + key_code);

    if (key_code == 63) {
        mode = 1;
        result = FUN_0601dbae(G_060265EA);
        if (result == 0) {
            output_code = 13;
        } else {
            result = FUN_0601dbae(G_060265EC);
            if (result == 0) {
                output_code = 12;
            } else {
                output_code = 12;
            }
        }
    } else {
        if (key_code == 11) {
            result = FUN_0601dbae(G_060265EE);
            if (result != 1) {
                result = FUN_0601dbae(G_060265F0);
                if (result != 0) {
                    output_code = 39;
                } else {
                    output_code = byte_val;
                }
            } else {
                output_code = byte_val;
            }
        } else {
            if (key_code == 68) {
                mode = 2;
                output_code = byte_val;
            } else {
                if (key_code == 41) {
                    result = FUN_0601dbae(G_060265F2);
                    if (result != 0) {
                        output_code = 45;
                    } else {
                        output_code = byte_val;
                    }
                } else {
                    output_code = byte_val;
                }
            }
        }
    }

    FUN_0602bf8e();
    scsp_cmd_dispatch(output_code, 0, mode);
}
