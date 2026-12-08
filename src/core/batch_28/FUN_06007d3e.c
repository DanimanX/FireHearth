/* ROM 0x06007D3E */
// @func 0x06007D3E DECOMPILED
#include "sh2.h"

/* Resolves a 16-bit handle to its object, then to the record hung off
 * object+28, and builds a rendering entry for it.
 *
 * Evidence: FUN_060091a2(handle) returns the object in r14; a null object or a
 * null word at object+28 reports through FUN_06042e00(<volatile string>
 * address) + FUN_06042e04() and then keeps going.  FUN_06007ccc(object+4,
 * object+20) returns the destination handle in r12, which is handed to
 * FUN_06008edc(r12, 0, record) and FUN_06009108(r12, object).  The byte at
 * object+16 is mirrored to r12+135 and r12+134 (mov #16 -> add #119 / #-1),
 * the object pointer is stored at r12+192 (add #58 from 134) and
 * FUN_060092ae(object) is called last.  r12 is returned in r0. */
extern void *FUN_060091a2(u16 handle);
extern void  FUN_06042e00(u32 message);
extern void  FUN_06042e04(void);
extern u32   FUN_06007ccc(u32 base, u8 index);
extern void  FUN_06008edc(u32 handle, u32 arg, void *record);
extern void  FUN_06009108(u32 handle, void *object);
extern void  FUN_060092ae(void *object);

u32 FUN_06007d3e(u16 handle)
{
    u8 *object;
    u8 *record;
    u32 handle_out;

    object = (u8 *)FUN_060091a2(handle);
    if (object == 0) {
        FUN_06042e00(0x060A7564);
        FUN_06042e04();
    }

    record = *(u8 **)(object + 28);
    if (record == 0) {
        FUN_06042e00(0x060A7584);
        FUN_06042e04();
    }

    handle_out = FUN_06007ccc(*(u32 *)(record + 4), *(u8 *)(record + 20));
    FUN_06008edc(handle_out, 0, record);
    FUN_06009108(handle_out, object);

    *(u8 *)(handle_out + 135) = *(u8 *)(object + 16);
    *(u8 *)(handle_out + 134) = *(u8 *)(object + 16);
    *(u32 *)(handle_out + 192) = (u32)object;

    FUN_060092ae(object);
    return handle_out;
}
