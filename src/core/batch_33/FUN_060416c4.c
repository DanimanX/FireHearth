/* ROM 0x060416C4 */
// @func 0x060416C4 DECOMPILED
#include "sh2.h"

#define G_060A6C10 (*(u32 *)0x060A6C10)
#define G_060A1454 (*(u8  *)0x060A1454)
#define G_060A6CD0 (*(u8  *)0x060A6CD0)
#define G_060A48FA (*(u8  *)0x060A48FA)
#define G_060A48F3 (*(u8  *)0x060A48F3)

extern void FUN_06005b24(void);
extern s32 FUN_0603fede(s16, s16, s16, s16);
extern void FUN_06040cca(s32, s32, s32, s32, s32);
extern void FUN_06040710(s32, s32, s32, s32, s32);
extern void FUN_06040044(s32, s32, s32, s32, s32);
extern void FUN_06041572(s32, s32, s32, s32, s32);
extern void FUN_06040200(s32, s32, s32, s32, s32);

void FUN_060416c4(void)
{
    u32 *entry;
    u32 loop_counter;
    u32 *work_base;
    s32 i;
    s32 result;

    loop_counter = 1;
    work_base = (u32 *)G_060A6C10;

    for (i = 0; i < 8; i++) {
        if ((*(u8 *)(work_base + 4) & 0x80) == 0) {
            goto check_loop_end;
        }
        if ((*(s16 *)(work_base + 2)) < 0) {
            goto check_loop_end;
        }

        FUN_06005b24();

        G_060A1454 = 1;

        result = FUN_0603fede(
            *(s16 *)(work_base + 6),
            *(s16 *)(work_base + 8),
            *(s16 *)(work_base + 10),
            *(s16 *)(work_base + 12)
        );

        *(u32 *)(work_base + 20) = result;

        FUN_06040cca(*(u32 *)(work_base + 20), 0, 0, *(u8 *)(work_base + 5), 0);

        *(s16 *)work_base = *(s16 *)(work_base + 2);

        FUN_06040710(*(u32 *)(work_base + 20), 0, 0, *(s16 *)work_base, 0);

        FUN_06040044(*(u32 *)(work_base + 20), 0, 0, 0, 0);

        G_060A6CD0 = 0;

        FUN_06041572(*(u32 *)(work_base + 20), 0, 0, 0, 0);

        if (G_060A48FA != 127) {
            G_060A1454 = 0;
        }

check_loop_end:
        if ((*(u8 *)(work_base + 4) & 0x80) == 0) {
            goto advance_entry;
        }

        switch (*(u8 *)(work_base + 4) & 0x7F) {
        case 1: {
            s32 *dest = (s32 *)(*(u32 *)(work_base + 20));
            s32 *src = (s32 *)(*(u32 *)(work_base + 16));
            s32 j;
            for (j = 0; j < 2; j++) {
                dest[j] = src[j];
            }
            FUN_06040cca(
                *(u32 *)(work_base + 20), 0, 0,
                *(u8 *)(work_base + 5), 0
            );
            *(u8 *)(*(u32 *)(work_base + 20) + 34) = 1;
            *(u8 *)(work_base + 4) = 0;
            break;
        }
        case 2: {
            s16 current_val = *(s16 *)work_base;
            s16 new_val = *(s16 *)(work_base + 2);
            if (current_val == new_val) {
                break;
            }
            if (new_val >= 0) {
                *(s8 *)(*(u32 *)(work_base + 20) + 3) = 0;
            } else {
                *(s8 *)(*(u32 *)(work_base + 20) + 3) = 1;
            }
            *(u8 *)(work_base + 4) = 0;

            FUN_06040200(*(u32 *)(work_base + 20), 0, 0, 0, 0);

            *(s16 *)work_base = *(s16 *)(work_base + 2);

            FUN_06040710(*(u32 *)(work_base + 20), 0, 0, *(s16 *)work_base, 0);

            if (*(u8 *)(*(u32 *)(work_base + 20) + 3) == 1) {
                *(s16 *)work_base = (s16)(u16)0xFFFF;
            }
            *(s8 *)(*(u32 *)(work_base + 20) + 3) = 0;
            break;
        }
        case 5: {
            s16 val_a = *(s16 *)(work_base + 6) + 8;
            s16 val_b = *(s16 *)(work_base + 8) + 8;
            s16 val_c = *(s16 *)(work_base + 10) - 8;
            s16 val_d = *(s16 *)(work_base + 12) - 8;
            s32 *dest = (s32 *)(*(u32 *)(work_base + 20) + 4);
            dest[0] = val_a;
            dest[1] = val_b;
            dest[2] = val_c;
            dest[3] = val_d;
            break;
        }
        default:
            break;
        }

advance_entry:
        *(u8 *)(work_base + 4) = *(u8 *)(work_base + 4) & 0x7F;
        loop_counter++;
        work_base += 6;
        if (loop_counter < 8) {
            goto check_loop_end;
        }
    }

    if (G_060A48F3 == 2) {
        work_base = (u32 *)5;
        FUN_06005b24();
    }
}
