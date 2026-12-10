/* ROM 0x060B770C */
// @func 0x060B770C DECOMPILED
#include "sh2.h"

/* Links sorted VDP1 command-table entries across Z-sort buckets.
 * Walks each bucket in (*(u8 **)0x060C3C00), clears its head to -1, chains
 * 32-byte VDP1 commands in (*(u8 **)0x060C3C08) using JMP_ASSIGN (0x1000) and
 * CMDLINK = base + (idx << 2), then terminates the chain with a 0x4000 command
 * and resets the sort state.
 * Note: the ROM entry loads the literal address 0x060C3BF8 (not its contents)
 * and compares it against 0, so the early return is never taken. */
#define G_BUCKET_CNT_060C3BE8 (*(volatile s32 *)0x060C3BE8)
#define G_CMD_IDX_060C3BEC    (*(volatile s32 *)0x060C3BEC)
#define G_PREV_IDX_060C3BF0   (*(volatile s32 *)0x060C3BF0)
#define G_SORT_EN_060C3BF4    (*(volatile s32 *)0x060C3BF4)
#define G_FLAG_060C3BF8       (*(volatile u32 *)0x060C3BF8)
#define G_NODE_BASE_060C3BFC  (*(u8 * volatile *)0x060C3BFC)
#define G_BUCKETS_060C3C00    (*(u8 * volatile *)0x060C3C00)
#define G_NODE_CUR_060C3C04   (*(u8 * volatile *)0x060C3C04)
#define G_CMD_BASE_060C3C08   (*(u8 * volatile *)0x060C3C08)
#define G_LINK_BASE_060C3C0C  (*(volatile u16 *)0x060C3C0C)

void FUN_060b770c(void)
{
    u8  *node_base;
    u8  *cmd_base;
    s32  cur_idx;
    u8  *bucket;
    s32  prev_idx;
    s32  rem;
    u32  link_base;
    s32  node_idx;
    u8  *node;
    u8  *cmd;

    node_base = G_NODE_BASE_060C3BFC;
    cmd_base = G_CMD_BASE_060C3C08;
    cur_idx = G_CMD_IDX_060C3BEC;

    if (G_SORT_EN_060C3BF4 == 1) {
        bucket = G_BUCKETS_060C3C00;
        prev_idx = G_PREV_IDX_060C3BF0;
        rem = G_BUCKET_CNT_060C3BE8;
        link_base = (u32)G_LINK_BASE_060C3C0C;

        while (rem != 0) {
            rem--;
            node_idx = (s32)*(s16 *)bucket;
            *(s16 *)bucket = -1;
            bucket += 4;

            while (node_idx != -1) {
                node = node_base + (node_idx << 2);
                cmd = cmd_base + (prev_idx << 5);
                *(u16 *)(cmd + 0) |= 0x1000;
                prev_idx = (s32)*(s16 *)(node + 2);
                node_idx = (s32)*(s16 *)(node + 0);
                *(u16 *)(cmd + 2) = (u16)(link_base + (u32)(prev_idx << 2));
            }
        }

        cmd = cmd_base + (prev_idx << 5);
        *(u16 *)(cmd + 0) |= 0x1000;
        *(u16 *)(cmd + 2) = (u16)(link_base + (u32)(cur_idx << 2));
    }

    G_FLAG_060C3BF8 = 0;
    G_NODE_CUR_060C3C04 = node_base;
    G_PREV_IDX_060C3BF0 = cur_idx;
    G_CMD_IDX_060C3BEC = cur_idx + 1;
    *(u16 *)(cmd_base + (cur_idx << 5)) = 0x4000;
}
