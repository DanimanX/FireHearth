/* ROM 0x0602781A */
// @func 0x0602781A DECOMPILED
#include "sh2.h"

extern void FUN_06026dac(u32 src, u32 dst, u32 size);
extern void FUN_06026eca(u32 src, u32 offset);

/* Loads palette data from src into either the main buffer at *(u32*)0x06069BB8
 * (when slot == 1) or slot-indexed 512-byte buffer at 0x0609C21A + (slot << 9),
 * masking off bit 15 of every 16-bit entry. */
void FUN_0602781a(s32 slot, u32 src)
{
    u32 local_hdr[4];
    u32 *hdr_src;
    u32 size;
    u32 orig_size;
    u32 cnt;
    u16 *p;
    u32 buf;
    s16 *len_slot;

    hdr_src = (u32 *)0x060A7D94;
    local_hdr[0] = hdr_src[0];
    local_hdr[1] = hdr_src[1];
    local_hdr[2] = hdr_src[2];
    local_hdr[3] = hdr_src[3];
    (void)local_hdr;

    size = *(u32 *)0x0609C124 - 16;

    if (slot == 1) {
        buf = *(u32 *)0x06069BB8;
        FUN_06026dac(src, buf, size);
        cnt = size >> 1;
        *(u16 *)0x0609C218 = (u16)(cnt >> 8);
        p = (u16 *)(*(u32 *)0x06069BB8);
        while (cnt != 0) {
            *p &= 0x7FFF;
            p++;
            cnt--;
        }
    } else {
        orig_size = size;
        if (size > 512) {
            size = 512;
        }
        *(u16 *)(0x060A16B8 + ((u32)slot << 1)) = 1;
        len_slot = (s16 *)(0x060A16C2 + ((u32)slot << 1));
        *len_slot = (s16)size;
        buf = 0x0609C21A + ((u32)slot << 9);
        FUN_06026dac(src, buf, size);
        cnt = size >> 1;
        p = (u16 *)buf;
        while (cnt != 0) {
            *p &= 0x7FFF;
            p++;
            cnt--;
        }
        *len_slot = (s16)(*len_slot / 2);
        FUN_06026eca(src, *(u32 *)0x0609C120 + 16 + orig_size);
    }
}
