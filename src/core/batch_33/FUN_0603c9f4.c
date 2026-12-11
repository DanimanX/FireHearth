/* ROM 0x0603C9F4 */
// @func 0x0603C9F4 DECOMPILED
#include "sh2.h"

#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFC32 (*(s8 *)0x060BFC32)
#define G_060A4D2C (*(s16 *)0x060A4D2C)
#define G_060A4D2A (*(s16 *)0x060A4D2A)
#define G_060A4D30 (*(s16 *)0x060A4D30)
#define G_060A4D2E (*(s16 *)0x060A4D2E)
#define G_060A4D34 (*(s16 *)0x060A4D34)
#define G_060A4D32 (*(s16 *)0x060A4D32)
#define G_060A4D38 (*(volatile s16 *)0x060A4D38)
#define G_060A4D36 (*(volatile s16 *)0x060A4D36)
#define G_060A4CF8 (*(s16 *)0x060A4CF8)
#define G_060A4CF9 (*(s8 *)0x060A4CF9)
#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_060A4D40 (*(s16 *)0x060A4D40)
#define G_060A4D3E (*(s16 *)0x060A4D3E)
#define G_060A4D3A (*(s16 *)0x060A4D3A)
#define G_060A4D3C (*(s16 *)0x060A4D3C)
#define G_060A4D42 (*(s16 *)0x060A4D42)
#define G_060A4D44 (*(s16 *)0x060A4D44)

extern void FUN_0603bdbc(s16 x, s16 y, s16 z);
extern void FUN_0603bdf4(s16 x1, s16 x2, s16 y1, s16 y2, s16 z);
extern void FUN_060307aa(s16 a, s16 b);
extern void FUN_0603d772(s16 x, s16 y);
extern void FUN_0603d7ac(s16 x, s16 y);
extern void FUN_0603d7d4(s16 x, s16 y);
extern void FUN_0603bcec(void);
extern void FUN_06030a7a(s16 x, s16 y, s16 row, s16 col);
extern s16 FUN_06027f50(s16 idx);

typedef union {
    s16 w;
    s8 b[2];
} U_a4cf8;

void FUN_0603c9f4(void)
{
    U_a4cf8 *ptr_a4cf8;
    s8 *ptr_bfc4a;
    s8 local_byte;
    s16 *ptr_a4d34;
    s16 *ptr_a4d32;
    s16 *ptr_a4d38;
    s16 *ptr_a4d36;
    s16 *ptr_a4d40;
    s16 *ptr_a4d3e;
    s16 *ptr_a4d3a;
    s16 *ptr_a4d3c;
    s16 *ptr_a4d42;
    s16 *ptr_a4d44;
    s16 x_tmp;

    if (G_060BFBCC != 1)
    {
        FUN_0603bdbc(G_060A4D2A, G_060A4D2C, (s16)((G_060BFC32 << 1) + 41));
        FUN_0603bdbc(G_060A4D2E, G_060A4D30, (s16)((G_060BFC32 << 1) + 42));
    }

    ptr_a4d34 = (s16 *)0x060A4D34;
    ptr_a4d32 = (s16 *)0x060A4D32;
    FUN_0603bdbc(*ptr_a4d32, *ptr_a4d34, 47);
    FUN_0603bdbc(*ptr_a4d32, (s16)(*ptr_a4d34 + 12), 48);
    FUN_060307aa((s16)(*ptr_a4d32 + 32), (s16)(*ptr_a4d34 + 12));

    ptr_a4d38 = (s16 *)0x060A4D38;
    ptr_a4d36 = (s16 *)0x060A4D36;
    FUN_0603bdbc(*ptr_a4d36, *ptr_a4d38, 13);
    FUN_0603bdf4(G_060A4D36 + 40, G_060A4D36 + 63, G_060A4D38, G_060A4D38 + 15, 14);
    FUN_0603bdbc((s16)(*ptr_a4d36 + 64), *ptr_a4d38, 15);

    ptr_a4cf8 = (U_a4cf8 *)0x060A4CF8;
    FUN_0603bdbc((s16)(*ptr_a4d36 + 8), (s16)(*ptr_a4d38 - 64), (s16)(ptr_a4cf8->w + 62));

    ptr_bfc4a = G_060BFC4A;
    local_byte = ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10)];
    if ((u16)local_byte != 0)
    {
        ptr_a4d40 = (s16 *)0x060A4D40;
        ptr_a4d3e = (s16 *)0x060A4D3E;
        FUN_0603bdbc(*ptr_a4d3e, *ptr_a4d40, 28);
        FUN_0603bdbc((s16)(*ptr_a4d3e + 72), (s16)(*ptr_a4d40 - 8), 29);
        FUN_0603bdbc(*ptr_a4d3e, (s16)(*ptr_a4d40 + 16), 30);
        FUN_0603bdbc((s16)(*ptr_a4d3e + 8), (s16)(*ptr_a4d40 + 40), 31);
        FUN_0603bdbc((s16)(*ptr_a4d3e + 48), (s16)(*ptr_a4d40 + 40), 32);
        FUN_0603bdbc((s16)(*ptr_a4d3e + 88), (s16)(*ptr_a4d40 - 8), (s16)(local_byte + 32));

        if (((ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 5] & 1) ? 1 : 0) == 1)
            FUN_0603d772((s16)(*ptr_a4d3e + 31), (s16)(*ptr_a4d40 + 15));
        if (((ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 5] & 4) ? 1 : 0) == 1)
            FUN_0603d7ac((s16)(*ptr_a4d3e + 55), (s16)(*ptr_a4d40 + 15));
        if (((ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 5] & 2) ? 1 : 0) == 1)
            FUN_0603d7d4((s16)(*ptr_a4d3e + 79), (s16)(*ptr_a4d40 + 15));

        FUN_0603bdbc(*ptr_a4d3e, (s16)(*ptr_a4d40 - 8), (s16)(ptr_a4cf8->w + 57));
    }

    ptr_a4d3a = (s16 *)0x060A4D3A;
    ptr_a4d3c = (s16 *)0x060A4D3C;
    FUN_0603bdbc(*ptr_a4d3a, *ptr_a4d3c, 16);
    FUN_0603bdbc(*ptr_a4d3a, (s16)(*ptr_a4d3c + 16), 17);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 88), *ptr_a4d3c, 18);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 104), (s16)(*ptr_a4d3c + 16), 19);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 104), (s16)(*ptr_a4d3c + 32), 20);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 16), (s16)(*ptr_a4d3c + 40), 21);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 32), (s16)(*ptr_a4d3c + 40), 22);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 24), *ptr_a4d3c, 24);
    FUN_0603bdbc((s16)(*ptr_a4d3a + 16), (s16)(*ptr_a4d3c + 16), 26);

    if (ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 6] >= 1)
        FUN_0603bcec();

    x_tmp = (s16)(*ptr_a4d3a + 16);
    if (ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 6] >= 1)
        FUN_06030a7a(x_tmp, (s16)(*ptr_a4d3c + 16), ptr_a4cf8->w, 0);
    else
        FUN_0603bdbc(x_tmp, (s16)(*ptr_a4d3c + 16), 60);

    if (ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 6] >= 2)
        FUN_06030a7a((s16)(*ptr_a4d3a + 48), (s16)(*ptr_a4d3c + 16), ptr_a4cf8->w, 1);
    else
        FUN_0603bdbc((s16)(*ptr_a4d3a + 48), (s16)(*ptr_a4d3c + 16), 60);

    if (ptr_bfc4a[(s8)(ptr_a4cf8->b[1] * 10) + 6] >= 3)
        FUN_06030a7a((s16)(*ptr_a4d3a + 80), (s16)(*ptr_a4d3c + 16), ptr_a4cf8->w, 2);
    else
        FUN_0603bdbc((s16)(*ptr_a4d3a + 80), (s16)(*ptr_a4d3c + 16), 60);

    ptr_a4d42 = (s16 *)0x060A4D42;
    ptr_a4d44 = (s16 *)0x060A4D44;
    FUN_0603bdbc(*ptr_a4d42, *ptr_a4d44, 16);
    FUN_0603bdbc(*ptr_a4d42, (s16)(*ptr_a4d44 + 16), 17);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 152), *ptr_a4d44, 18);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 168), (s16)(*ptr_a4d44 + 16), 19);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 168), (s16)(*ptr_a4d44 + 32), 20);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 16), (s16)(*ptr_a4d44 + 40), 21);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 96), (s16)(*ptr_a4d44 + 40), 22);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 32), (s16)(*ptr_a4d44 + 40), 23);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 24), *ptr_a4d44, 25);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 80), (s16)(*ptr_a4d44 + 16), 26);
    FUN_0603bdbc((s16)(*ptr_a4d42 + 16), (s16)(*ptr_a4d44 + 16), 27);

    if (FUN_06027f50(*(s16 *)0x060BFBCC) == 2)
    {
        FUN_0603bdbc((s16)(*ptr_a4d42 + 16), (s16)(*ptr_a4d44 + 16), 60);
        FUN_0603bdbc((s16)(*ptr_a4d42 + 48), (s16)(*ptr_a4d44 + 16), 60);
    }
    else
    {
        FUN_0603bdbc((s16)(*ptr_a4d42 + 16), (s16)(*ptr_a4d44 + 16), 36);
        FUN_0603bdbc((s16)(*ptr_a4d42 + 48), (s16)(*ptr_a4d44 + 16), 37);
    }

    FUN_0603bdbc((s16)(*ptr_a4d42 + 80), (s16)(*ptr_a4d44 + 16), 38);

    if (ptr_bfc4a[6] >= 1)
    {
        FUN_06027f50(*(s16 *)0x060BFBCC);
    }
}
