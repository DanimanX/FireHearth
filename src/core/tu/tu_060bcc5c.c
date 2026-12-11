/* Translation unit tu_060bcc5c (0x060BCC5C..0x060BCFF4, 920 bytes) */
#include "sh2.h"

#define G_060C47F8    (*(u32 **)0x060C47F8)
#define G_060C47F8_U8 (*(u8 * volatile *)0x060C47F8)
#define G_060BCFE  (*(u16 *)0x060BCCFE)
#define G_0000FBFF (*(u32 *)0x0000FBFF)

extern u32 FUN_060bd840(void);
extern u32 FUN_060bd810(u16);
extern u32 FUN_060b7814(u32);
extern u32 FUN_060bc840(u32);
extern u32 FUN_06055c34(u32, u32, u32);
extern void FUN_060bcff4(void);
extern void FUN_060bd060(void);
extern void FUN_060bd1b0(void);
extern void FUN_060bd240(void);
extern void FUN_060bd368(void);
extern void FUN_060bd676(void);
extern void FUN_060bd498(void);
extern u32 FUN_060be362(u32 a, u32 b);
extern u32 FUN_060be280(u32 a);
extern u32 FUN_060bd8ba(void);
extern u32 FUN_060be1c0(u32 a, u32 b);

s32 FUN_060bcd4e(s32 selector);
void FUN_060bcdc6(u32 case_index);
void FUN_060bce5c(u32 *p_output_count);

/* @func 0x060BCC5C DECOMPILED */
u32 FUN_060bcc5c(void)
{
    u32 *work_ram;
    u32 *local_buf;
    u32 slot_index;
    u32 slot_count;
    u32 slot_limit;
    u32 result;
    u32 i;
    u32 buf_val;
    u32 field_val;
    u32 tmp;

    slot_index = 0;
    slot_count = 8;
    slot_limit = 30;
    work_ram = (u32 *)G_060C47F8;
    local_buf = &slot_index;

    if (work_ram[15] != 0) {
        work_ram[15] = work_ram[15] - 1;
        if ((s32)work_ram[15] >= 0) {
            FUN_060bd840();
            return 3;
        }
    }

    result = FUN_060bd810(G_060BCFE);
    if (result != 1) {
        FUN_060b7814(G_0000FBFF);
        FUN_060bc840((u32)(work_ram + 16));

        field_val = work_ram[19];
        if (field_val != 0) {
            tmp = work_ram[20];
            result = ((u32 (*)(u32, u32))tmp)((u32)work_ram, 20);
        } else {
            buf_val = local_buf[1];
            field_val = (buf_val & 0xF) == 10 ? 12 : 2;
        }
    } else {
        FUN_060bc840((u32)(local_buf + 1));
        buf_val = local_buf[1];
        field_val = (buf_val & 0xF) == 10 ? 12 : 2;
    }

    for (i = 0; i < slot_count; i++) {
        result = (u32)FUN_060bcd4e((s32)i);
        if (result != 0) {
            break;
        }
        tmp = ((u32 (*)(u32, u32, u32))FUN_060bcdc6)((u32)(work_ram + 16), (u32)(local_buf + 1), 12);
        if ((s32)tmp < 0) {
            return tmp;
        }
        if ((s32)local_buf[0] <= (s32)slot_limit) {
            return 1;
        }
    }

    if ((s32)slot_index >= 0) {
        return 1;
    }
    return 0;
}

/* @func 0x060BCD4E DECOMPILED */
/* Checks whether a selected 32-bit field in the structure pointed to by
 * 0x060C47F8 is zero. Returns 1 if the selected field is zero, or 0 if
 * non-zero (or if selector is outside 0..7). */
s32 FUN_060bcd4e(s32 selector)
{
    u8 *base;
    u32 val;

    switch (selector) {
    case 0:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0058);
        break;
    case 1:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0304);
        break;
    case 2:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x030C);
        break;
    case 3:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0328);
        break;
    case 4:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0338);
        break;
    case 5:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0348);
        break;
    case 6:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x01E0);
        break;
    case 7:
        base = G_060C47F8_U8;
        val = *(u32 *)(base + 0x0360);
        break;
    default:
        val = (u32)selector;
        break;
    }

    return (val == 0) ? 1 : 0;
}

/* @func 0x060BCDC6 DECOMPILED */
void FUN_060bcdc6(u32 case_index)
{
    switch (case_index) {
    case 0:
        ((void (*)(void))FUN_060bce5c)();
        break;
    case 1:
        FUN_060bcff4();
        break;
    case 2:
        FUN_060bd060();
        break;
    case 3:
        FUN_060bd1b0();
        break;
    case 4:
        FUN_060bd240();
        break;
    case 5:
        FUN_060bd368();
        break;
    case 6:
        FUN_060bd676();
        break;
    case 7:
        FUN_060bd498();
        break;
    default:
        break;
    }
}

/* @func 0x060BCE22 DECOMPILED */
/* 0x060C47F8 holds a pointer to the current object (or NULL); the argument is
 * stored 0x3C bytes into it, in the `rts` delay slot. */
void FUN_060bce22(u32 v)
{
    G_060C47F8[0x3C / 4] = v;
}

/* @func 0x060BCE2A DECOMPILED */
/* Configures the 0x00030000 region, then polls FUN_060bcc5c until it
 * returns something other than 1, programs 0 and returns the last poll
 * result.
 *
 * NOTE: config/symbols.txt gives this function 0x28 bytes, which cuts it at
 * the delay slot of the final `bsr` (0x060BCE52). The epilogue
 * (`mov r14,r0` / `lds.l @r15+,pr` / `rts` / pop r14) sits at
 * 0x060BCE54..0x060BCE5A and is part of this routine; the words
 * 0x060BCE46..0x060BCE4F are the literal pool, not code. */
s32 FUN_060bce2a(void)
{
    s32 r;

    FUN_060bce22(0x00030000);
    do {
        r = (s32)FUN_060bcc5c();
    } while (r == 1);
    FUN_060bce22(0);
    return r;
}

/* @func 0x060BCE5C DECOMPILED */
void FUN_060bce5c(u32 *p_output_count)
{
    u32 *work_base = (u32 *)G_060C47F8;
    u32 item_index = 0;
    u32 state_val;
    u32 entry_addr;
    u32 entry_field0;
    u32 entry_field8;
    u32 entry_field12;
    u32 byte_val;
    u32 result;
    u32 copy_idx;
    u32 total_items;
    u32 copied_count;

    copied_count = 0;

    do {
        state_val = work_base[22];

        if (state_val == 1) {
            entry_addr = 92 + item_index * 16;
            entry_field0 = *(u32 *)entry_addr;
            byte_val = *(u8 *)(entry_addr + 1);
            result = FUN_060be362(entry_field0, byte_val);
            if (result != 0) {
                goto done;
            }
            FUN_060bd8ba();
            *p_output_count = *p_output_count + 1;
            work_base[22] = 2;
        }

        state_val = work_base[22];

        if (state_val == 2) {
            entry_addr = 92 + item_index * 16;
            entry_field0 = *(u32 *)entry_addr;
            byte_val = *(u8 *)entry_field0;
            result = FUN_060be280(byte_val);
            if (result != 0) {
                goto done;
            }
            FUN_060bd8ba();
            *p_output_count = *p_output_count + 1;
            entry_field12 = *(u32 *)(entry_addr + 12);
            if (entry_field12 != 0) {
                work_base[22] = 3;
            } else {
                work_base[22] = 1;
            }
        }

        state_val = work_base[22];

        if (state_val == 3) {
            entry_addr = 92 + item_index * 16;
            entry_field0 = *(u32 *)entry_addr;
            entry_field8 = *(u32 *)(entry_field0 + 8);
            byte_val = *(u8 *)entry_field0;
            result = FUN_060be1c0(entry_field8, byte_val);
            if (result != 0) {
                goto done;
            }
            FUN_060bd8ba();
            *p_output_count = *p_output_count + 1;
            work_base[22] = 1;
        }

        item_index = item_index + 1;
        total_items = work_base[21];
    } while ((s32)item_index < (s32)total_items);

done:
    total_items = work_base[21];
    if ((s32)item_index < (s32)total_items) {
        copy_idx = 0;
        do {
            FUN_06055c34(
                92 + copy_idx * 16,
                92 + item_index * 16,
                16
            );
            item_index = item_index + 1;
            copy_idx = copy_idx + 1;
            total_items = work_base[21];
        } while ((s32)item_index < (s32)total_items);
        work_base[21] = copy_idx;
    } else {
        work_base[21] = 0;
    }

    result = (u32)FUN_060bd810(64);
    if (result != 0) {
        if (work_base[21] == 0) {
            work_base[22] = 0;
        }
    }
}
