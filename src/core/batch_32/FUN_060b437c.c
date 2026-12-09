/* ROM 0x060B437C */
// @func 0x060B437C DECOMPILED
#include "sh2.h"

extern u32 FUN_060b8bae(void);
extern u32 FUN_060b817c(void);

/* Iterates up to 32 times calling FUN_060b8bae to get an object,
   then checks field at offset 8 for equality with 1.
   Returns 1 if match found, 0 otherwise.
   If initial count is negative, skips the loop and checks the first object. */
u32 FUN_060b437c(s32 initial_count)
{
    u32 iteration;
    u32 result;
    u32 obj;
    u32 field8;

    iteration = (u32)initial_count;

    if ((s32)initial_count < 0) {
        obj = FUN_060b817c();
        field8 = *(u32 *)((u8 *)obj + 8);
        result = field8;
    } else {
        result = 0;
        do {
            obj = FUN_060b8bae();
            if (obj == 0) {
                result = 1;
                goto done;
            }
            obj = FUN_060b817c();
            field8 = *(u32 *)((u8 *)obj + 8);
            if (field8 == 1) {
                result = 1;
                goto done;
            }
            iteration++;
        } while (iteration < 32);
        result = 0;
    done:
        ;
    }

    return result;
}
