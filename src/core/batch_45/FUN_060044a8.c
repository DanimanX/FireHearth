/* ROM 0x060044A8 */
// @func 0x060044A8 DECOMPILED
#include "sh2.h"

extern void vdp2_disable_display(void);
extern void FUN_060af984(void);
extern void FUN_060afb14(s32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_0602c818(void);
extern void FUN_0602c920(void);
extern void FUN_0602d42c(void);
extern void FUN_060b2e3a(void);
extern void FUN_060b2ddc(void);
extern void FUN_0602c4fc(void);
extern void FUN_0602cf94(void);
extern void FUN_0602d046(void);
extern void FUN_060b23ac(void);
extern void FUN_0602cdae(void);
extern void sys_pop_vblank_handlers(void);
extern u32 get_sr(void);
extern void set_sr(u32 sr);
extern void _start(void);

typedef void (*sys_chg_imask_fn)(s32, u32);
typedef void (*sys_exec_fn)(void);

void mkr_soft_reset(void)
{
    volatile u32 *log_buf;
    volatile u8 *log_idx;
    volatile u8 *flag_ptr;

    vdp2_disable_display();
    FUN_060af984();
    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();

    log_buf = (volatile u32 *)0x060A6CE8;
    log_idx = (volatile u8 *)0x0607AF8C;

    log_buf[(*log_idx)++] = 0x00010110U;
    FUN_0602c818();

    log_buf[(*log_idx)++] = 0x00010112U;
    FUN_0602c920();

    log_buf[(*log_idx)++] = 0x00010114U;
    FUN_0602d42c();

    log_buf[(*log_idx)++] = 0x00010116U;
    FUN_060b2e3a();

    log_buf[(*log_idx)++] = 0x00010118U;
    FUN_060b2ddc();

    log_buf[(*log_idx)++] = 0x0001011AU;
    FUN_0602c4fc();

    log_buf[(*log_idx)++] = 0x0001011CU;
    FUN_0602cf94();

    log_buf[(*log_idx)++] = 0x0001011EU;
    FUN_0602d046();

    log_buf[(*log_idx)++] = 0x00010120U;
    FUN_060b23ac();

    log_buf[(*log_idx)++] = 0x00010122U;
    FUN_0602cdae();

    log_buf[(*log_idx)++] = 0x00010124U;
    sys_pop_vblank_handlers();

    log_buf[(*log_idx)++] = 0x00010127U;
    set_sr(get_sr() & 0xFFFFFF0FU);

    log_buf[(*log_idx)++] = 0x00010129U;
    (*(sys_chg_imask_fn *)0x06000344)(-1, 0x0000BFFFU);

    log_buf[(*log_idx)++] = 0x0001012BU;
    FUN_060b23ac();

    log_buf[(*log_idx)++] = 0x0001012DU;

    flag_ptr = *(volatile u8 *volatile *)0x06056A44;
    if (*(volatile u32 *)0x060A13CC == 1U) {
        *flag_ptr = 1;
        (*(sys_exec_fn *)0x0600026C)();
    } else {
        *flag_ptr = 2;
        _start();
    }
}
