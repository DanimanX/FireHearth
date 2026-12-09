/* ROM 0x06018FF0 */
// @func 0x06018FF0 DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM ((u8 *)0x0605DBAE)
#define G_0609AB09    (*(u8  *)0x0609AB09)
#define G_0609AB0A    (*(u8  *)0x0609AB0A)

extern s32 FUN_06007eb6(s32 a, s32 b, s32 c);
extern s32 FUN_06007e92(s32 a, s32 b, s32 c);
extern s32 FUN_06007ffc(s32 a);
extern s32 FUN_0602c8ca(s32 a);

void FUN_06018ff0(void)
{
    u8 *work_ram;
    s32 loop_index;
    s32 result;
    s32 entry;
    s32 field13;
    s32 next_entry;
    s32 *current_entry;
    s32 *next_ptr;
    s32 *base_ptr;
    s32 *next_base;

    loop_index = 0;
    work_ram = HIGH_WORK_RAM;
    base_ptr = (s32 *)work_ram;
    next_base = (s32 *)((u8 *)work_ram + 2);
    next_ptr = (s32 *)((u8 *)work_ram + 2);

    do {
        entry = FUN_06007eb6(0, 0, (s32)(*(u16 *)((u8 *)work_ram + (loop_index << 1))));
        result = entry;

        if (entry != 0) {
            current_entry = (s32 *)entry;
            field13 = (s32)(*(u8 *)((u8 *)entry + 13));

            if ((*(u16 *)((u8 *)work_ram + (loop_index << 1)) == *(u16 *)0x06090C2) ||
                field13 == -1 || field13 == 0) {
                result = entry;
            } else {
                result = FUN_0602c8ca(field13);
            }

            while (*(s32 *)((u8 *)result + 4) != 0) {
                next_entry = FUN_06007e92(0, 0, *(u16 *)next_ptr);
                result = next_entry;
                if (next_entry == 0) {
                    break;
                }
            }

            if (result != 0) {
                FUN_06007ffc(result);
                while (*(s32 *)((u8 *)result + 4) != 0) {
                    next_entry = FUN_06007e92(0, 0, *(u16 *)next_ptr);
                    result = next_entry;
                    if (next_entry == 0) {
                        break;
                    }
                }
            }
        }

        result = FUN_06007eb6(0, 0, *(u16 *)base_ptr);
        if (result != 0) {
            while (*(s32 *)((u8 *)result + 4) != 0) {
                next_entry = FUN_06007e92(0, 0, *(u16 *)next_base);
                result = next_entry;
                if (next_entry == 0) {
                    break;
                }
            }

            if (result != 0) {
                FUN_06007ffc(result);
                while (*(s32 *)((u8 *)result + 4) != 0) {
                    next_entry = FUN_06007e92(0, 0, *(u16 *)next_base);
                    result = next_entry;
                    if (next_entry == 0) {
                        break;
                    }
                }
            }
        }

        loop_index = loop_index + 1;
        base_ptr = base_ptr + 1;
        next_base = next_base + 1;
        next_ptr = next_ptr + 1;
    } while (loop_index < 9);

    G_0609AB09 = 0;
    G_0609AB0A = 0;
}
