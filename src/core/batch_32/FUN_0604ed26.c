/* ROM 0x0604ED26 */
// @func 0x0604ED26 DECOMPILED
#include "sh2.h"

extern u32 FUN_060088c4(u32 value);
extern u32 FUN_06008edc(u32 obj, u32 field);
extern u32 FUN_06009108(u32 obj, u32 field);
extern u32 FUN_0600b432(u32 obj);

#define G_0604EDBE (*(u16 *)0x0604EDBE)
#define G_0604EDC0 (*(u16 *)0x0604EDC0)
#define G_0604EDC2 (*(u16 *)0x0604EDC2)
#define G_0604EDDC (*(u32 *)0x0604EDDC)
#define G_0604EDE0 (*(u32 *)0x0604EDE0)
#define G_0604EDE4 (*(u32 *)0x0604EDE4)

void FUN_0604ed26(u8 *obj)
{
    obj[16] = 0;
    obj[17] = 0;

    FUN_060088c4(*(u16 *)(obj + 20));

    FUN_06008edc(*(u32 *)(obj + G_0604EDBE), (u32)obj);

    FUN_06009108(*(u32 *)(obj + G_0604EDC0), (u32)obj);

    FUN_0600b432((u32)obj);
    FUN_0600b432((u32)(obj + 40));
    FUN_0600b432((u32)(obj + 52));

    *(u32 *)(obj + 72) = 0;
    *(u16 *)(obj + 78) = 0;
    *(u16 *)(obj + 80) = 0;
    obj[85] = 0;
    *(u16 *)(obj + 82) = 0;

    *(u32 *)(obj + 100) = *(u32 *)(obj + 120);

    *(u32 *)(obj + 104) = *(u32 *)(obj + 124) & G_0604EDDC;

    *(u16 *)(obj + 24) = *(u16 *)(obj + 24) & G_0604EDE0;
    *(u16 *)(obj + 24) = *(u16 *)(obj + 24) & G_0604EDE4;
    *(u16 *)(obj + 26) = *(u16 *)(obj + 26) | 4;

    *(u16 *)(obj + 18) = G_0604EDC2;
}
