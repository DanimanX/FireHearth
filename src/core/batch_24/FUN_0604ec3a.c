/* ROM 0x0604EC3A */
// @func 0x0604EC3A DECOMPILED
#include "sh2.h"

extern u8 *FUN_06007f60(u32 obj);

/* Fills the element array of `obj`: the count is the byte at obj+245 and each
 * iteration allocates one record with the pool literal 0x0604ECAC =
 * 0x06007F60 (a 4-byte thunk forwarding to 0x06007F6C with r5 = 1):
 *
 *   e[12]  = 0;
 *   e[244] = obj[244];                   (word literal 0x0604EC94 = 244)
 *   e[245] = 0;                          (word literal 0x0604EC96 = 245)
 *   *(u16 *)(e + 236) = 20 * (i + 1);    (`add #-9,r0` from 245, then *5*4)
 *   *(u32 *)(e + 240) = obj;             (`add #4,r0`)
 *   *(u32 *)(e + 188) = 0;               (`add #-52,r0`)
 *
 * The loop test is at the bottom (`bra 0x0604EC7C` enters it) with
 * `cmp/ge r3,r12`, i.e. it repeats while i < (s8)obj[245] - the byte is loaded
 * with `mov.b`, which sign-extends. */
void FUN_0604ec3a(u8 *obj)
{
    s32 i;

    for (i = 0; i < (s8)obj[245]; i++) {
        u8 *e = FUN_06007f60((u32)obj);

        e[12] = 0;
        e[244] = obj[244];
        e[245] = 0;
        *(u16 *)(e + 236) = (u16)(20 * (i + 1));
        *(u32 *)(e + 240) = (u32)obj;
        *(u32 *)(e + 188) = 0;
    }
}
