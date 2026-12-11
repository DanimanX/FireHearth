/* Translation unit tu_0603f15c (0x0603F15C..0x0603F2D4, 376 bytes) */
#include "sh2.h"

extern void FUN_060a9a4a(void);
extern void FUN_060067f0(void);
extern void FUN_0601dbae(void);

#define CALL_060A9A4A ((void (*)(u32, u32))(void *)FUN_060a9a4a)
#define CALL_060067F0 ((void (*)(const char *, u32))(void *)FUN_060067f0)
#define CALL_0601DBAE ((s32 (*)(s16))(void *)FUN_0601dbae)

typedef struct {
    char b[13];
} Rec_0603f182;

typedef struct {
    const char *p[4];
} Names_0603f1f6;

typedef struct {
    s16 v[58];
} Buf_0603f22e;

#define G_06074884 (*(u32 *)0x06074884)
#define G_06074888 (*(u32 *)0x06074888)
#define G_060A4D16 (*(s16 *)0x060A4D16)
#define G_060A4D18 (*(s16 *)0x060A4D18)
#define G_060A4D1A (*(s16 *)0x060A4D1A)
#define G_060BFC38 (*(u8 *)0x060BFC38)

/* ROM 0x0603F15C */
// @func 0x0603F15C DECOMPILED
void FUN_0603f15c(s16 n)
{
    u32 sum = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        sum += ((const u32 *)0x002C3220)[i];
    }

    CALL_060A9A4A(G_06074888, 0x002C3244 + sum);
}

/* ROM 0x0603F182 */
// @func 0x0603F182 DECOMPILED
void FUN_0603f182(s32 a)
{
    Rec_0603f182 rec;

    rec = *(const Rec_0603f182 *)0x060A95BE;

    if (a != 1) {
        rec.b[6] = (char)(G_060A4D18 / 10 + '0');
        rec.b[7] = (char)(G_060A4D18 % 10 + '0');
    }

    CALL_060067F0(rec.b, G_06074884);
}

/* ROM 0x0603F1F6 */
// @func 0x0603F1F6 DECOMPILED
void FUN_0603f1f6(void)
{
    Names_0603f1f6 names;

    names = *(const Names_0603f1f6 *)0x060A95CC;

    CALL_060067F0(names.p[G_060BFC38 - 1], G_06074888);
}

/* ROM 0x0603F22E */
// @func 0x0603F22E DECOMPILED
void FUN_0603f22e(void)
{
    Buf_0603f22e buf;
    s16 *p;

    buf = *(const Buf_0603f22e *)0x060A95DC;

    G_060A4D1A = 0;
    for (p = buf.v; p < buf.v + 58; p++) {
        if (CALL_0601DBAE(*p) == 1) {
            G_060A4D1A++;
        }
    }

    G_060A4D18 = (s16)(G_060A4D1A / 2);
    G_060A4D16 = G_060A4D1A;
}
