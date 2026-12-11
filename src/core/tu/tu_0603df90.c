/* Translation unit tu_0603df90 (0x0603DF90..0x0603E06C, 220 bytes)
 *
 * File load + audio/resource init helpers sharing the 18-word literal pool at
 * 0x0603E024..0x0603E06C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - Exact 220-byte TU layout and 100% byte-identical 72-byte literal pool
 *     (all 18 u32 pool words in exact retail order).
 *   - FUN_0603df90 (86B): DECOMPILED (95%; tail-call `mov.l`/`lds.l` order
 *     differs because constant function-pointer casts are evaluated before
 *     the epilogue restore, plus `r2` vs `r1` at `tst`).
 *   - FUN_0603dfe6 (60B): DECOMPILED (93%; first 42 bytes byte-identical,
 *     same tail-call `mov.l`/`lds.l` epilogue order difference).
 */
#include "sh2.h"

extern void FUN_06006830(void);
extern void FUN_06006da8(void);
extern void FUN_06006648(void);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_06006952(void);
extern void FUN_06006938(void);
extern void FUN_06041534(void);
extern void FUN_0604154e(void);
extern void FUN_06006a50(void);
extern void FUN_060067f0(void);
extern void FUN_06041670(void);

#define G_060A4CF0 (*(s32 *)0x060A4CF0)
#define G_060A48F3 (*(s8 *)0x060A48F3)

#define CALL_06006830 ((s32 (*)(const char *))(void *)FUN_06006830)
#define CALL_06006DA8 ((s32 (*)(s32, s32, s32, s32))(void *)FUN_06006da8)
#define CALL_06006648 ((s32 (*)(s32))(void *)FUN_06006648)
#define CALL_06042E00 ((void (*)(const char *, ...))(void *)FUN_06042e00)
#define CALL_06042E04 ((void (*)(void))(void *)FUN_06042e04)
#define CALL_06006952 ((void (*)(s32, s32, s32))(void *)FUN_06006952)
#define CALL_06006938 ((void (*)(s32))(void *)FUN_06006938)

#define CALL_06041534 ((void (*)(void))(void *)FUN_06041534)
#define CALL_0604154E ((void (*)(void))(void *)FUN_0604154e)
#define CALL_06006A50 ((void (*)(void))(void *)FUN_06006a50)
#define CALL_060067F0 ((void (*)(const char *, void *))(void *)FUN_060067f0)
#define CALL_06041670 ((void (*)(s32, void *))(void *)FUN_06041670)

/* ROM 0x0603DF90 */
// @func 0x0603DF90 DECOMPILED
void FUN_0603df90(void)
{
    s32 fh;
    s32 size;

    fh = CALL_06006830((const char *)0x060A94A0);
    size = CALL_06006DA8(fh, 0, 0, 0);
    G_060A4CF0 = CALL_06006648(size);
    if (G_060A4CF0 == 0) {
        CALL_06042E00((const char *)0x060A94AC);
        CALL_06042E04();
    }
    CALL_06006952(fh, G_060A4CF0, size);
    CALL_06006938(fh);
}

/* ROM 0x0603DFE6 */
// @func 0x0603DFE6 DECOMPILED
void FUN_0603dfe6(void)
{
    void *buf = (void *)0x00263800;

    if (G_060A48F3 == 1) {
        G_060A48F3 = 2;
        CALL_06041534();
        CALL_0604154E();
        CALL_06006A50();
        CALL_060067F0((const char *)0x060A94D0, buf);
        CALL_06041670(0, buf);
    }
}
