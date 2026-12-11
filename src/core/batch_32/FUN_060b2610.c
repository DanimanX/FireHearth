/* ROM 0x060B2610 */
// @func 0x060B2610 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *dst);
extern void cdc_clr_hirq(u32 count);
extern s32 FUN_060b7a5e(u32 type, void *params);
extern void cdc_wait_hirq(void);

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
} CmdParams_060B2610;

/* Builds a parameter block from four arguments, then issues a command
   depending on the low/high bits (0x81) of the first argument. */
s32 FUN_060b2610(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    CmdParams_060B2610 params;
    volatile s32 count;
    s32 result;

    FUN_060b7a48(&params);

    params.f0 = 4;
    params.f1 = (u8)arg0;
    params.f2 = (u16)arg1;
    params.f6 = (u8)arg2;
    params.f7 = (u8)arg3;

    if ((arg0 & 129) == 1) {
        for (count = 10500; count > 0; count--) {
        }
        cdc_clr_hirq(65);
        result = FUN_060b7a5e(64, &params);
        if (result == 0) {
            cdc_wait_hirq();
        }
    } else {
        result = FUN_060b7a5e(0, &params);
    }

    return result;
}
