/* ROM 0x060288F8 */
// @func 0x060288F8 DECOMPILED
#include "sh2.h"

/* Checks map/room transition triggers against the lead actor's movement from
 * the previous frame to the current frame, handles stage-7 special triggers,
 * seamless room warps, and stage-change transitions. */
extern void FUN_060198d4(void);
extern void FUN_06019a8c(void);
extern void FUN_0601db64(s32 a0);
extern void FUN_0601db88(s32 a0);
extern void FUN_060287a0(s32 a0);
extern void FUN_0602886e(s32 tx, s32 ty, s32 px, s32 py, s32 *out);
extern s16 FUN_06028fa2(s16 trig_idx, u8 *trig);
extern void FUN_0602925e(void);
extern void FUN_06029516(void);
extern s32 FUN_060b1ba8(s32 num, s32 den);
extern s32 FUN_060b1bbc(s16 val);

#define G_SPEC_A        ((volatile s16 *)0x0605F824)
#define G_SPEC_B        ((volatile s16 *)0x0605F83A)
#define G_STAGE_TBL     ((u8 * volatile *)0x06068B1C)
#define G_FORCE_TRIG    (*(volatile s16 *)0x06069BB4)
#define G_FORCE_TRIG_LO (*(volatile s8 *)0x06069BB5)
#define G_FLAG_C1E4     (*(volatile s16 *)0x0609C1E4)
#define G_FLAG_C1EE     (*(volatile s8 *)0x0609C1EE)
#define G_FLAG_CCD2     (*(volatile s8 *)0x0609CCD2)

#define G_SUB_STATE     (*(volatile s32 *)0x060A141C)
#define G_MAP_STATE     ((volatile u8 *)0x060A1458)
#define G_CAM_POS       ((volatile s32 *)0x060A14B4)
#define G_CAM_OFF_X     (*(volatile s32 *)0x060A16AC)
#define G_CAM_OFF_Y     (*(volatile s32 *)0x060A16B0)
#define G_IN_AREA       (*(volatile s16 *)0x060A16B6)
#define G_WARP_MODE     (*(volatile s16 *)0x060A1704)
#define G_PREV_X        (*(volatile s32 *)0x060A1708)
#define G_PREV_Y        (*(volatile s32 *)0x060A170C)
#define G_DIFF_X        ((volatile s32 *)0x060A1710)
#define G_DIFF_Y        ((volatile s32 *)0x060A171C)
#define G_CAM_DIFF_X    (*(volatile s32 *)0x060A1728)
#define G_CAM_DIFF_Y    (*(volatile s32 *)0x060A172C)
#define G_TRIG_RATIO_X  (*(volatile s32 *)0x060A1730)
#define G_TRIG_RATIO_Y  (*(volatile s32 *)0x060A1734)
#define G_TRIG_STAGE    (*(volatile s16 *)0x060A1738)
#define G_TRIG_ROOM_ID  (*(volatile s16 *)0x060A173A)
#define G_TRIG_ID       (*(volatile s16 *)0x060A173C)

#define G_NEXT_STAGE    (*(volatile s16 *)0x060A47DA)
#define G_NEXT_SUB      (*(volatile s16 *)0x060A47DC)
#define G_WARP_DONE     (*(volatile s16 *)0x060A47F0)
#define G_SPEC7_FLAG    (*(volatile s16 *)0x060A47F2)
#define G_ACTORS        ((u8 * volatile *)0x060A481C)
#define G_FLAG_4854     (*(volatile u16 *)0x060A4854)
#define G_STAGE         (*(volatile s16 *)0x060BFBCC)
#define G_SUB_STAGE     (*(volatile s16 *)0x060BFBCE)

static u8 *get_room_entry(s16 stage, s16 room)
{
    s16 stage_off;
    u8 *stage_tbl;

    stage_off = (s16)(stage * 52);
    stage_tbl = *(u8 * volatile *)((u8 *)0x06068B1C + stage_off);
    return stage_tbl + ((s32)room * 24);
}

void FUN_060288f8(void)
{
    u8 *actor0;
    s8 state;
    u8 *trig;
    u8 *room_entry;
    u8 *dst_trig;
    s8 in_area_flag;
    s32 save_x;
    s32 save_y;
    s16 trig_idx;
    s16 need_reload;
    s32 cur_x;
    s32 cur_y;
    s32 prev_x;
    s32 prev_y;
    s32 tx;
    s32 ty;
    s32 tw;
    s32 th;
    s32 rot_out[2];
    s32 axis_val;
    s32 axis_ref;
    s16 dir;
    s16 ret;
    s32 nx;
    s32 ny;
    s16 next_stage;

    if (G_FLAG_C1E4 != 0) {
        FUN_0602925e();
    }
    FUN_060287a0(-1);

    if (G_FLAG_C1EE == 1 && *(s32 *)(G_ACTORS[0] + 36) == 0) {
        G_FLAG_4854 = (u16)(G_FLAG_4854 & 0x7FFF);
        FUN_06019a8c();
        *(s32 *)(G_ACTORS[0] + 36) = 0;
        *(s32 *)(G_ACTORS[1] + 36) = 0;
        *(s32 *)(G_ACTORS[2] + 36) = 0;
        G_FLAG_C1EE = 0;
    }

    actor0 = G_ACTORS[0];
    if (*(s32 *)(actor0 + 0xF0) != 0) {
        return;
    }
    state = *(s8 *)(actor0 + 12);
    if (state == 6 || state == 14 || state == 10 ||
        state == 11 || state == 12 || state == 13) {
        return;
    }

    room_entry = get_room_entry(G_STAGE, *(volatile s16 *)(G_MAP_STATE + 32));
    trig = *(u8 **)room_entry;

    in_area_flag = 0;
    save_x = *(s32 *)(actor0 + 28);
    save_y = *(s32 *)(actor0 + 32);
    trig_idx = -1;

    if (G_FORCE_TRIG != 0) {
        FUN_06028fa2(-1, trig);
        *(s8 *)(G_ACTORS[0] + 96) = (s8)(G_FORCE_TRIG_LO - 1);
        *(s8 *)(G_ACTORS[1] + 96) = *(s8 *)(G_ACTORS[0] + 96);
        *(s8 *)(G_ACTORS[2] + 96) = *(s8 *)(G_ACTORS[0] + 96);
        G_FORCE_TRIG = 0;
        goto epilogue_save;
    }

    need_reload = 1;
    cur_x = 0;
    cur_y = 0;
    prev_x = 0;
    prev_y = 0;
    axis_val = 0;
    axis_ref = 0;

    while (*(s16 *)trig >= 0) {
        trig_idx = (s16)(trig_idx + 1);
        if (need_reload != 0) {
            need_reload = 0;
            cur_x = *(s32 *)(G_ACTORS[0] + 28);
            cur_y = *(s32 *)(G_ACTORS[0] + 32);
            prev_x = G_PREV_X;
            prev_y = G_PREV_Y;
        }

        tx = (s32)(*(s16 *)(trig + 2)) << 16;
        ty = (s32)(*(s16 *)(trig + 4)) << 16;
        tw = (s32)(*(s16 *)(trig + 6)) << 16;
        th = (s32)(*(s16 *)(trig + 8)) << 16;

        dir = *(s16 *)(trig + 16);
        if (dir == 5 || dir == 6 || dir == 4 || dir == 7) {
            FUN_0602886e(tx, ty, cur_x, cur_y, rot_out);
            cur_x = rot_out[0];
            cur_y = rot_out[1];
            FUN_0602886e(tx, ty, prev_x, prev_y, rot_out);
            prev_x = rot_out[0];
            prev_y = rot_out[1];
            need_reload = 1;
        }

        if (tw == (s32)0xFFFF0000L || th == (s32)0xFFFF0000L) {
            tw = 0x08000000L;
            th = 0x08000000L;
        }

        dir = *(s16 *)(trig + 16);
        switch (dir) {
        case 0:
        case 6:
            if (cur_y >= ty || prev_y < ty) {
                trig += 22;
                continue;
            }
            axis_val = cur_x;
            axis_ref = tx;
            break;

        case 1:
        case 5:
            if (cur_y <= ty || prev_y > ty) {
                trig += 22;
                continue;
            }
            axis_val = cur_x;
            axis_ref = tx;
            break;

        case 3:
        case 7:
            if (cur_x >= tx || prev_x < tx) {
                trig += 22;
                continue;
            }
            axis_val = cur_y;
            axis_ref = ty;
            break;

        case 2:
        case 4:
            if (cur_x <= tx || prev_x > tx) {
                trig += 22;
                continue;
            }
            axis_val = cur_y;
            axis_ref = ty;
            break;

        case 8:
            if (cur_x < tx || cur_x >= tx + tw ||
                cur_y < ty || cur_y >= ty + th) {
                trig += 22;
                continue;
            }
            axis_val = cur_x;
            axis_ref = tx;
            in_area_flag = 1;
            break;

        default:
            break;
        }

        if (*(s16 *)(trig + 16) != 8) {
            if (axis_val < axis_ref - tw || axis_val >= axis_ref + th) {
                trig += 22;
                continue;
            }
        }

        if (G_STAGE == 7) {
            if (*(s16 *)(trig + 2) == G_SPEC_A[1] &&
                *(s16 *)(trig + 4) == G_SPEC_A[2] &&
                G_SPEC7_FLAG == 0) {
                G_SPEC_B[9] = 0;
                G_SPEC_B[10] = 11;
                G_SPEC7_FLAG = 1;
                FUN_0601db64(1200);
            } else if (*(s16 *)(trig + 2) != G_SPEC_B[1] ||
                       (*(s16 *)(trig + 4) != G_SPEC_B[2] &&
                        G_SPEC7_FLAG == 0)) {
                G_SPEC_B[9] = 0;
                G_SPEC_B[10] = 8;
                G_SPEC7_FLAG = 0;
                FUN_0601db88(1200);
            }
        }

        if (*(s16 *)(trig + 20) == -1) {
            break;
        }
        if (G_IN_AREA != 0) {
            break;
        }

        if (*(s16 *)(trig + 16) != 8) {
            G_TRIG_RATIO_X = FUN_060b1ba8((axis_val - axis_ref) + tw, tw + th);
        } else {
            G_TRIG_RATIO_X = 0x00008000L;
            G_TRIG_RATIO_Y = 0x00008000L;
        }

        G_TRIG_STAGE = G_STAGE;
        G_TRIG_ID = *(s16 *)(trig + 0);
        room_entry = get_room_entry(G_STAGE, *(volatile s16 *)(G_MAP_STATE + 32));
        G_TRIG_ROOM_ID = *(s16 *)(room_entry + 4);

        ret = FUN_06028fa2(trig_idx, trig);
        if (ret == 1) {
            *(s8 *)(G_ACTORS[1] + 96) = *(s8 *)(G_ACTORS[0] + 96);
            *(s8 *)(G_ACTORS[2] + 96) = *(s8 *)(G_ACTORS[0] + 96);
            break;
        }
        if (ret == 4) {
            in_area_flag = 0;
            break;
        }
        if (G_SUB_STATE == 4) {
            return;
        }

        *(volatile s16 *)(G_MAP_STATE + 32) = *(s16 *)(trig + 18);
        *(volatile s16 *)(G_MAP_STATE + 34) = *(s16 *)(trig + 20);

        G_DIFF_X[0] = *(s32 *)(G_ACTORS[0] + 28) - tx;
        G_DIFF_Y[0] = *(s32 *)(G_ACTORS[0] + 32) - ty;
        G_DIFF_X[1] = *(s32 *)(G_ACTORS[1] + 28) - tx;
        G_DIFF_Y[1] = *(s32 *)(G_ACTORS[1] + 32) - ty;
        G_DIFF_X[2] = *(s32 *)(G_ACTORS[2] + 28) - tx;
        G_DIFF_Y[2] = *(s32 *)(G_ACTORS[2] + 32) - ty;

        G_CAM_DIFF_X = G_CAM_POS[0] - tx;
        G_CAM_DIFF_Y = G_CAM_POS[1] - ty;

        if (G_WARP_MODE == 1 || ret == 2) {
            room_entry = get_room_entry(G_STAGE, *(volatile s16 *)(G_MAP_STATE + 32));
            dst_trig = *(u8 **)room_entry +
                       ((s32)(*(volatile s16 *)(G_MAP_STATE + 34)) * 22);

            nx = FUN_060b1bbc(*(s16 *)(dst_trig + 2)) + G_DIFF_X[0];
            *(s32 *)(G_ACTORS[0] + 28) = nx;
            save_x = nx;

            ny = FUN_060b1bbc(*(s16 *)(dst_trig + 4)) + G_DIFF_Y[0];
            *(s32 *)(G_ACTORS[0] + 32) = ny;
            save_y = ny;

            *(s32 *)(G_ACTORS[1] + 28) =
                FUN_060b1bbc(*(s16 *)(dst_trig + 2)) + G_DIFF_X[1];
            *(s32 *)(G_ACTORS[1] + 32) =
                FUN_060b1bbc(*(s16 *)(dst_trig + 4)) + G_DIFF_Y[1];

            *(s32 *)(G_ACTORS[2] + 28) =
                FUN_060b1bbc(*(s16 *)(dst_trig + 2)) + G_DIFF_X[2];
            *(s32 *)(G_ACTORS[2] + 32) =
                FUN_060b1bbc(*(s16 *)(dst_trig + 4)) + G_DIFF_Y[2];

            G_FLAG_CCD2 = 1;
            *(volatile s32 *)(G_MAP_STATE + 0) = 0;
            *(volatile s32 *)(G_MAP_STATE + 4) = 0;
            FUN_060198d4();
            *(volatile s32 *)(G_MAP_STATE + 0) =
                *(volatile s32 *)(G_MAP_STATE + 8) - G_CAM_OFF_X;
            *(volatile s32 *)(G_MAP_STATE + 4) =
                *(volatile s32 *)(G_MAP_STATE + 12) - G_CAM_OFF_Y;
        } else {
            FUN_06029516();
            if (ret != 3) {
                G_SUB_STATE = 2;
            }
        }

        G_WARP_DONE = 1;
        break;
    }

epilogue_save:
    G_PREV_X = save_x;
    G_PREV_Y = save_y;
    G_IN_AREA = (s16)in_area_flag;

    next_stage = G_NEXT_STAGE;
    if (next_stage != G_STAGE || G_NEXT_SUB != G_SUB_STAGE) {
        G_STAGE = next_stage;
        G_SUB_STAGE = G_NEXT_SUB;
        G_SUB_STATE = 4;
    }
}
