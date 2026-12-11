/* Translation unit tu_060b23e4 (0x060B23E4..0x060B2564, 384 bytes)
 *
 * CD-ROM / CDC status query routines (CDC_GetCurStat, CDC_GetLastStat,
 * CDC_GetPeriStat, and atomic double-read helper).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b23e4  (60B): DECOMPILED (PARTIAL 76% of 29 insns; same frame and
 *                          call sequence, minor SHC 5.0 vs SBL SHC scheduling)
 *   - FUN_060b2420  (14B): DECOMPILED (CLOSE 100%: 7/7 insns identical; only
 *                          the PC-relative mov.l displacement for FUN_060b7ae0
 *                          differs because retail places its pool mid-function
 *                          inside FUN_060b242e at 0x060B244C..0x060B245B)
 *   - FUN_060b242e  (72B): DECOMPILED (PARTIAL 58% of 36 insns; retail range
 *                          includes 16B mid-function literal pool at 0x060B244C)
 *   - FUN_060b2486 (130B): DECOMPILED (PARTIAL 53% of 65 insns; retail inlines
 *                          <machine.h> get_imask/set_imask via stc/ldc sr,
 *                          whereas this build uses extern sh2_ctrl.s helpers)
 */
#include "sh2.h"

extern void FUN_060b7a48(void);
extern void FUN_060b7a70(void);
extern void FUN_060b7b24(void);
extern void FUN_060b7ae0(void);
extern void FUN_060b7a24(void);
extern void FUN_060b7a5a(void);

extern int  _builtin_get_imask(void);
extern void _builtin_set_imask(int mask);

s32 FUN_060b2486(u32 *out);

typedef struct {
    u8 b[8];
} CdcReg_060b23e4;

/* ROM 0x060B23E4 */
// @func 0x060B23E4 DECOMPILED
s32 FUN_060b23e4(void *stat)
{
    CdcReg_060b23e4 cmd;
    CdcReg_060b23e4 resp;
    s32 ret;

    ((void (*)(void *))(void *)FUN_060b7a48)(&cmd);
    cmd.b[0] = 0;
    ret = ((s32 (*)(s32, void *, void *, s32))(void *)FUN_060b7a70)(0, &cmd, &resp, 1);
    ((void (*)(const void *, void *))(void *)FUN_060b7b24)(&resp, stat);
    return ret;
}

/* ROM 0x060B2420 */
// @func 0x060B2420 DECOMPILED
s32 FUN_060b2420(u32 arg)
{
    ((u32 (*)(u32))(void *)FUN_060b7ae0)(arg);
    return 0;
}

/* ROM 0x060B242E */
// @func 0x060B242E DECOMPILED
s32 FUN_060b242e(u8 *stat)
{
    u32 resp[2];
    s32 ret;

    ret = FUN_060b2486(resp);
    if (ret != 0)
        return ret;
    ((void (*)(const void *, void *))(void *)FUN_060b7b24)(resp, stat);
    if (*stat == 0xFF || (*stat & 0x20) == 0)
        ret = -8;
    return ret;
}

/* ROM 0x060B2486 */
// @func 0x060B2486 DECOMPILED
s32 FUN_060b2486(u32 *out)
{
    u32 tmp[2];
    s32 ret;
    s32 i;
    int imask;

    ret = -3;
    for (i = 0; i < 100; i++) {
        imask = _builtin_get_imask();
        _builtin_set_imask(15);
        ((void (*)(u32 *))(void *)FUN_060b7a24)(out);
        ((void (*)(u32 *))(void *)FUN_060b7a24)(tmp);
        _builtin_set_imask(imask);
        if (out[0] == tmp[0] && out[1] == tmp[1]) {
            ret = 0;
            break;
        }
    }
    return ret;
}

/* ROM 0x060B2514 (unlisted in config/symbols.txt; 80 bytes) */
s32 FUN_060b2514(u8 *hw)
{
    CdcReg_060b23e4 resp;
    CdcReg_060b23e4 cmd;
    s32 ret;

    ((void (*)(void *))(void *)FUN_060b7a48)(&cmd);
    cmd.b[0] = 1;
    ret = ((s32 (*)(s32, void *, void *))(void *)FUN_060b7a5a)(0, &cmd, &resp);
    hw[0] = resp.b[2];
    hw[1] = resp.b[3];
    hw[2] = resp.b[5];
    hw[3] = resp.b[6];
    hw[4] = resp.b[7];
    return ret;
}
