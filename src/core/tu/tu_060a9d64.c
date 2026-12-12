/* Translation unit tu_060a9d64 (0x060A9D64..0x060AA6E8, 2436 bytes) */
#include "sh2.h"

extern void FUN_060aa7e4(void);
extern s32  FUN_060aa840(void);
extern void FUN_060aa8b4(void);
extern void FUN_060aa92e(u8 v);
extern void FUN_060aa95c(void);

typedef void (*sys_set_irq_fn)(u32, u32);
typedef void (*sys_chg_imask_fn)(s32, s32);
typedef struct {
    u8 a;
    u8 b;
} pair_t;

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif
extern void FUN_060aa6e8(void);
extern void FUN_060aa700(void);
extern void FUN_060aa734(u8 *end);
extern void FUN_060aa76c(void);
extern void FUN_060aa910(u8 v);

/* SMPC OREG window: OREG0 at 0x20100021, one byte every 2; 0x20100061 (SR)
 * doubles as the end of OREG31. */
#define SMPC_OREG(n)   (*(volatile u8 *)(0x20100021UL + (n) * 2))
#define SMPC_SR        (*(volatile u8 *)0x20100061UL)
#define SMPC_IREG0     (*(volatile u8 *)0x20100001UL)
#define SMPC_OREG_END  ((u8 *)0x20100061UL)

#define PER_MODE       (*(u8  *)0x060C0C97)  /* 0 status, 1 pads, 2 status+pads */
#define PER_CTRL       (*(u8  *)0x060C0C96)  /* IREG0 continue toggle */
#define PER_PHASE      (*(u8  *)0x060C0D00)  /* 0/1 = break, 2 = continue */
#define PER_PTR        (*(u8 **)0x060C0CF4)  /* current OREG read pointer */
#define PER_PORT       (*(s32 *)0x060C0CF8)
#define PER_PORT_LEFT  (*(s32 *)0x060C0D04)  /* peripherals left on this port */
#define PER_ID_TBL     (*(u8 **)0x060C0CE8)
#define PER_ID_COUNT   (*(s32 *)0x060C0CFC)
#define PER_DEV_COUNT  (*(s32 *)0x060C0CA4)
#define PER_MAX_SIZE   (*(u8  *)0x060C0C9C)
#define PER_SIZE       (*(u8  *)0x060C0D09)
#define PER_COPY       (*(u8  *)0x060C0D08)
#define PER_LEFT_A     (*(u8  *)0x060C0D0A)
#define PER_LEFT_B     (*(u8  *)0x060C0D0B)
#define PER_F_PORT     (*(u8  *)0x060C0D0C)
#define PER_F_SIZE     (*(u8  *)0x060C0D0D)
#define PER_F_DEV      (*(u8  *)0x060C0D0E)
#define PER_F_SPLIT    (*(u8  *)0x060C0D0F)
#define PER_F_STORE    (*(u8  *)0x060C0D10)
#define PER_F_SKIP     (*(u8  *)0x060C0D11)
#define PER_SRC_KIND   (*(u8  *)0x060C0CBC)
#define PER_SRC        (*(u8 **)0x060C0CC0)
#define PER_DST        (*(u8 **)0x060C0CC4)
#define PER_STATUS_OK  (*(u8  *)0x060C0CC8)
#define PER_STATUS_BUF (*(u8 **)0x060C0CD8)
#define PER_SMPC_STAT  ((u8 *)0x060C0C84)
#define PER_STAT_READY (*(u8  *)0x060C0C90)

/* SMPC INTBACK interrupt handler (retail 0x060AA0F2..0x060AA6CC, unlisted).
 *
 * Runs with the interrupt mask raised to 15.  Mode 0 copies the SMPC status
 * (OREG8..15 and OREG0) to 0x060C0C84 and returns without touching IREG0.
 * Mode 2 first copies 7 status bytes (OREG7..OREG1) once.  Otherwise, when
 * SR bit 7 is set, it walks the OREGs port by port (two ports): each port
 * header byte gives the peripheral count, each peripheral header its ID
 * (high nibble) and data size (low nibble, 0 = an extra size byte follows,
 * 0xF_ = multitap), and the data is copied byte by byte into the PER buffer.
 * A peripheral that runs past OREG31 is split and resumed on the next
 * "continue" interrupt.  Finally IREG0 gets either break (bit 6) or the
 * toggled continue bit 7.  The previous version of this function only wrote
 * IREG0, so no pad data was ever stored. */
static void smpc_intback_handler_060aa0f2(void)
{
    int imask = get_imask();
    u8 *p;
    u32 i;

    set_imask(15);

    switch (PER_MODE) {
    case 0:
        PER_SMPC_STAT[0] = SMPC_OREG(8);
        PER_SMPC_STAT[1] = SMPC_OREG(9);
        *(u16 *)(PER_SMPC_STAT + 2) = (u16)((SMPC_OREG(10) << 8) | SMPC_OREG(11));
        *(u32 *)(PER_SMPC_STAT + 4) = ((u32)SMPC_OREG(12) << 24) | ((u32)SMPC_OREG(13) << 16)
                                    | ((u32)SMPC_OREG(14) << 8) | (u32)SMPC_OREG(15);
        PER_SMPC_STAT[8] = SMPC_OREG(0);
        PER_STAT_READY = 1;
        set_imask(imask);
        return;

    case 2:
        if (PER_STATUS_OK == 0 && (SMPC_SR & 0x80) != 0x80) {
            for (i = 0; i < 7; i++)
                PER_STATUS_BUF[i] = SMPC_OREG(7 - i);
            PER_STATUS_OK = 1;
            PER_PHASE = 2;
            goto finish;
        }
        /* fall through */
    case 1:
        if ((SMPC_SR & 0x80) != 0x80)
            goto finish;
        PER_PHASE = 0;
        PER_PTR = (u8 *)&SMPC_OREG(0);
        break;

    default:
        goto finish;
    }

    while (PER_PORT < 2) {
        if (PER_PORT_LEFT <= 0) {
            /* Port header: connector ID (high nibble), peripheral count. */
            p = PER_PTR;
            PER_PORT_LEFT = *p & 0x0F;
            PER_ID_TBL[PER_PORT * 2] = *PER_PTR & 0xF0;
            PER_ID_TBL[PER_PORT * 2 + 1] = *PER_PTR & 0x0F;
            PER_ID_COUNT++;
            if (PER_PORT_LEFT != 0)
                PER_F_PORT = 1;
            PER_PTR += 2;
            FUN_060aa700();
            if (PER_PHASE == 2)
                goto finish;
        }

        while (PER_PORT_LEFT > 0) {
            if (PER_F_PORT == 1) {
                PER_F_PORT = 0;
                if ((*PER_PTR & 0xF0) == 0xF0) {
                    /* Unconnected peripheral. */
                    FUN_060aa910(*PER_PTR & 0xF0);
                    FUN_060aa92e(*PER_PTR & 0x0F);
                    PER_DEV_COUNT++;
                    FUN_060aa6e8();
                    if (PER_PHASE == 1)
                        goto port_done;
                    PER_F_PORT = 1;
                    PER_PORT_LEFT--;
                } else {
                    FUN_060aa910(*PER_PTR & 0xF0);
                    if ((*PER_PTR & 0x0F) == 0)
                        PER_F_SIZE = 1;
                    else
                        PER_SIZE = *PER_PTR & 0x0F;
                    PER_F_DEV = 1;
                }
                PER_PTR += 2;
                FUN_060aa700();
                if (PER_PHASE == 2)
                    goto port_done;
            }

            if (PER_F_SIZE == 1) {
                PER_F_SIZE = 0;
                PER_SIZE = *PER_PTR;
                PER_PTR += 2;
                FUN_060aa700();
                if (PER_PHASE == 2)
                    goto port_done;
            }

            if (PER_F_DEV == 1) {
                PER_F_DEV = 0;
                FUN_060aa92e((s8)PER_SIZE);
                if (PER_SIZE < PER_MAX_SIZE)
                    PER_COPY = PER_SIZE;
                else
                    PER_COPY = PER_MAX_SIZE;

                if (PER_SIZE >= PER_COPY) {
                    if (PER_PTR + PER_SIZE * 2 > SMPC_OREG_END) {
                        PER_F_SKIP = 1;
                        if (PER_PTR + PER_COPY * 2 > SMPC_OREG_END) {
                            PER_F_SPLIT = 1;
                            PER_LEFT_B = (u8)(PER_SIZE - PER_COPY);
                            PER_LEFT_A = (u8)(PER_COPY - (s32)(SMPC_OREG_END - PER_PTR) / 2);
                            FUN_060aa734(SMPC_OREG_END);
                            PER_PHASE = 2;
                            goto port_done;
                        }
                        PER_F_STORE = 1;
                        PER_LEFT_B = (u8)(PER_SIZE - (s32)(SMPC_OREG_END - PER_PTR) / 2);
                        PER_SRC_KIND = 2;
                        PER_SRC = PER_PTR;
                        PER_PTR = SMPC_OREG_END;
                    } else {
                        PER_SRC_KIND = 2;
                        PER_SRC = PER_PTR;
                        PER_PTR += PER_SIZE * 2;
                        PER_F_STORE = 1;
                    }
                }
            }

            if (PER_F_SPLIT == 1) {
                u8 *limit;

                PER_F_SPLIT = 0;
                if (PER_LEFT_A > 32) {
                    PER_F_SPLIT = 1;
                    PER_LEFT_A -= 32;
                    limit = SMPC_OREG_END;
                } else {
                    PER_F_STORE = 1;
                    limit = (u8 *)&SMPC_OREG(0) + PER_LEFT_A * 2;
                    PER_LEFT_A = 0;
                }
                while (PER_PTR < limit) {
                    *PER_DST = *PER_PTR;
                    PER_DST++;
                    PER_PTR += 2;
                }
                if (PER_F_SPLIT == 1) {
                    FUN_060aa700();
                    if (PER_PHASE == 2)
                        goto port_done;
                }
            }

            if (PER_F_STORE == 1) {
                PER_F_STORE = 0;
                FUN_060aa76c();
                PER_DEV_COUNT++;
                FUN_060aa6e8();
                if (PER_PHASE == 1)
                    goto port_done;
                if (PER_F_SKIP == 0) {
                    PER_PORT_LEFT--;
                    PER_F_PORT = 1;
                }
                FUN_060aa700();
                if (PER_PHASE == 2)
                    goto port_done;
            }

            if (PER_F_SKIP == 1) {
                PER_F_SKIP = 0;
                if (PER_PTR + PER_LEFT_B * 2 > SMPC_OREG_END) {
                    PER_F_SKIP = 1;
                    PER_LEFT_B = (u8)(PER_LEFT_B - (s32)(SMPC_OREG_END - PER_PTR) / 2);
                    PER_PTR = SMPC_OREG_END;
                } else {
                    PER_PTR += PER_LEFT_B * 2;
                    PER_F_PORT = 1;
                    PER_PORT_LEFT--;
                    PER_LEFT_B = 0;
                }
                FUN_060aa700();
                if (PER_PHASE == 2)
                    goto port_done;
            }
        }

port_done:
        if (PER_PORT_LEFT <= 0)
            PER_PORT++;
        if (PER_PHASE != 0)
            break;
    }

finish:
    switch (PER_PHASE) {
    case 0:
    case 1:
        SMPC_IREG0 = (u8)((PER_CTRL & 0x80) | 0x40);
        break;
    case 2:
        PER_CTRL = (u8)~PER_CTRL;
        SMPC_IREG0 = (u8)(PER_CTRL & 0x80);
        break;
    }
    set_imask(imask);
}

/* @func 0x060A9D64 DECOMPILED */
void FUN_060a9d64(u8 mode, u16 arg1, u8 arg2, u32 arg3, u8 arg4)
{
    u8 *state;
    u8 *count_ptr;
    u32 *base_ptr;
    volatile u8 *smpc;
    u32 step;
    u8 cur_mode;

    count_ptr = (u8 *)0x060C0C9C;
    base_ptr = (u32 *)0x060C0CA0;
    state = (u8 *)0x060C0C93;

    *(u8 *)0x060C0C91 = 0;
    *(u8 *)0x060C0C7C = 0;
    *(u32 *)0x060C0CF0 = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0xF0;

    smpc = (volatile u8 *)0x20100079;
    smpc[0] = 0;
    smpc[2] = 0;
    smpc[6] = 0;
    smpc[4] = 0;

    *(u8 *)0x060C0C97 = mode;

    cur_mode = *(u8 *)0x060C0C97;

    if (cur_mode == 0) {
        state[0] = 1;
        state[1] = 0;
        *(u8 *)0x060C0C90 = 0;
        (*(sys_set_irq_fn *)0x06000300)(71, (u32)smpc_intback_handler_060aa0f2);
        (*(sys_chg_imask_fn *)0x06000344)(-129, 0);
        FUN_060aa840();
        return;
    } else if (cur_mode == 1) {
        state[0] = 0;
        state[1] = 8;
    } else if (cur_mode == 2) {
        state[0] = 1;
        state[1] = 8;
        *(u8 *)0x060C0CC8 = 0;
    }

    *count_ptr = arg2;
    *(u16 *)0x060C0C9A = arg1;
    *(u8 *)0x060C0C98 = arg4;
    *base_ptr = arg3;
    *(u32 *)0x060C0CA8 = 0;

    if (*count_ptr > 15) {
        state[1] = (u8)(state[1] | 0x50);
    }

    *(u32 *)0x060C0CD8 = 0x060C0CC9U;
    *(u32 *)0x060C0C80 = 0x060C0CC9U + 7U;
    *(u32 *)0x060C0CE8 = 0x060C0CDCU;
    *(u32 *)0x060C0CE4 = 0x060C0CDCU + 4U;

    (*(pair_t **)0x060C0CE4)[0].a = 0xF0;
    (*(pair_t **)0x060C0CE4)[0].b = 0;
    (*(pair_t **)0x060C0CE4)[1].a = 0xF0;
    (*(pair_t **)0x060C0CE4)[1].b = 0;

    *(u32 *)0x060C0CAC = *base_ptr;
    step = (u32)(*count_ptr + 2) * (u32)(*(u16 *)0x060C0C9A);
    *(u32 *)0x060C0CB0 = *base_ptr + step;
    *(u32 *)0x060C0CB8 = *base_ptr + (step << 1);
    *(u8 *)0x060C0C92 = 0;

    FUN_060aa7e4();
    (*(sys_set_irq_fn *)0x06000300)(71, (u32)smpc_intback_handler_060aa0f2);
    (*(sys_chg_imask_fn *)0x06000344)(-129, 0);
    FUN_060aa840();
}

/* @func 0x060A9EFE DECOMPILED */
s32 FUN_060a9efe(u32 *out_per, u32 *out_sys)
{
    u8 mode;

    mode = *(u8 *)0x060C0C97;
    if (mode != 1 && mode != 2) {
        *out_per = 0;
        return 1;
    }

    if ((*(vu8 *)0x20100061 & 0x10U) == 0x10U) {
        *(s32 *)0x060C0CF0 += 1;
        if (*(s32 *)0x060C0CF0 >= 3) {
            *(u8 *)0x060C0C7C = 1;
            *(s32 *)0x060C0CF0 -= 1;
        }
    } else {
        *(u8 *)0x060C0C7C = 0;
        *(s32 *)0x060C0CF0 = 0;
    }

    if (*(s32 *)0x060C0CA8 < (s32)*(u8 *)0x060C0C98) {
        *(s32 *)0x060C0CA8 += 1;
        return 0;
    }
    *(s32 *)0x060C0CA8 = 0;

    if (*(u32 *)0x060C0CA4 == 0 || *(u8 *)0x060C0D00 == 2) {
        *(u8 *)0x060C0C91 = (u8)(*(u8 *)0x060C0C91 + 1);
        if (*(u8 *)0x060C0C91 >= 3) {
            if (*(u8 *)0x060C0D0D == 1) {
                FUN_060aa92e(15);
            }
            if (*(s32 *)0x060C0D04 > 0) {
                *(s32 *)0x060C0CF8 += 1;
            }
            FUN_060aa8b4();
            while (*(s32 *)0x060C0CF8 < 2) {
                (*(pair_t **)0x060C0CE8)[*(s32 *)0x060C0CF8].a = 0xF0;
                (*(pair_t **)0x060C0CE8)[*(s32 *)0x060C0CF8].b = 0;
                *(s32 *)0x060C0CF8 += 1;
            }
            *(u8 *)0x060C0C91 = (u8)(*(u8 *)0x060C0C91 - 1);
        } else {
            FUN_060aa95c();
        }
    } else {
        *(u8 *)0x060C0C91 = 0;
    }

    if (*(u8 *)0x060C0CC8 == 1) {
        *(u8 *)0x060C0C92 = 1;
        *(u32 *)0x060C0CB4 = *(u32 *)0x060C0CD8;
        *(u32 *)0x060C0CD8 = *(u32 *)0x060C0C80;
        *(u32 *)0x060C0C80 = *(u32 *)0x060C0CB4;
    } else {
        *(u8 *)0x060C0C92 = 0;
    }

    *(u32 *)0x060C0CEC = *(u32 *)0x060C0CE8;
    *(u32 *)0x060C0CE8 = *(u32 *)0x060C0CE4;
    *(u32 *)0x060C0CE4 = *(u32 *)0x060C0CEC;

    *(u32 *)0x060C0CB4 = *(u32 *)0x060C0CB0;
    *(u32 *)0x060C0CB0 = *(u32 *)0x060C0CAC;
    *(u32 *)0x060C0CAC = *(u32 *)0x060C0CB4;

    *out_per = *(u32 *)0x060C0CAC;
    *out_sys = *(u32 *)0x060C0CE4;

    FUN_060aa7e4();
    return FUN_060aa840();
}
