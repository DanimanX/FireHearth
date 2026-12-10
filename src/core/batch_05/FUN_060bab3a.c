/* ROM 0x060BAB3A */
// @func 0x060BAB3A MATCHING
#include "sh2.h"

/* Sets +0x18 = v, clears +0x1C, and clears +0x34 if it was 6. */
typedef struct {
    u32 pad00[6];   /* 0x00 .. 0x14 */
    u32 f_18;       /* 0x18 */
    u32 f_1c;       /* 0x1C */
    u32 pad20[5];   /* 0x20 .. 0x30 */
    s32 f_34;       /* 0x34 */
} Obj_060bab3a;

void FUN_060bab3a(Obj_060bab3a *p, u32 v)
{
    p->f_18 = v;
    p->f_1c = 0;
    if (p->f_34 == 6)
        p->f_34 = 0;
}
