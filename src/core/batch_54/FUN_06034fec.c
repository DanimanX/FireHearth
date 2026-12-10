/* ROM 0x06034FEC */
// @func 0x06034FEC DECOMPILED
#include "sh2.h"

/* Scans Saturn backup RAM directory entries matching the 12-byte prefix at
 * 0x060A8E4B, builds the 99-slot presence/attribute table at 0x060A4A5F, and
 * populates the compact list of valid slot indices at 0x060A49FC (padded with
 * 0xFF).  Also records debug line markers at 0x06074430 and in the 256-entry
 * trace ring buffer at 0x060A6CE8 (indexed by the u8 at 0x0607AF8C). */

typedef s32 (*bup_dir_fn)(u32 device, u8 *filename, u16 tbsize, u8 *dir);

extern u8  *FUN_06006664(u32 size, u32 flags);
extern u32  FUN_060311c6(void);
extern void thunk_thunk_FUN_06006706(void *ptr);
extern void FUN_060304a2(void);
extern void FUN_0603049c(void);

#define BUP_LIB_TABLE_PTR  (*(volatile u32 *)0x06000354)
#define DEBUG_LINE_REG     (*(volatile u16 *)0x06074430)
#define STATUS_WORD_7442E  (*(volatile u16 *)0x0607442E)
#define STATUS_WORD_A49D2  (*(volatile u16 *)0x060A49D2)
#define TRACE_IDX          (*(volatile u8  *)0x0607AF8C)
#define TRACE_BUF          ((volatile u32  *)0x060A6CE8)
#define PREFIX_SRC         ((const u8      *)0x060A8E4B)
#define VALID_SLOT_LIST    ((volatile u8   *)0x060A49FC)
#define SLOT_TABLE         ((volatile u8   *)0x060A4A5F)

void FUN_06034fec(void)
{
    u8 prefix[12];
    u8 *dir_buf;
    u8 *entry;
    bup_dir_fn bup_dir;
    u32 dev;
    s32 count;
    s32 i;
    s32 valid_count;
    u16 slot;
    u8 ch;
    u8 sep;
    u8 idx;

    for (i = 0; i < 12; i++) {
        prefix[i] = PREFIX_SRC[i];
    }

    DEBUG_LINE_REG = 0x07EC;
    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x000207ECUL;

    STATUS_WORD_A49D2 = 0;
    STATUS_WORD_7442E = 0;

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x000207F0UL;

    for (i = 0; i < 99; i++) {
        SLOT_TABLE[i * 2] = 0;
        SLOT_TABLE[i * 2 + 1] = 0;
    }

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x000207F5UL;

    dir_buf = FUN_06006664(0x0E10UL, 0);

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x000207FAUL;

    bup_dir = (bup_dir_fn)(*(volatile u32 *)(BUP_LIB_TABLE_PTR + 28));
    dev = FUN_060311c6();
    count = bup_dir(dev, prefix, 100, dir_buf);

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x000207FCUL;

    entry = dir_buf;
    for (i = 0; i < count; i++) {
        if (entry[8] == (u8)'_') {
            slot = 0;
        } else {
            slot = (u16)((u32)(u16)((u32)entry[8] - 48UL) * 100UL);
        }
        slot = (u16)(slot + ((u32)entry[9] - 48UL) * 10UL + ((u32)entry[10] - 48UL));

        SLOT_TABLE[(u32)slot * 2] = 1;

        ch = entry[16];
        if (ch >= (u8)'A' && ch <= (u8)'z') {
            sep = entry[19];
            if (sep == (u8)'/' || sep == (u8)'-') {
                SLOT_TABLE[(u32)slot * 2 + 1] = (u8)((ch - (u8)'A') << 1);
                if (sep == (u8)'/') {
                    SLOT_TABLE[(u32)slot * 2 + 1] =
                        (u8)(SLOT_TABLE[(u32)slot * 2 + 1] + 1);
                }
            }
        }
        entry += 36;
    }

    thunk_thunk_FUN_06006706(dir_buf);

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x0002080DUL;

    FUN_060304a2();
    FUN_0603049c();

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x0002080FUL;

    valid_count = 0;
    for (i = 0; i < 99; i++) {
        if (SLOT_TABLE[i * 2] == 1) {
            VALID_SLOT_LIST[valid_count] = (u8)i;
            valid_count++;
        } else {
            SLOT_TABLE[i * 2 + 1] = 0;
        }
    }

    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x00020819UL;

    for (i = valid_count; i < 99; i++) {
        VALID_SLOT_LIST[i] = 0xFF;
    }

    DEBUG_LINE_REG = 0x081B;
    idx = TRACE_IDX;
    TRACE_IDX = (u8)(idx + 1);
    TRACE_BUF[idx] = 0x0002081BUL;
}
