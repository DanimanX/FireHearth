/* ROM 0x06027F16 */
// @func 0x06027F16 DECOMPILED
#include "sh2.h"

/* Word load from an array of 52-byte records at 0x06068B1C:
 *   return *(u32 *)(0x06068B1C + (s16)(index * 52));
 * The ROM scales with a signed 16x16 multiply (`muls.w`) whose product is
 * truncated to a signed short before being added to the base; the truncation
 * is carried over unchanged here (only the low 16 bits of the product can
 * reach the address). */
#define G_06068B1C 0x06068B1Cu

u32 FUN_06027f16(u32 index)
{
    return *(u32 *)(G_06068B1C + (s16)(index * 52u));
}
