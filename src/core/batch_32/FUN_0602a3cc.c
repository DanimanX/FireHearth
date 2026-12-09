/* ROM 0x0602A3CC */
// @func 0x0602A3CC DECOMPILED
#include "sh2.h"

#define G_060C269C ((u16 *)0x060C269C)
#define G_0000FF00 (*(u32 *)0x0000FF00)
#define G_0007FFFF (*(u32 *)0x0007FFFF)
#define G_060C54D8 (*(u16 *)0x060C54D8)
#define G_0602A4DA (*(u16 *)0x0602A4DA)

void FUN_0602a3cc(u8 *descriptor, s16 sign_flag)
{
    u16 flags;
    u16 *work_base;
    u16 *dest_ptr;
    u32 mask;
    u16 tmp16;

    flags = 1;

    work_base = G_060C269C;

    /* Extract bit 0 from byte at offset 3 */
    flags |= (descriptor[3] & 1);

    /* Extract bit 1 from byte at offset 2 */
    flags |= ((descriptor[2] >> 1) & 2);

    /* Extract bit 2 from byte at offset 1 */
    flags |= ((descriptor[1] >> 2) & 4);

    /* Extract bit 3 from byte at offset 0 */
    flags |= ((descriptor[0] >> 5) & 8);

    /* Extract bits 4-5 from byte at offset 4 */
    flags |= ((descriptor[4] >> 2) & 48);

    if (sign_flag < 0) {
        /* Negative sign_flag: write to word at offset 42 (byte offset 84) */
        dest_ptr = work_base + 42;
        tmp16 = work_base[42] & G_0000FF00;
        flags |= tmp16;
        work_base[42] = flags;
    } else if (sign_flag == 1) {
        /* sign_flag == 1: write to word at offset 52 (byte offset 104) */
        tmp16 = G_0602A4DA;
        dest_ptr = work_base + 48;
        flags = (flags << 8);
        tmp16 = tmp16 & flags;
        work_base[42] = tmp16;
    } else {
        dest_ptr = work_base + 48;
    }

    /* Store masked descriptor word at offset 8 into destination */
    mask = (u32)descriptor[8] | ((u32)descriptor[9] << 8) |
           ((u32)descriptor[10] << 16) | ((u32)descriptor[11] << 24);
    mask >>= 1;
    mask &= G_0007FFFF;
    *(u32 *)dest_ptr = mask;

    /* Ensure the word at 0x060C54D8 is non-zero */
    tmp16 = G_060C54D8;
    if (tmp16 >= 0) {
        tmp16 = 1;
        G_060C54D8 = tmp16;
    }
}
