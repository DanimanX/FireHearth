/* ROM 0x0602B79C */
// @func 0x0602B79C DECOMPILED
#include "sh2.h"

/* Publishes three work-RAM base pointers and asks FUN_06006952 to map the
 * argument into each of them.
 *   *(u32 *)0x060A4808 = 0x00293800   (pool 0x0602B8B8, literal 0x00293800)
 *   *(u32 *)0x060A480C = 0x00297800   (pool 0x0602B8C4)
 *   *(u32 *)0x060A4810 = 0x00297C00   (pool 0x0602B8C8)
 *   the first call reads the value back through 0x060A4808
 *   (`mov.l @r2,r5`) and passes r6 = 0x4000 (word literal 0x0602B8AE);
 *   the second and third reload their pointer cells (`mov.l @(4,r15),r5` /
 *   `mov.l @r15,r5` then `mov.l @r5,r5`) and pass r6 = 0x0400 (word literal
 *   0x0602B8B0).  All three `jsr @r13` (pool 0x0602B8CC = FUN_06006952)
 *   use `mov r14,r4` in the delay slot, i.e. arg1 is forwarded.  void. */
extern void FUN_06006952(u32 a, u32 b, u32 c);

void FUN_0602b79c(u32 a)
{
    *(u32 *)0x060A4808 = 0x00293800;
    *(u32 *)0x060A480C = 0x00297800;
    *(u32 *)0x060A4810 = 0x00297C00;

    FUN_06006952(a, *(u32 *)0x060A4808, 0x4000);
    FUN_06006952(a, *(u32 *)0x060A480C, 0x0400);
    FUN_06006952(a, *(u32 *)0x060A4810, 0x0400);
}
