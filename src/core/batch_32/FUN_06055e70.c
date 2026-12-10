/* ROM 0x06055E70 */
// @func 0x06055E70 DECOMPILED
#include "sh2.h"

#define CALL_06056528 ((void (*)(void))0x06056528)

void FUN_06055e70(u32 index, u32 param)
{
    if ((s32)param < 0) {
        /* param < 0: shift index left by 32 (always zero on 32-bit) */
        index <<= 32;
        if (index & 0x80000000) {
            /* bit 31 set: jump to 0x6055EB6 (not shown in listing) */
            return;
        }
        /* bit 31 clear: r0 = 0, fall through */
        index = 0;
    } else if ((s32)index >= 32) {
        /* index >= 32: shift index left by itself */
        index <<= index;
        if (index & 0x80000000) {
            /* bit 31 set: jump to 0x6055EB6 (not shown in listing) */
            return;
        }
        /* bit 31 clear: r0 = 0, fall through */
        index = 0;
    } else {
        /* 0 <= index < 32: rotate index left by param */
        index = (index << (param & 31)) | (index >> (32 - (param & 31)));
        if (index & 0x80000000) {
            /* bit 31 set: dispatch via table at HIGH_WORK_RAM + 0x6055EEE */
            u8 table_offset;
            u32 *table_base;
            table_offset = *(u8 *)(0x06055E68 + index - 24);
            table_base = (u32 *)0x06055EEE;
            ((void (*)(void))(table_base + table_offset))();
        } else {
            /* bit 31 clear: check if index > 8 */
            if ((s32)index > 8) {
                /* index > 8: call FUN_06056528 */
                CALL_06056528();
            } else {
                /* index <= 8: dispatch via table at HIGH_WORK_RAM + 0x6055EEE */
                u8 table_offset;
                u32 *table_base;
                table_offset = *(u8 *)(0x06055E68 + index - 24);
                table_base = (u32 *)0x06055EEE;
                ((void (*)(void))(table_base + table_offset))();
            }
        }
    }
}
