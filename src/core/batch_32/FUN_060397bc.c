/* ROM 0x060397BC */
// @func 0x060397BC DECOMPILED
#include "sh2.h"

extern u32 FUN_06006830(const char *path);
extern u32 FUN_06006da8(u32 fp, s32 *a, s32 *b, s32 *c);
extern void *FUN_06006648(u32 size);
extern void FUN_06042e00(const char *fmt, ...);
extern void FUN_06042e04(void);
extern void FUN_06006952(u32 fp, void *dst, u32 len);
extern void FUN_06006938(u32 fp);

#define G_060A4CD8 (*(void **)0x060A4CD8)
#define G_060A4CD4 (*(void **)0x060A4CD4)
#define G_060A4CE0 (*(void **)0x060A4CE0)
#define G_060A4CDC (*(void **)0x060A4CDC)

void FUN_060397bc(void)
{
    u32 fp;
    u32 size;

    fp = FUN_06006830((const char *)0x060A9020);
    size = FUN_06006da8(fp, 0, 0, 0);
    G_060A4CD8 = FUN_06006648(size);
    if (G_060A4CD8 == 0) {
        FUN_06042e00((const char *)0x060A902C);
        FUN_06042e04();
    }
    FUN_06006952(fp, G_060A4CD8, size);
    FUN_06006938(fp);

    fp = FUN_06006830((const char *)0x060A9050);
    size = FUN_06006da8(fp, 0, 0, 0);
    G_060A4CD4 = FUN_06006648(size);
    if (G_060A4CD4 == 0) {
        FUN_06042e00((const char *)0x060A905C);
        FUN_06042e04();
    }
    FUN_06006952(fp, G_060A4CD4, size);
    FUN_06006938(fp);

    fp = FUN_06006830((const char *)0x060A9080);
    size = FUN_06006da8(fp, 0, 0, 0);
    G_060A4CE0 = FUN_06006648(size);
    if (G_060A4CE0 == 0) {
        FUN_06042e00((const char *)0x060A908C);
        FUN_06042e04();
    }
    FUN_06006952(fp, G_060A4CE0, size);
    FUN_06006938(fp);

    fp = FUN_06006830((const char *)0x060A90B0);
    size = FUN_06006da8(fp, 0, 0, 0);
    G_060A4CDC = FUN_06006648(size);
    if (G_060A4CDC == 0) {
        FUN_06042e00((const char *)0x060A90BC);
        FUN_06042e04();
    }
    FUN_06006952(fp, G_060A4CDC, size);
    FUN_06006938(fp);
}
