/* ROM 0x0603D54C */
// @func 0x0603D54C DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(s32, s32, s32);
extern void FUN_0603bdf4(s32, s32, s32, s32, s32);
extern void FUN_0603d7fc(s32, s32, u32);
extern void FUN_0603d842(s32, s32, u32);
extern void FUN_0603d874(s32, s32);
extern void FUN_0603d93c(s32, s32);

void FUN_0603d54c(void)
{
    volatile s16 *x_ptr;
    volatile s16 *y_ptr;

    x_ptr = (volatile s16 *)0x060A4D62;
    y_ptr = (volatile s16 *)0x060A4D64;

    FUN_0603bdbc(*x_ptr, *y_ptr, 13);
    FUN_0603bdbc(*x_ptr + 56, *y_ptr, 40);
    FUN_0603bdf4(*x_ptr + 128, *x_ptr + 279, *y_ptr, *y_ptr + 15, 15);
    FUN_0603bdbc(*x_ptr + 280, *y_ptr, 16);
    FUN_0603bdbc(*x_ptr, *y_ptr + 16, 17);
    FUN_0603bdf4(*x_ptr, *x_ptr + 15, *y_ptr + 32, *y_ptr + 119, 18);
    FUN_0603bdbc(*x_ptr, *y_ptr + 120, 19);
    FUN_0603bdbc(*x_ptr + 16, *y_ptr + 136, 20);
    FUN_0603bdf4(*x_ptr + 32, *x_ptr + 271, *y_ptr + 136, *y_ptr + 143, 21);
    FUN_0603bdf4(*x_ptr + 280, *x_ptr + 287, *y_ptr + 32, *y_ptr + 127, 22);
    FUN_0603bdbc(*x_ptr + 280, *y_ptr + 128, 23);
    FUN_0603bdbc(*x_ptr + 272, *y_ptr + 136, 24);
    FUN_0603bdf4(*x_ptr + 16, *x_ptr + 279, *y_ptr + 16, *y_ptr + 135, 25);
    FUN_0603bdbc(*x_ptr + 24, *y_ptr + 48, 41);
    FUN_0603bdbc(*x_ptr + 160, *y_ptr + 48, 42);
    FUN_0603d7fc(*x_ptr + 24, *y_ptr + 24, *(volatile u8 *)0x060A4D0C);
    FUN_0603d842(*x_ptr + 160, *y_ptr + 24, *(volatile u8 *)0x060A4D0B);
    FUN_0603d874(*x_ptr + 40, *y_ptr + 48);
    FUN_0603d93c(*x_ptr + 176, *y_ptr);
}
