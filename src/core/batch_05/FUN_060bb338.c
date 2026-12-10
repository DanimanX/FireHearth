/* ROM 0x060BB338 */
// @func 0x060BB338 DECOMPILED
#include "sh2.h"

/* Returns field(+0x04) * field(+0x2C) - field(+0x08).  The product is a plain
 * 32-bit `mul.l`, so only the low half of the signed product is used; the
 * routine saves and restores MACL around it. */
typedef struct {
    s32 f_00;       /* 0x00 */
    s32 f_04;       /* 0x04 */
    s32 f_08;       /* 0x08 */
    s32 pad0c[8];   /* 0x0C .. 0x28 */
    s32 f_2c;       /* 0x2C */
} Obj_060bb338;

s32 FUN_060bb338(Obj_060bb338 *p)
{
    return p->f_2c * p->f_04 - p->f_08;
}
