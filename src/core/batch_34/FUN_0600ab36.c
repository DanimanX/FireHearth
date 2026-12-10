/* ROM 0x0600AB36 */
// @func 0x0600AB36 DECOMPILED
#include "sh2.h"

/* Spawns an entity with update callback 0x0600A668, copies 284 bytes from
 * src+20 into the new entity, initializes its header and rendering fields
 * from FUN_060097d8(0), links src and arg2, and triggers FUN_0602c84c(3, 12, 0). */
extern void *FUN_06005308(void *callback, s32 list_id);
extern void  FUN_06055f78(void *dst, const void *src, s32 len);
extern void *FUN_060097d8(s32 arg);
extern void  FUN_0602c84c(s32 a0, s32 a1, s32 a2);

void FUN_0600ab36(u8 *src, u32 arg2)
{
    u8 *ent;
    u8 *obj;
    u8  val;

    ent = (u8 *)FUN_06005308((void *)0x0600A668, 2);
    FUN_06055f78(ent + 20, src + 20, 284);

    *(u8 *)(ent + 14) = 0;
    *(u8 *)(ent + 13) = 0;
    *(u8 *)(ent + 12) = 0;
    *(u8 *)(ent + 17) = 0;
    *(u8 *)(ent + 16) = 0;
    *(u16 *)(ent + 18) = 0;

    obj = (u8 *)FUN_060097d8(0);
    *(u16 *)(ent + 20) = *(u16 *)(obj + 0);
    *(u32 *)(ent + 68) = *(u32 *)(obj + 8);
    *(u32 *)(ent + 64) = 0;
    *(s16 *)(ent + 82) = -3;
    *(u16 *)(ent + 132) = *(u16 *)(obj + 12);

    val = *(u8 *)(obj + 16);
    *(u8 *)(ent + 135) = val;
    *(u8 *)(ent + 134) = val;
    *(u32 *)(ent + 192) = (u32)obj;

    *(u32 *)(ent + 236) = (u32)src;
    *(u16 *)(ent + 240) = (u16)arg2;

    FUN_0602c84c(3, 12, 0);
}
