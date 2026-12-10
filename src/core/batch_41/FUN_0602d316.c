/* ROM 0x0602D316 */
// @func 0x0602D316 DECOMPILED
#include "sh2.h"

extern void FUN_0602cf94(void);
extern void FUN_0602ce70(void);
extern void FUN_060b4ffe(void);
extern void FUN_060b4f6c(u32 stream, s32 *status, s32 *read_size);
extern void FUN_060b4954(u32 stream);
extern void FUN_0602d148(void);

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
        FUN_0602cf94();
        FUN_0602ce70();
    }

    stream_ptr = (u32 *)0x060A4920;
    if (*stream_ptr == 0) {
        return;
    }

    buf_ptr = (volatile u32 *)(0x0609D158 + 0x20000000);
    if (*buf_ptr != 0) {
        return;
    }

    FUN_060b4ffe();
    FUN_060b4f6c(*stream_ptr, &status, &read_size);

    remain_ptr = (s32 *)0x0609E1BC;
    toggle_ptr = (s8 *)0x0609E1B8;

    if (read_size >= *remain_ptr) {
        FUN_060b4954(*stream_ptr);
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
        FUN_0602d148();
        *(s8 *)0x060A4924 = 1;
    }
}
