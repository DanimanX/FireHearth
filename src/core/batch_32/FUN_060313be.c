/* ROM 0x060313BE */
// @func 0x060313BE DECOMPILED
#include "sh2.h"

#define G_20100063 (*(volatile u8 *)0x20100063)
#define G_2010001F (*(volatile u8 *)0x2010001F)
#define G_060A49BC (*(u32 *)0x060A49BC)

extern u32 FUN_060315e0(u32 *param, u32 arg1);

u32 FUN_060313be(u32 *param1, u32 *param2)
{
    u32 result;
    u32 retry_count;
    u32 device_ptr;
    u32 command;
    u32 status;

    /* Wait for hardware register 0x20100063 bit 0 to clear */
    while ((G_20100063 & 1) != 0)
        ;

    /* Signal: write 1 to 0x20100063, then 26 to 0x2010001F */
    G_20100063 = 1;
    G_2010001F = 26;

    /* Wait for 0x20100063 bit 0 to set */
    while ((G_20100063 & 1) == 0)
        ;

    retry_count = 0;

    do {
        device_ptr = *(u32 *)0x06000354;
        command = *(u32 *)(device_ptr + 20);
        result = FUN_060315e0(&G_060A49BC, command);

        if (result == 0) {
            /* Wait for 0x20100063 bit 0 to clear */
            while ((G_20100063 & 1) != 0)
                ;

            /* Signal: write 1 to 0x20100063, then 25 to 0x2010001F */
            G_20100063 = 1;
            G_2010001F = 25;

            /* Wait for 0x20100063 bit 0 to set */
            while ((G_20100063 & 1) == 0)
                ;

            return G_060A49BC;
        }

        retry_count++;

        if (retry_count >= 5) {
            result = (u32)-7;
            break;
        }

        /* Wait for 0x20100063 bit 0 to clear */
        while ((G_20100063 & 1) != 0)
            ;

        /* Signal: write 1 to 0x20100063, then 25 to 0x2010001F */
        G_20100063 = 1;
        G_2010001F = 25;

        /* Wait for 0x20100063 bit 0 to set */
        while ((G_20100063 & 1) == 0)
            ;

    } while (1);

    return result;
}
