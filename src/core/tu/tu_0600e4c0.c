/* Translation unit tu_0600e4c0 (0x0600E4C0..0x0600E670, 432 bytes) */
#include "sh2.h"

extern void FUN_060af756(s32 char_no, s32 color_mode, s32 color,
                         s32 width, s32 height, const void *src);
extern void FUN_06007ae8(s32 dst_off, s32 count, const void *src);
extern s32 mkr_strncmp(u32 a, u32 b, s32 n);
extern void FUN_060067f0(const char *name, u32 arg);

struct tbl_entry_e4c0 {
    s16 base_char;
    s8 pal_id[4];
};

struct slot_e4c0 {
    u32 base;
    u32 unk4;
    u32 sec0;
    u32 sec1;
    u32 sec2;
    u32 pal[4];
};

/* ROM 0x0600E4C0 */
/* @func 0x0600E4C0 DECOMPILED */
void FUN_0600e4c0(s32 load_palette)
{
    struct tbl_entry_e4c0 *tbl;
    struct tbl_entry_e4c0 *tbl_end;
    s32 rem;
    s32 char_no;
    s32 i;
    struct slot_e4c0 *slot;
    u32 base;
    u32 pal_tbl;
    s32 pal_count;
    s32 j;
    s32 *off_ptr;
    u8 *entry;

    tbl = (struct tbl_entry_e4c0 *)0x0605A6E4;
    tbl_end = tbl + 3;
    while (tbl < tbl_end) {
        char_no = *(u16 *)0x060A4836 + tbl->base_char;
        rem = 40;
        do {
            FUN_060af756(char_no, 0, 0, 16, 8, (const void *)0);
            char_no++;
            FUN_060af756(char_no, 0, 0, 16, 8, (const void *)0);
            char_no++;
            rem -= 2;
        } while (rem != 0);
        tbl++;
        *(u16 *)0x060A1432 = (u16)char_no;
    }

    for (i = 0; i < 3; i++) {
        slot = (struct slot_e4c0 *)(0x0609AA90 + (s32)(s8)(i * 36));
        base = *(u32 *)(0x0605A6C8 + (i << 3)) + 4U;
        slot->base = base;
        slot->unk4 = *(u32 *)(0x0605A6B8 + (i << 2));
        slot->sec0 = base + ((*(u32 *)(base + 0) >> 2) << 2);
        slot->sec1 = base + ((*(u32 *)(base + 8) >> 2) << 2);
        slot->sec2 = base + ((*(u32 *)(base + 16) >> 2) << 2);

        pal_tbl = slot->sec1;
        pal_count = *(s32 *)pal_tbl;
        tbl = (struct tbl_entry_e4c0 *)(0x0605A6E4 + (s32)(s8)(i * 6));
        off_ptr = (s32 *)(pal_tbl + 4U);

        for (j = 0; j < pal_count; j++) {
            entry = (u8 *)(pal_tbl + (u32)((*off_ptr / 4) << 2));
            if (*(s16 *)entry == tbl->pal_id[0]) {
                slot->pal[0] = (u32)(entry + 4);
            }
            if (*(s16 *)entry == tbl->pal_id[1]) {
                slot->pal[1] = (u32)(entry + 4);
            }
            if (*(s16 *)entry == tbl->pal_id[2]) {
                slot->pal[2] = (u32)(entry + 4);
            }
            if (*(s16 *)entry == tbl->pal_id[3]) {
                slot->pal[3] = (u32)(entry + 4);
            }
            if (load_palette != 0) {
                FUN_06007ae8((s32)*(s16 *)entry << 4, 16, (const void *)(entry + 4));
            }
            off_ptr++;
        }
    }
}

typedef struct {
    u32 a;
    u32 b;
} Pair_0605a6dc;

/* ROM 0x0600E61A */
/* @func 0x0600E61A DECOMPILED */
void FUN_0600e61a(void)
{
    Pair_0605a6dc *p = (Pair_0605a6dc *)0x0605A6DC;
    if (((s32 (*)(u32, u32, s32))(void *)mkr_strncmp)(p->a, p->b, 4) != 0) {
        ((void (*)(const char *, u32))(void *)FUN_060067f0)((const char *)0x0605C77E, p->b);
    }
}
