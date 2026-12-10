/* ROM 0x0603D098 */
// @func 0x0603D098 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(s16 x, s16 y, s32 tile_id);
extern void FUN_0603bdf4(s16 x0, s16 x1, s16 y0, s16 y1, s32 tile_id);
extern void FUN_0603d9f2(void);
extern void FUN_0603dcb8(void);
extern void FUN_0603df06(void);

/* Draws the three UI window frames anchored at (0x060A4D52, 0x060A4D54),
 * (0x060A4D56, 0x060A4D58), and (0x060A4D5A, 0x060A4D5C), invoking each
 * panel's content renderer (FUN_0603d9f2, FUN_0603dcb8, FUN_0603df06). */
void FUN_0603d098(void)
{
    s16 *px;
    s16 *py;

    px = (s16 *)0x060A4D52;
    py = (s16 *)0x060A4D54;

    FUN_0603bdbc(*px, *py, 13);
    FUN_0603bdbc((s16)(*px + 56), *py, 27);
    FUN_0603bdf4((s16)(*px + 120), (s16)(*px + 231), *py, (s16)(*py + 15), 15);
    FUN_0603bdbc((s16)(*px + 232), *py, 16);
    FUN_0603bdbc(*px, (s16)(*py + 16), 17);
    FUN_0603bdf4(*px, (s16)(*px + 15), (s16)(*py + 32), (s16)(*py + 55), 18);
    FUN_0603bdbc(*px, (s16)(*py + 56), 19);
    FUN_0603bdbc((s16)(*px + 16), (s16)(*py + 72), 20);
    FUN_0603bdf4((s16)(*px + 32), (s16)(*px + 223), (s16)(*py + 72), (s16)(*py + 79), 21);
    FUN_0603bdf4((s16)(*px + 232), (s16)(*px + 239), (s16)(*py + 32), (s16)(*py + 63), 22);
    FUN_0603bdbc((s16)(*px + 232), (s16)(*py + 64), 23);
    FUN_0603bdbc((s16)(*px + 224), (s16)(*py + 72), 24);
    FUN_0603bdf4((s16)(*px + 16), (s16)(*px + 231), (s16)(*py + 16), (s16)(*py + 71), 25);
    FUN_0603d9f2();

    px = (s16 *)0x060A4D56;
    py = (s16 *)0x060A4D58;

    FUN_0603bdbc(*px, *py, 33);
    FUN_0603bdbc((s16)(*px + 48), (s16)(*py + 16), 34);
    FUN_0603bdbc((s16)(*px + 64), (s16)(*py + 40), 35);
    FUN_0603bdbc((s16)(*px + 32), (s16)(*py + 40), 36);
    FUN_0603bdbc((s16)(*px + 112), (s16)(*py + 16), 37);
    FUN_0603bdbc((s16)(*px + 16), (s16)(*py + 16), 38);
    FUN_0603bdbc((s16)(*px + 232), *py, 16);
    FUN_0603bdbc((s16)(*px + 232), (s16)(*py + 32), 23);
    FUN_0603bdbc((s16)(*px + 224), (s16)(*py + 40), 24);
    FUN_0603bdbc(*px, (s16)(*py + 16), 18);
    FUN_0603bdbc(*px, (s16)(*py + 24), 19);
    FUN_0603bdbc((s16)(*px + 16), (s16)(*py + 40), 20);
    FUN_0603dcb8();

    px = (s16 *)0x060A4D5A;
    py = (s16 *)0x060A4D5C;

    FUN_0603bdbc(*px, *py, 28);
    FUN_0603bdf4(*px, (s16)(*px + 7), (s16)(*py + 16), (s16)(*py + 111), 29);
    FUN_0603bdbc((s16)(*px + 8), (s16)(*py + 16), 30);
    FUN_0603bdbc(*px, (s16)(*py + 112), 31);
    FUN_0603bdbc((s16)(*px - 8), (s16)(*py + 120), 32);
    FUN_0603bdbc((s16)(*px + 32), *py, 16);
    FUN_0603bdf4((s16)(*px + 32), (s16)(*px + 39), (s16)(*py + 32), (s16)(*py + 119), 22);
    FUN_0603df06();
}
