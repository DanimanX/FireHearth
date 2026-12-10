/* ROM 0x0600B07C */
// @func 0x0600B07C MATCHING
#include "sh2.h"

/* Stores two 16-bit fields at +0x48/+0x4A and duplicates two 32-bit fields
 * into (+0x64, +0x50) and (+0x68, +0x54).
 *
 * Verified byte-identical under Hitachi SHC 5.0r32 (-optimize=1 -speed). */
typedef struct {
    u8  pad0[72];
    s16 f48;
    s16 f4a;
    u8  pad1[4];
    u32 f50;
    u32 f54;
    u8  pad2[12];
    u32 f64;
    u32 f68;
} Obj_0600b07c;

void FUN_0600b07c(Obj_0600b07c *o, s16 a, s16 b, u32 c, u32 d)
{
    o->f48 = a;
    o->f4a = b;
    o->f50 = o->f64 = c;
    o->f54 = o->f68 = d;
}
