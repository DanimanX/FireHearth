/* Translation unit tu_0602835c (0x0602835C..0x060287A0) */
#include "sh2.h"

extern s16  FUN_06028244(s32 x, s32 y);
extern s32  FUN_060b1bbc(s32 val);
extern s16  FUN_0602816a(u8 *entry, u8 *room_bounds);
extern void FUN_060281c6(void);
extern void FUN_06029da8(s32 param, u8 *room_bounds, s16 room_id);
extern void FUN_060292e0(s16 flag);
extern void FUN_06027bf2(s16 room_id);
extern void FUN_06028078(s16 dir);
extern s32  FUN_060b1b94(s32 a, s32 b);
extern void FUN_060165fe(u8 *actor);
extern void FUN_0601661a(u8 *actor);
extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_06029516(void);

void FUN_06028720(void);

/* @func 0x0602835C DECOMPILED */
void FUN_0602835c(void)
{
    s32 *spawn_pos;
    u8 *stage_ctx;
    s16 *stage_info;
    u8 *stage_table;
    u8 *stage_entry;
    u8 *room_ptr;
    u8 *room_bounds;
    s32 special_idx;
    s16 map_val;
    s16 *reload_flag;
    void (*room_cb)(s16);
    u8 **actors;
    u8 *door_ptr;
    s32 w_fp;
    s32 h_fp;
    s32 dx;
    s32 dy;
    s16 dir;
    s32 px;
    s32 py;
    s32 *z_override;
    u32 *src;
    u32 *dst;
    s32 i;

    *(u8 *)0x060A47D8 = 0;

    spawn_pos = (s32 *)0x060A47D0;
    stage_ctx = (u8 *)0x060A1458;

    if (spawn_pos[0] > 0 && spawn_pos[0] < 0x08000000 &&
        spawn_pos[1] > 0 && spawn_pos[1] < 0x08000000) {
        *(s16 *)(stage_ctx + 32) = FUN_06028244(spawn_pos[0], spawn_pos[1]);
    }

    *(s16 *)0x0609C1E0 = *(s16 *)(stage_ctx + 32);

    stage_info = (s16 *)0x060BFBCC;
    stage_table = (u8 *)0x06068B0C;

    /* Compute room bounds and camera scroll limits (320x224 screen) */
    stage_entry = stage_table + (s16)(stage_info[0] * 52);
    room_ptr = *(u8 **)(stage_entry + 16) + (*(s16 *)(stage_ctx + 32) * 24);
    room_bounds = room_ptr + 8;

    *(s32 *)(stage_ctx + 16) = FUN_060b1bbc(*(s32 *)(room_bounds + 0));
    *(s32 *)(stage_ctx + 20) = FUN_060b1bbc(*(s32 *)(room_bounds + 4));
    *(s32 *)(stage_ctx + 24) = FUN_060b1bbc(*(s32 *)(room_bounds + 8) - 320) + *(s32 *)(stage_ctx + 16);
    *(s32 *)(stage_ctx + 28) = FUN_060b1bbc(*(s32 *)(room_bounds + 12) - 224) + *(s32 *)(stage_ctx + 20);

    special_idx = *(s32 *)0x060A1744;
    if (special_idx != -1) {
        stage_entry = stage_table + (s16)(stage_info[0] * 52);
        if (FUN_0602816a(*(u8 **)(stage_entry + 20) + (special_idx * 10), room_bounds) == 1) {
            FUN_060281c6();
        }
    }

    stage_entry = stage_table + (s16)(stage_info[0] * 52);
    map_val = *(s16 *)(stage_entry + 8);
    FUN_06029da8((s32)map_val / 256, room_bounds, *(s16 *)(stage_ctx + 32));

    reload_flag = (s16 *)0x060A47AA;
    FUN_060292e0(*reload_flag);
    if (*reload_flag != 1) {
        stage_entry = stage_table + (s16)(stage_info[0] * 52);
        room_ptr = *(u8 **)(stage_entry + 16) + (*(s16 *)0x0609C1E0 * 24);
        room_cb = *(void (**)(s16))(stage_entry + 32);
        room_cb(*(s16 *)(room_ptr + 4));
    }
    *reload_flag = 0;

    FUN_06027bf2(*(s16 *)(stage_ctx + 32));
    *(s32 *)(stage_ctx + 8) = 0;
    *(s32 *)(stage_ctx + 12) = 0;

    actors = (u8 **)0x060A481C;

    if (spawn_pos[0] != -1 && spawn_pos[1] != -1 &&
        spawn_pos[0] != 0 && spawn_pos[1] != 0) {
        *(s32 *)(actors[0] + 28) = spawn_pos[0];
        *(s32 *)0x060A1708 = spawn_pos[0];
        *(s32 *)(actors[0] + 32) = spawn_pos[1];
        *(s32 *)0x060A170C = spawn_pos[1];
        spawn_pos[0] = -1;
        spawn_pos[1] = -1;
    } else {
        stage_entry = stage_table + (s16)(stage_info[0] * 52);
        room_ptr = *(u8 **)(stage_entry + 16) + (*(s16 *)(stage_ctx + 32) * 24);
        door_ptr = *(u8 **)room_ptr + (*(s16 *)(stage_ctx + 34) * 22);

        FUN_06028078(*(s16 *)(door_ptr + 16));

        w_fp = FUN_060b1bbc((s32)*(s16 *)(door_ptr + 6));
        h_fp = FUN_060b1bbc((s32)*(s16 *)(door_ptr + 8));
        dir = *(s16 *)(door_ptr + 16);

        if (dir == 0 || dir == 1) {
            dx = FUN_060b1b94(w_fp + h_fp, *(s32 *)0x060A1730) - w_fp;
            dy = 0;
        } else if (dir == 3 || dir == 2) {
            dx = 0;
            dy = FUN_060b1b94(w_fp + h_fp, *(s32 *)0x060A1730) - w_fp;
        } else if (dir == 5 || dir == 6 || dir == 4 || dir == 7) {
            dx = 0;
            dy = 0;
        } else if (dir == 8) {
            dx = FUN_060b1b94(w_fp, *(s32 *)0x060A1730);
            dy = FUN_060b1b94(h_fp, *(s32 *)0x060A1734);
        } else {
            dx = w_fp >> 1;
            dy = h_fp >> 1;
        }

        px = FUN_060b1bbc((s32)*(s16 *)(door_ptr + 2)) + dx + (*(s32 *)0x0609CCB4 << 4);
        *(s32 *)(actors[0] + 28) = px;
        *(s32 *)0x060A1708 = px;

        py = FUN_060b1bbc((s32)*(s16 *)(door_ptr + 4)) + dy + (*(s32 *)0x0609CCB8 << 4);
        *(s32 *)(actors[0] + 32) = py;
        *(s32 *)0x060A170C = py;

        *(u8 *)(actors[0] + 24) = *(u8 *)0x0609CCBD;
    }

    *(s32 *)(actors[0] + 40) = 0;
    *(s32 *)(actors[0] + 44) = 0;

    z_override = (s32 *)0x0609C1E8;
    if (*z_override != 0) {
        *(s32 *)(actors[0] + 36) = *z_override;
        *(s32 *)(actors[0] + 60) = -32768;
        FUN_060165fe(actors[0]);
        FUN_0601661a(actors[0]);
        FUN_06028720();

        *(s32 *)(actors[1] + 36) = *z_override;
        *(s32 *)(actors[1] + 60) = -32768;
        FUN_060165fe(actors[1]);
        FUN_0601661a(actors[1]);

        *(s32 *)(actors[2] + 36) = *z_override;
        *(s32 *)(actors[2] + 60) = -32768;
        FUN_060165fe(actors[2]);
        FUN_0601661a(actors[2]);

        FUN_0602c84c(3, 0, 0);
        *z_override = 0;
    } else {
        FUN_06028720();
    }

    *(s16 *)0x060A16B6 = 1;
    FUN_06029516();

    /* Backup 36-byte stage_ctx to 0x060A147C */
    src = (u32 *)stage_ctx;
    dst = (u32 *)0x060A147C;
    for (i = 0; i < 9; i++) {
        dst[i] = src[i];
    }

    *(u32 *)0x060A14CC = 0;
    *(u8 *)(actors[1] + 96) = *(u8 *)(actors[0] + 96);
    *(u8 *)(actors[2] + 96) = *(u8 *)(actors[0] + 96);
}

/* @func 0x06028720 DECOMPILED */
void FUN_06028720(void)
{
    u8 *p0 = ((u8 **)0x060A481C)[0];
    u8 *p1;

    p0[0xA2] = 32;

    p1 = ((u8 **)0x060A481C)[1];
    p1[0xA2] = 32;
    p1[0xA3] = 48;
    p1[24] = p0[24];
    *(u32 *)(p1 + 28) = *(u32 *)(p0 + 28);
    *(u32 *)(p1 + 32) = *(u32 *)(p0 + 32);
    *(u32 *)(p1 + 40) = 0;
    *(u32 *)(p1 + 44) = 0;

    p1 = ((u8 **)0x060A481C)[2];
    p1[0xA2] = 32;
    p1[0xA3] = 48;
    p1[24] = p0[24];
    *(u32 *)(p1 + 28) = *(u32 *)(p0 + 28);
    *(u32 *)(p1 + 32) = *(u32 *)(p0 + 32);
    *(u32 *)(p1 + 40) = 0;
    *(u32 *)(p1 + 44) = 0;
}
