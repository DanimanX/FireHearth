/* Translation unit tu_060b8976 (0x060B8976..0x060B89E0, 106 bytes)
 *
 * GFS / stream object property setters sharing a literal pool at
 * 0x060B89C8 (FUN_060bf4f6). Also contains unlisted functions at
 * 0x060B8988, 0x060B89CC, and 0x060B89D6.
 */
#include "sh2.h"

extern void FUN_060b8586(u8 **p);
extern void FUN_060bf4f6(u8 **p, s32 a, s32 b);

/* ROM 0x060B8976 */
// @func 0x060B8976 DECOMPILED
void FUN_060b8976(u8 **p, u32 value)
{
    u8 *sub = *p + 0x34;
    *(u32 *)(sub + 0x34) = value;
    FUN_060b8586(p);
}

/* ROM 0x060B8988 (unlisted in symbols.txt) */
void FUN_060b8988(u8 **p, u32 v)
{
    u8 *hdr = *p;
    u8 *sub = hdr + 0x34;
    *(u32 *)(hdr + 0x28) = v;
    if (*(u32 *)(sub + 4) == 4)
        FUN_060bf4f6(p, -1, -1);
}

/* ROM 0x060B89A8 */
// @func 0x060B89A8 DECOMPILED
void FUN_060b89a8(u8 **p, u32 v)
{
    u8 *hdr = *p;
    u8 *sub = hdr + 0x34;
    *(u32 *)(hdr + 0x2C) = v;
    if (*(u32 *)(sub + 4) == 4)
        FUN_060bf4f6(p, -1, -1);
}

/* ROM 0x060B89CC (unlisted in symbols.txt) */
void FUN_060b89cc(u8 **p, u32 v)
{
    u8 *sub = *p + 0x34;
    *(u32 *)(sub + 0x44) = v;
}

/* ROM 0x060B89D6 (unlisted in symbols.txt) */
void FUN_060b89d6(u8 **p, u32 v)
{
    u8 *sub = *p + 0x34;
    *(u32 *)(sub + 0x40) = v;
}
