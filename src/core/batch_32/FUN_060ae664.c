/* ROM 0x060AE664 */
// @func 0x060AE664 DECOMPILED
#include "sh2.h"

extern void FUN_060563cc(u32 channel, u16 port, u16 *data);

#define G_060AE770 (*(u16 *)0x060AE770)
#define G_060AE774 (*(u32 *)0x060AE774)
#define G_060AE778 (*(u32 *)0x060AE778)
#define G_060AE77C (*(u32 *)0x060AE77C)
#define G_060AE780 (*(u32 *)0x060AE780)
#define G_060AE784 (*(u32 *)0x060AE784)
#define G_060AE788 (*(u32 *)0x060AE788)
#define G_060AE78C (*(u32 *)0x060AE78C)
#define G_060AE790 (*(u32 *)0x060AE790)
#define G_060AE794 (*(u32 *)0x060AE794)
#define G_060AE798 (*(u32 *)0x060AE798)
#define G_060AE834 (*(u16 *)0x060AE834)
#define G_060AE838 (*(u32 *)0x060AE838)
#define G_060AE83C (*(u32 *)0x060AE83C)
#define G_060AE840 (*(u32 *)0x060AE840)

void FUN_060ae664(void)
{
    u32 mask_fffe = G_060AE774;
    u16 *work_base = (u16 *)G_060AE778;
    u16 *work_ptr = (u16 *)G_060AE77C;
    u16 port1 = G_060AE770;
    void (*send_func)(u32, u16, u16 *) = (void (*)(u32, u16, u16 *))G_060AE780;

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & mask_fffe));

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & G_060AE784));

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & G_060AE788));

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & G_060AE78C));

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & G_060AE790));

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & G_060AE794));

    send_func(1, port1, work_base);
    work_ptr[0] = (u16)((work_ptr[0] & G_060AE798));

    work_ptr[1] = (u16)((work_ptr[1] & mask_fffe));

    send_func(1, port1, work_base);
    work_ptr[1] = (u16)((work_ptr[1] & G_060AE784));

    send_func(1, port1, work_base);
    work_ptr[1] = (u16)((work_ptr[1] & G_060AE788));

    send_func(1, port1, work_base);
    work_ptr[1] = (u16)((work_ptr[1] & G_060AE78C));

    send_func(1, port1, work_base);
    work_ptr[1] = (u16)((work_ptr[1] & G_060AE790));

    port1 = G_060AE770;
    send_func = (void (*)(u32, u16, u16 *))G_060AE780;

    work_ptr[1] = (u16)((work_ptr[1] & G_060AE790));

    port1 = G_060AE834;
    send_func = (void (*)(u32, u16, u16 *))G_060AE838;

    send_func(1, port1, work_base);
    work_ptr[1] = (u16)((work_ptr[1] & G_060AE83C));

    send_func(1, port1, work_base);
    work_ptr[1] = (u16)((work_ptr[1] & G_060AE840));

    work_ptr[2] = 0;

    send_func(1, port1, work_base);
    work_ptr[2] = 0;

    send_func(1, port1, work_base);
    work_ptr[3] = 0;

    send_func(1, port1, work_base);
    work_ptr[4] = 0;

    send_func(1, port1, work_base);
    work_ptr[5] = 0;
}
