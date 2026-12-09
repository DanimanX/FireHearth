/* ROM 0x0603CF78 */
// @func 0x0603CF78 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(u16 *dest, u16 *src, u16 src_offset, u16 channel);
extern void FUN_0603bdf4(u16 *dest, u16 *src, u16 src_offset, u16 src2_offset, u16 *src3, u16 channel);

#define G_060A4D4E (*(u16 *)0x060A4D4E)
#define G_060A4D50 (*(u16 *)0x060A4D50)
#define G_0603D07A (*(u16 *)0x0603D07A)
#define G_0603D07C (*(u16 *)0x0603D07C)
#define G_0603D07E (*(u16 *)0x0603D07E)
#define G_0603D080 (*(u16 *)0x0603D080)
#define G_0603D082 (*(u16 *)0x0603D082)
#define G_0603D084 (*(u16 *)0x0603D084)

void FUN_0603cf78(void)
{
    u16 *base_a;
    u16 *base_b;
    u16 offset_7e;

    base_a = (u16 *)0x060A4D4E;
    base_b = (u16 *)0x060A4D50;

    FUN_0603bdbc(base_a, base_b, G_060A4D4E, 13);
    FUN_0603bdbc(base_a, base_b + 56, G_060A4D4E, 14);

    offset_7e = G_0603D07E;

    FUN_0603bdf4(base_a, base_b, G_0603D07A, G_0603D07C, base_a + offset_7e, 15);
    FUN_0603bdbc(base_a, base_b, G_060A4D4E, 16);
    FUN_0603bdbc(base_a, base_b + 16, G_060A4D4E, 17);
    FUN_0603bdf4(base_a, base_b, G_060A4D4E + offset_7e, G_060A4D4E + 32, base_a + offset_7e, 18);
    FUN_0603bdbc(base_a, base_b + 104, G_060A4D4E, 19);
    FUN_0603bdbc(base_a, base_b + 120, G_060A4D4E, 20);
    FUN_0603bdf4(base_a, base_b, G_060A4D4E + 32, G_060A4D4E + 120, base_a + G_0603D080, 21);
    FUN_0603bdf4(base_a, base_b, G_060A4D4E + 32, G_060A4D4E + offset_7e, base_a + G_0603D082, 22);
    FUN_0603bdbc(base_a, base_b + 112, G_060A4D4E, 23);
    FUN_0603bdbc(base_a, base_b + 120, G_060A4D4E, 24);
    FUN_0603bdf4(base_a, base_b, G_060A4D4E + 16, G_060A4D4E + G_0603D084, base_a + G_0603D07A, 25);
}
