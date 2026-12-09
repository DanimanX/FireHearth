/* ROM 0x0604E4F8 */
// @func 0x0604E4F8 DECOMPILED
#include "sh2.h"

#define G_0604E5BA (*(u16 *)0x0604E5BA)
#define G_0604E5BC (*(u16 *)0x0604E5BC)
#define G_0604E5BE (*(u16 *)0x0604E5BE)
#define G_0604E5C0 (*(u16 *)0x0604E5C0)
#define G_0604E5C2 (*(u16 *)0x0604E5C2)

extern u32 FUN_06007d3e(u16 arg);
extern u32 FUN_0600b424(u32 arg1, u32 arg2);
extern u32 FUN_06056308(u8 arg);
extern u32 FUN_0600a590(u32 arg);
extern void FUN_0600ab36(u32 arg1, u32 arg2) __attribute__((noreturn));

void FUN_0604e4f8(u32 *entity)
{
    u32 *struct_base;
    u32 field_28;
    u32 result;
    u32 mask;
    u32 case_type;
    u32 tail_result;

    struct_base = *(u32 **)((u8 *)entity + G_0604E5BA);
    case_type = FUN_06056308(*(u8 *)((u8 *)struct_base + 8));
    mask = G_0604E5BC;
    result = (case_type & mask) + struct_base;

    if (result == 0) {
        result = FUN_06007d3e(G_0604E5BE);
        FUN_0600b424(result, result + 28);
        field_28 = *(u32 *)((u8 *)result + 28);
        field_28 = field_28 - 0x00080000;
        *(u32 *)((u8 *)result + 28) = field_28;
    } else if (result == 1) {
        result = FUN_06007d3e(G_0604E5C0);
        FUN_0600b424(result, result + 28);
        field_28 = *(u32 *)((u8 *)result + 28);
        field_28 = field_28 - 0x00080000;
        *(u32 *)((u8 *)result + 28) = field_28;
    } else if (result == 2) {
        result = FUN_06007d3e(G_0604E5BE);
        FUN_0600b424(result, result + 28);
        field_28 = *(u32 *)((u8 *)result + 28);
        field_28 = field_28 - 0x00080000;
        *(u32 *)((u8 *)result + 28) = field_28 - 0x00080000;
        *(u8 *)((u8 *)result + 96) = 1;
        *(u8 *)((u8 *)result + 114) = 48;
        *(u8 *)((u8 *)result + 105) = 0;
    } else {
        *(u8 *)((u8 *)entity + G_0604E5C2) = 17;
        tail_result = FUN_0600a590(entity);
        if ((s32)tail_result >= 0) {
            FUN_0600ab36(entity, tail_result);
        }
    }
}
