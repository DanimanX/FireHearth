/* ROM 0x060BF4AC */
// @func 0x060BF4AC DECOMPILED
#include "sh2.h"

extern void FUN_060bf390(u16 key);

/* Compares bytes from src2 against src1 for count iterations,
   calling FUN_060bf390 with a key when a mismatch is found. */
void FUN_060bf4ac(u8 *dst, u8 *src1, s32 count)
{
    u16 key;
    u8 *p_src1;
    u8 *p_dst;
    s32 loop_counter;

    key = *(u16 *)0x060BF54A;
    p_dst = dst + 2;
    p_src1 = src1 + 2;
    loop_counter = count - 2;

    if (loop_counter < 0) {
        goto epilogue;
    }

    do {
        do {
            FUN_060bf390(key);
            if (*(u8 *)(p_src1 + 1) != *(u8 *)(p_dst + 1)) {
                p_dst += 1;
                p_src1 += 1;
                goto outer_loop;
            }
            p_dst += 1;
            p_src1 += 1;
outer_loop:
            loop_counter -= 1;
        } while (loop_counter >= 0);
    } while (0);

epilogue:
    ;
}
