/* ROM 0x06030B98 */
// @func 0x06030b98 DECOMPILED
#include "sh2.h"

extern u32 FUN_06055ab4(s16 code);
extern u32 FUN_06055958(s16 code);
extern void FUN_06030d8a(s32 slot, u32 count, u32 data);

/*
 * Walks a 16-bit code through two lookup stages, publishing each derived
 * value with FUN_06030d8a into successively lower slots (32, then 24).
 * The outer counter steps by 3 against a limit of 3, so the body runs once.
 */
void FUN_06030b98(s16 code)
{
    s16 current_code;
    s32 slot;
    s32 step;
    u32 derived;

    current_code = code;
    slot = 32;
    step = 0;

    do {
        derived = FUN_06055ab4(current_code);
        FUN_06030d8a(slot, 4, derived + 34);

        slot -= 8;
        current_code = (s16)FUN_06055958(current_code);

        derived = FUN_06055ab4(current_code);
        FUN_06030d8a(slot, 4, derived + 34);

        slot -= 8;
        current_code = (s16)FUN_06055958(current_code);

        step += 3;
    } while (step < 3);
}
