/* ROM 0x0602C818 */
// @func 0x0602C818 DECOMPILED
#include "sh2.h"

extern void FUN_060b37a8(void);
extern void FUN_060b2f44(u32);

#define G_060C904 (*(u16 *)0x060C904)

void FUN_0602c818(void)
{
    u16 iteration_count;
    u16 max_iterations;
    s16 stack_value;

    iteration_count = 0;
    max_iterations = G_060C904;

    do {
        FUN_060b2f44(0);
        FUN_060b37a8();
        iteration_count++;
        stack_value = 0;
    } while (iteration_count != max_iterations);
}
