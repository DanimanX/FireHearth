/* ROM 0x060BBBC0 */
// @func 0x060BBBC0 DECOMPILED
#include "sh2.h"

extern u32 FUN_06055cf4(u32 *dest, u32 *src, u32 count);
extern u32 FUN_060bc3b2(u32 *dest, u32 *src);
extern u32 FUN_060bc34a(u32 *dest);
extern u32 FUN_060bc3e0(u32 *dest);
extern u32 FUN_060bc518(u32 *dest, u32 count, u32 *src, u32 *src2);
extern u32 FUN_060bca64(u32 *dest, u32 *src);
extern u32 FUN_060bce2a(void);

#define G_060BBCF4 (*(u16 *)0x060BBCF4)
#define G_060BBCF8 (*(u32 *)0x060BBCF8)
#define G_060BBCFC (*(u32 *)0x060BBCFC)

u32 FUN_060bbbc0(u32 *param)
{
    u32 local0;
    u32 local4;
    u32 local8;
    u32 local12;
    u32 local16;
    u32 local20;
    u32 local24;
    u32 local28;
    u32 local32;
    u32 local36;
    u32 local40;
    u32 local44;
    u32 local48;
    u32 local52;
    u32 local56;
    u32 local60;
    u32 *struct_base;
    u32 result;
    u32 byte_val;
    u32 ext_byte;
    u32 call_result;

    struct_base = param + 7;
    struct_base[0] = 0;
    struct_base[6] = 1;

    local0 = 0;
    local4 = 0;
    local8 = 0;
    local12 = 0;
    local16 = 0;
    local20 = 0;
    local24 = 0;
    local28 = 0;
    local32 = 0;
    local36 = 0;
    local40 = 0;
    local44 = 0;
    local48 = 0;
    local52 = 0;
    local56 = 0;
    local60 = 0;

    byte_val = *(u8 *)((u8 *)param + 14);
    local0 = byte_val;
    local4 = byte_val;
    local8 = byte_val;
    local12 = byte_val;
    local16 = byte_val;
    ext_byte = byte_val;

    call_result = FUN_06055cf4(struct_base + 4, &local0, 6);

    local28 = 0xFFFFFFFF;
    local32 = 0;
    local36 = 0;
    local40 = 0;
    local44 = 0;

    call_result = FUN_060bc3b2(struct_base + 7, &local4);
    if (call_result == 0) {
        result = 0;
        goto cleanup;
    }

    local16 = local4;

    call_result = FUN_060bc34a(&local0);
    if (call_result != 0) {
        FUN_060bc3e0(&local4);
        result = 0;
        goto cleanup;
    }

    local24 = local0;
    local60 = 0;
    local56 = struct_base[6];
    call_result = FUN_060bc518(&local12, struct_base[6], &local0, &local60);
    if (call_result != 0) {
        result = 0;
        goto cleanup;
    }

    call_result = FUN_060bca64(&local0, &local4);
    if (call_result != 0) {
        result = 0;
        goto cleanup;
    }

    call_result = FUN_060bce2a();

cleanup:
    return result;
}
