/* Translation unit tu_0602d184 (0x0602D184..0x0602D428) */
#include "sh2.h"

extern void gfs_close(void);
extern void FUN_060b34be(void);
extern void FUN_06006b28(void);
extern void gfs_open(void);
extern void FUN_06006e04(void);
extern void FUN_060b4ae8(void);
extern void FUN_060b4e82(void);
extern void FUN_060b51fa(void);
extern void FUN_0602d148(void);
extern void FUN_0602cf94(void);
extern void FUN_0602ce70(void);
extern void FUN_060b4ffe(void);
extern void FUN_060b4f6c(void);

#define G_060A4920 (*(volatile u32 *)0x060A4920)
#define G_060A4924 (*(volatile u8 *)0x060A4924)
#define G_0609E1BC (*(volatile s32 *)0x0609E1BC)
#define G_060A7E48 ((u8 *)0x060A7E48)
#define G_2609D158 ((volatile u8 *)0x2609D158)

/* @func 0x0602D184 DECOMPILED */
void FUN_0602d184(u16 arg0, u8 arg1, u8 arg2)
{
    s32 sect_size;
    s32 num_sects;
    s32 rem_bytes;
    u8 dir_info[4];
    u8 cmd[10];
    s32 i;
    u32 num;
    s32 fid;
    u32 handle;
    s32 total;

    if (G_060A4920 != 0) {
        ((void (*)(u32))(void *)gfs_close)(G_060A4920);
        G_060A4920 = 0;
    }

    G_2609D158[8] = arg1;
    G_2609D158[9] = arg1;
    G_2609D158[10] = 1;

    cmd[0] = 6;
    cmd[1] = 7;
    cmd[2] = arg2;
    cmd[3] = 0;
    *(u16 *)(cmd + 4) = 0x7800;
    cmd[6] = 2;
    cmd[7] = 0;
    cmd[8] = 2;
    cmd[9] = 0;

    for (i = 0; i < 100; i++) {
        if (((u8 (*)(u8 *))(void *)FUN_060b34be)(cmd) == 0) {
            break;
        }
    }

    num = (u32)arg0 + 1;
    G_060A7E48[4] = (u8)((num / 1000) + '0');
    G_060A7E48[5] = (u8)(((num / 100) % 10) + '0');
    G_060A7E48[6] = (u8)(((num % 100) / 10) + '0');
    G_060A7E48[7] = (u8)((num % 10) + '0');

    fid = ((s32 (*)(void *, u8 *))(void *)FUN_06006b28)(dir_info, G_060A7E48);
    if (fid < 0) {
        G_060A4924 = 1;
        return;
    }

    handle = ((u32 (*)(s32))(void *)gfs_open)(fid);
    G_060A4920 = handle;
    if (handle == 0) {
        ((void (*)(void *, u8 *))(void *)FUN_06006e04)((void *)0x060A7E20, G_060A7E48);
    }

    ((void (*)(u32, s32 *, s32 *, s32 *))(void *)FUN_060b4ae8)(G_060A4920, &sect_size, &num_sects, &rem_bytes);
    ((void (*)(u32, s32))(void *)FUN_060b4e82)(G_060A4920, sect_size);
    ((void (*)(u32, s32))(void *)FUN_060b51fa)(G_060A4920, 1);

    *(volatile u32 *)(G_2609D158 + 0) = 0;
    total = sect_size * (num_sects - 1) + rem_bytes;
    G_0609E1BC = total;
    *(volatile s32 *)(G_2609D158 + 4) = total;

    ((void (*)(void))(void *)FUN_0602d148)();
    G_060A4924 = 0;
}

/* @func 0x0602D316 DECOMPILED */
void FUN_0602d316(void)
{
    u32 *stream_ptr;
    volatile u32 *buf_ptr;
    s8 *toggle_ptr;
    s32 *remain_ptr;
    s32 status;
    s32 read_size;

    *(volatile u16 *)0x25B0042E = 32;
    if (*(s8 *)0x0609E1C0 == 0) {
        ((void (*)(void))(void *)FUN_0602cf94)();
        ((void (*)(void))(void *)FUN_0602ce70)();
    }

    stream_ptr = (u32 *)0x060A4920;
    if (*stream_ptr == 0) {
        return;
    }

    buf_ptr = (volatile u32 *)(0x0609D158 + 0x20000000);
    if (*buf_ptr != 0) {
        return;
    }

    ((void (*)(void))(void *)FUN_060b4ffe)();
    ((void (*)(u32, s32 *, s32 *))(void *)FUN_060b4f6c)(*stream_ptr, &status, &read_size);

    remain_ptr = (s32 *)0x0609E1BC;
    toggle_ptr = (s8 *)0x0609E1B8;

    if (read_size >= *remain_ptr) {
        ((void (*)(u32))(void *)gfs_close)(*stream_ptr);
        *stream_ptr = 0;
        if (*toggle_ptr != 0) {
            *buf_ptr = 0x0609D1B8 + 0x20000000;
        } else {
            *buf_ptr = 0x0609D1B8 + 0x20000000 + 0x0800;
        }
        *toggle_ptr = (s8)(*toggle_ptr == 0);
        *(s8 *)0x060A4924 = 1;
    } else if (read_size >= 0x0800) {
        *remain_ptr -= 0x0800;
        if (*toggle_ptr != 0) {
            *buf_ptr = 0x0609D1B8 + 0x20000000;
        } else {
            *buf_ptr = 0x0609D1B8 + 0x20000000 + 0x0800;
        }
        *toggle_ptr = (s8)(*toggle_ptr == 0);
        ((void (*)(void))(void *)FUN_0602d148)();
        *(s8 *)0x060A4924 = 1;
    }
}
