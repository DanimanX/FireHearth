/* ROM 0x0600406C */
// @func 0x0600406C DECOMPILED
#include "sh2.h"

extern u32 get_sr(void);
extern void set_sr(u32 sr);

extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void FUN_06004b74(void);
extern void FUN_06004c60(void);
extern void FUN_06004f08(void);
extern void FUN_0600513c(void);
extern void FUN_060054f4(void);
extern void FUN_06005e66(void);
extern void FUN_06005f54(void);
extern void FUN_0602685a(void);
extern void FUN_060304b0(void);
extern void FUN_060316f0(void);
extern void FUN_06031a0c(void);
extern void FUN_06031cca(void);
extern void FUN_060333d8(void);
extern void FUN_06035358(void);
extern void FUN_06036808(void);
extern u16 FUN_06042c36(void);

#define TRACE_LOG(val) \
    do { \
        u8 _idx = *trace_idx; \
        *trace_idx = (u8)(_idx + 1); \
        trace_buf[_idx] = (val); \
    } while (0)

/* Main game initialization and top-level state machine loop.
 * Records execution checkpoints into a 256-entry ring buffer at 0x060A6CE8
 * indexed by *(u8 *)0x0607AF8C, initializes system/boot mode from
 * *(u8 **)0x06056A44, masks interrupts during FUN_0600513c, and then loops
 * forever dispatching on the game state at *(u32 *)0x060A13CC. */
void FUN_0600406c(void)
{
    u32 *trace_buf;
    u8 *trace_idx;
    u8 *boot_flag;
    u8 *boot_cnt;
    u16 *mode_reg;
    u16 *sub_state;
    u32 *game_state;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;
    mode_reg = (u16 *)0x060A141A;
    sub_state = (u16 *)0x060BFBCC;
    game_state = (u32 *)0x060A13CC;

    TRACE_LOG(0x00010038UL);
    *(u32 *)0x060BFBB4 = 0;

    boot_flag = *(u8 **)0x06056A44;
    switch (*boot_flag) {
    case 0:
        *boot_flag = 1;
        *mode_reg = 0;
        break;
    case 1:
        boot_cnt = *(u8 **)0x06056A48;
        *boot_cnt = (u8)(*boot_cnt + 1);
        *mode_reg = 1;
        break;
    case 2:
        *boot_flag = 1;
        TRACE_LOG(0x00010054UL);
        FUN_06005e66();
        TRACE_LOG(0x00010056UL);
        FUN_060304b0();
        TRACE_LOG(0x00010058UL);
        FUN_06005f54();
        TRACE_LOG(0x0001005AUL);
        boot_cnt = *(u8 **)0x06056A48;
        *boot_cnt = (u8)(*boot_cnt + 1);
        *mode_reg = 2;
        break;
    default:
        break;
    }

    TRACE_LOG(0x00010060UL);
    TRACE_LOG(0x00010063UL);
    set_sr((get_sr() & 0xFFFFFF0FUL) | 0x000000F0UL);

    TRACE_LOG(0x00010065UL);
    FUN_0600513c();

    TRACE_LOG(0x00010067UL);
    set_sr(get_sr() & 0xFFFFFF0FUL);

    TRACE_LOG(0x00010069UL);

    for (;;) {
        switch (*game_state) {
        case 0:
            TRACE_LOG(0x0001006FUL);
            FUN_06004b74();
            TRACE_LOG(0x00010071UL);
            FUN_06004c60();
            TRACE_LOG(0x00010074UL);
            FUN_0602685a();
            TRACE_LOG(0x00010078UL);
            *game_state = 1;
            break;

        case 1:
            TRACE_LOG(0x00010081UL);
            FUN_06004f08();
            TRACE_LOG(0x00010083UL);
            FUN_060333d8();
            TRACE_LOG(0x00010085UL);
            FUN_060316f0();
            TRACE_LOG(0x00010087UL);
            TRACE_LOG(0x000100B5UL);
            *sub_state = 1;
            *game_state = 2;
            TRACE_LOG(0x000100BBUL);
            FUN_06031a0c();
            TRACE_LOG(0x000100BDUL);
            FUN_06031cca();
            TRACE_LOG(0x000100BFUL);
            break;

        case 2:
            TRACE_LOG(0x000100CEUL);
            FUN_06004f08();
            TRACE_LOG(0x000100D0UL);
            FUN_060054f4();
            TRACE_LOG(0x000100D2UL);
            break;

        case 3:
            TRACE_LOG(0x000100D6UL);
            FUN_06035358();
            TRACE_LOG(0x000100D8UL);
            FUN_06004f08();
            TRACE_LOG(0x000100DAUL);
            FUN_06036808();
            TRACE_LOG(0x000100DCUL);
            break;

        case 4:
            TRACE_LOG(0x000100C4UL);
            FUN_06004f08();
            TRACE_LOG(0x000100C6UL);
            *sub_state = FUN_06042c36();
            TRACE_LOG(0x000100C8UL);
            *game_state = 2;
            break;

        default:
            break;
        }

        TRACE_LOG(0x000100E1UL);
        FUN_060043da();
        TRACE_LOG(0x000100E3UL);
        FUN_06004490();
        TRACE_LOG(0x000100E7UL);
    }
}
