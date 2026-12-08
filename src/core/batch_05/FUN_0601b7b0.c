/* ROM 0x0601B7B0 */
// @func 0x0601B7B0 DECOMPILED
#include "sh2.h"

/* Identical to FUN_0601b76c but against the record array one dword higher in
 * High Work RAM: ((u32 *)0x0609AB30)[index * 9] = value, again with the byte
 * offset squeezed through `exts.b`. */
#define G_0609AB30 0x0609AB30u

void FUN_0601b7b0(u32 value, u32 index)
{
    *(u32 *)(G_0609AB30 + (s32)(s8)(index * 36u)) = value;
}
