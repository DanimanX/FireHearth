/* ROM 0x0603C9F4 */
// @func 0x0603C9F4 DECOMPILED
#include "sh2.h"

#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060BFC32 (*(u8 *)0x060BFC32)
#define G_060A4D2C (*(u16 *)0x060A4D2C)
#define G_060A4D2A (*(u16 *)0x060A4D2A)
#define G_060A4D30 (*(u16 *)0x060A4D30)
#define G_060A4D2E (*(u16 *)0x060A4D2E)
#define G_060A4D34 (*(u16 *)0x060A4D34)
#define G_060A4D32 (*(u16 *)0x060A4D32)
#define G_060A4D38 (*(u16 *)0x060A4D38)
#define G_060A4D36 (*(u16 *)0x060A4D36)
#define G_060A4CF8 (*(u16 *)0x060A4CF8)
#define G_060BFC4A (*(u8 *)0x060BFC4A)
#define G_060A4D40 (*(u16 *)0x060A4D40)
#define G_060A4D3E (*(u16 *)0x060A4D3E)
#define G_060A4D3A (*(u16 *)0x060A4D3A)
#define G_060A4D3C (*(u16 *)0x060A4D3C)
#define G_060A4D42 (*(u16 *)0x060A4D42)
#define G_060A4D44 (*(u16 *)0x060A4D44)
#define G_0603CDCC (*(u16 *)0x0603CDCC)
#define G_0603CDCE (*(u16 *)0x0603CDCE)

extern void FUN_0603bdbc(u16 dest, u16 src, u16 count, u8 mode);
extern void FUN_0603bdf4(u16 dest, u16 src, u16 count, u8 mode, u16 extra);
extern void FUN_060307aa(u16 arg);
extern void FUN_0603d772(u16 dest, u16 src, u8 mode);
extern void FUN_0603d7ac(u16 dest, u16 src, u8 mode);
extern void FUN_0603d7d4(u16 dest, u16 src, u8 mode);
extern void FUN_0603bcec(void);
extern void FUN_06030a7a(u16 dest, u16 src, u8 mode, u8 param);
extern s16 FUN_06027f50(u16 arg);

void FUN_0603c9f4(void)
{
    u16 *ptr_a4cf8;
    u8 *ptr_bfc4a;
    s8 entry_index;
    s8 entry_offset;
    u8 entry_field6;
    u8 *entry_ptr;
    s8 flag10;
    u8 cond_val;
    u16 tmp;
    u16 *ptr_a4d34;
    u16 *ptr_a4d32;
    u16 *ptr_a4d38;
    u16 *ptr_a4d36;
    u16 *ptr_a4d40;
    u16 *ptr_a4d3e;
    u16 *ptr_a4d3a;
    u16 *ptr_a4d3c;
    u16 *ptr_a4d42;
    u16 *ptr_a4d44;
    u16 *ptr_bfbcc;
    u8 local_byte;

    ptr_bfbcc = (u16 *)0x060BFBCC;
    if (G_060BFBCC == 1)
        goto skip_init;

    entry_index = (s8)G_060BFC32;
    FUN_0603bdbc(G_060A4D2C, G_060A4D2A, (u16)((entry_index << 1) + 41), 0);

    entry_index = (s8)G_060BFC32;
    FUN_0603bdbc(G_060A4D30, G_060A4D2E, (u16)((entry_index << 1) + 42), 0);

skip_init:
    ptr_a4d34 = (u16 *)0x060A4D34;
    ptr_a4d32 = (u16 *)0x060A4D32;
    FUN_0603bdbc(*ptr_a4d32, *ptr_a4d34, 47, 0);

    FUN_0603bdbc(*ptr_a4d32, *ptr_a4d34 + 12, 48, 0);

    FUN_0603bdbc(*ptr_a4d32, *ptr_a4d34 + 12, 0, 0);

    FUN_060307aa(*ptr_a4d32 + 32);

    ptr_a4d38 = (u16 *)0x060A4D38;
    ptr_a4d36 = (u16 *)0x060A4D36;
    FUN_0603bdbc(*ptr_a4d36, *ptr_a4d38, 13, 0);

    FUN_0603bdf4(*ptr_a4d36 + 40, *ptr_a4d36 + 63, *ptr_a4d38, *ptr_a4d38 + 15, 14);

    FUN_0603bdbc(*ptr_a4d36 + 64, *ptr_a4d38, 15, 0);

    ptr_a4cf8 = (u16 *)0x060A4CF8;
    FUN_0603bdbc(*ptr_a4d36 - 64, *ptr_a4cf8 + 62, 8, 0);

    ptr_bfc4a = (u8 *)0x060BFC4A;
    entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
    entry_ptr = ptr_bfc4a + entry_offset;
    local_byte = *entry_ptr;

    if (local_byte == 0)
        goto skip_entry_block;

    flag10 = 1;

    ptr_a4d40 = (u16 *)0x060A4D40;
    ptr_a4d3e = (u16 *)0x060A4D3E;
    FUN_0603bdbc(*ptr_a4d3e, *ptr_a4d40, 28, 0);
    FUN_0603bdbc(*ptr_a4d3e + 72, *ptr_a4d40 - 8, 29, 0);
    FUN_0603bdbc(*ptr_a4d3e, *ptr_a4d40 + 16, 30, 0);
    FUN_0603bdbc(*ptr_a4d3e + 8, *ptr_a4d40 + 40, 31, 0);
    FUN_0603bdbc(*ptr_a4d3e + 48, *ptr_a4d40 + 40, 32, 0);
    FUN_0603bdbc(*ptr_a4d3e + 88, *ptr_a4d40 - 8, (u8)(local_byte + 32), 0);

    entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
    entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 5);
    cond_val = (entry_field6 & flag10) ? flag10 : 0;
    if (cond_val == flag10)
        FUN_0603d772(*ptr_a4d3e + 31, *ptr_a4d40 + 15, 0);

    entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
    entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 5);
    cond_val = (entry_field6 & 4) ? 1 : 0;
    if (cond_val == 1)
        FUN_0603d7ac(*ptr_a4d3e + 55, *ptr_a4d40 + 15, 0);

    entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
    entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 5);
    cond_val = (entry_field6 & 2) ? 1 : 0;
    if (cond_val == 1)
        FUN_0603d7d4(*ptr_a4d3e + 79, *ptr_a4d40 + 15, 0);

    FUN_0603bdbc(*ptr_a4d3e, *ptr_a4d40 - 8, (u8)(*ptr_a4cf8 + 57), 0);

skip_entry_block:
    ptr_a4d3a = (u16 *)0x060A4D3A;
    ptr_a4d3c = (u16 *)0x060A4D3C;
    FUN_0603bdbc(*ptr_a4d3a, *ptr_a4d3c, 16, 0);
    FUN_0603bdbc(*ptr_a4d3a, *ptr_a4d3c + 16, 17, 0);
    FUN_0603bdbc(*ptr_a4d3a + 88, *ptr_a4d3c, 18, 0);
    FUN_0603bdbc(*ptr_a4d3a + 104, *ptr_a4d3c + 16, 19, 0);
    FUN_0603bdbc(*ptr_a4d3a + 104, *ptr_a4d3c + 32, 20, 0);
    FUN_0603bdbc(*ptr_a4d3a + 16, *ptr_a4d3c + 40, 21, 0);
    FUN_0603bdbc(*ptr_a4d3a + 32, *ptr_a4d3c + 40, 22, 0);
    FUN_0603bdbc(*ptr_a4d3a + 24, *ptr_a4d3c, 24, 0);
    FUN_0603bdbc(*ptr_a4d3a + 16, *ptr_a4d3c + 16, 26, 0);

    entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
    entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 6);
    if (entry_field6 >= flag10)
        FUN_0603bcec();

    {
        void (*func_06030a7a)(u16, u16, u8, u8);
        u16 dest_base;
        u16 src_base;
        u16 dest_a;
        u16 src_a;

        func_06030a7a = (void (*)(u16, u16, u8, u8))0x06030A7A;
        src_base = *ptr_a4d3c;
        dest_a = *ptr_a4d40 + 16;

        entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
        entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 6);
        if (entry_field6 >= flag10)
        {
            func_06030a7a(dest_a, src_base, 0, 0);
        }
        else
        {
            FUN_0603bdbc(src_base, dest_a, 60, 0);
        }
    }

    {
        void (*func_06030a7a)(u16, u16, u8, u8);
        u16 dest_base;
        u16 src_base;
        u16 dest_a;
        u16 src_a;

        func_06030a7a = (void (*)(u16, u16, u8, u8))0x06030A7A;
        dest_base = *ptr_a4d40;

        entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
        entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 6);
        if (entry_field6 >= 2)
        {
            func_06030a7a(dest_base + 48, *ptr_a4d3c + 16, 1, 1);
        }
        else
        {
            FUN_0603bdbc(*ptr_a4d3c + 16, dest_base + 48, 60, 0);
        }
    }

    {
        void (*func_06030a7a)(u16, u16, u8, u8);
        u16 dest_base;
        u16 src_base;
        u16 dest_a;
        u16 src_a;

        func_06030a7a = (void (*)(u16, u16, u8, u8))0x06030A7A;
        dest_base = *ptr_a4d40;

        entry_offset = (s8)(*(s8 *)(ptr_a4cf8 + 1) * 6);
        entry_field6 = *(u8 *)(ptr_bfc4a + entry_offset + 6);
        if (entry_field6 >= 3)
        {
            func_06030a7a(dest_base + 80, *ptr_a4d3c + 16, 2, 2);
        }
        else
        {
            FUN_0603bdbc(*ptr_a4d3c + 16, dest_base + 80, 60, 0);
        }
    }

    ptr_a4d42 = (u16 *)0x060A4D42;
    ptr_a4d44 = (u16 *)0x060A4D44;
    FUN_0603bdbc(*ptr_a4d42, *ptr_a4d44, 16, 0);
    FUN_0603bdbc(*ptr_a4d42, *ptr_a4d44 + 16, 17, 0);
    FUN_0603bdbc(*ptr_a4d42 + G_0603CDCC, *ptr_a4d44, 18, 0);
    FUN_0603bdbc(*ptr_a4d42 + G_0603CDCE, *ptr_a4d44 + 16, 19, 0);
    FUN_0603bdbc(*ptr_a4d42 + G_0603CDCE, *ptr_a4d44 + 32, 20, 0);
    FUN_0603bdbc(*ptr_a4d42 + 16, *ptr_a4d44 + 40, 21, 0);
    FUN_0603bdbc(*ptr_a4d42 + 96, *ptr_a4d44 + 40, 22, 0);
    FUN_0603bdbc(*ptr_a4d42 + 32, *ptr_a4d44 + 40, 23, 0);
    FUN_0603bdbc(*ptr_a4d42 + 24, *ptr_a4d44, 25, 0);
    FUN_0603bdbc(*ptr_a4d42 + 80, *ptr_a4d44 + 16, 26, 0);
    FUN_0603bdbc(*ptr_a4d42 + 16, *ptr_a4d44 + 16, 27, 0);

    ptr_bfbcc = (u16 *)0x060BFBCC;
    tmp = FUN_06027f50(*ptr_bfbcc);
    if ((s16)tmp == 2)
    {
        FUN_0603bdbc(*ptr_a4d42 + 16, *ptr_a4d44 + 16, 60, 0);
        FUN_0603bdbc(*ptr_a4d42 + 48, *ptr_a4d44 + 16, 60, 0);
    }
    else
    {
        FUN_0603bdbc(*ptr_a4d42 + 16, *ptr_a4d44 + 16, 36, 0);
        FUN_0603bdbc(*ptr_a4d42 + 48, *ptr_a4d44 + 16, 37, 0);
    }

    FUN_0603bdbc(*ptr_a4d42 + 80, *ptr_a4d44 + 16, 38, 0);

    entry_field6 = *(u8 *)(ptr_bfc4a + 6);
    if (entry_field6 >= flag10)
    {
        ptr_bfbcc = (u16 *)0x060BFBCC;
        FUN_06027f50(*ptr_bfbcc);
    }
}
