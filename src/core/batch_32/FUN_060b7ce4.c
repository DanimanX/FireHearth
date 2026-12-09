/* ROM 0x060B7CE4 */
// @func 0x060B7CE4 DECOMPILED
#include "sh2.h"

#define G_060C556C (*(u32 *)0x060C556C)
#define G_060C4754 (*(u32 *)0x060C4754)
#define G_060C47D8 (*(u32 *)0x060C47D8)
#define G_060C47DC (*(u32 *)0x060C47DC)
#define G_060C47E0 (*(u32 *)0x060C47E0)
#define G_060C58D4 ((u32 *)0x060C58D4)
#define G_060C554C ((u32 *)0x060C554C)

extern void FUN_060b996c(void);
extern void FUN_060be504(void);
extern void FUN_060b7cae(void);
extern void FUN_060b7c58(void);
extern void FUN_060564ac(u32 *first, u32 *second);

/* Clears several work-RAM slots, runs the init helpers, then hands two
   work-RAM buffers to the final setup routine. */
void FUN_060b7ce4(void)
{
    u32 zero_value = 0;
    u32 *second_buffer;
    u32 *first_buffer;

    G_060C556C = zero_value;
    G_060C4754 = zero_value;
    G_060C47D8 = zero_value;
    G_060C47DC = zero_value;
    G_060C47E0 = zero_value;

    FUN_060b996c();
    FUN_060be504();
    FUN_060b7cae();
    FUN_060b7c58();

    second_buffer = G_060C58D4;
    first_buffer = G_060C554C;

    FUN_060564ac(first_buffer, second_buffer);
}
