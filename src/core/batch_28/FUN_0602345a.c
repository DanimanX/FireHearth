/* ROM 0x0602345A */
// @func 0x0602345A DECOMPILED
#include "sh2.h"

/* Scrubs one 512-byte record: opens it with FUN_0600b07c(record, 8, 0, 0, 0)
 * (the fifth argument is the word pushed before the call), then
 *   byte  +142 = 48, byte +133 = 0,
 *   half  +108 clears bits 0, 1, 4, 2, 6, 7 (0xFFFE, 0xFFFD, 0xFFEF,
 *        0xFFFB, 0xFFBF, 0xFF7F, each as its own read-modify-write),
 *   byte  +64 = 0, byte +4 = 1.
 * r0 still holds the constant 1 from the last store when the routine
 * returns, but it is only the store value here (mov #1,r0 / mov.b r0,@),
 * so the function is declared void. */
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[59];
    u8 f64;
    u8 pad65[43];
    volatile u16 flags;
    u8 pad110[23];
    u8 f133;
    u8 pad134[8];
    u8 f142;
} Record_0602345a;

extern void FUN_0600b07c(Record_0602345a *record, s16 a, s16 b, u32 c, u32 d);

void FUN_0602345a(Record_0602345a *record)
{
    FUN_0600b07c(record, 8, 0, 0, 0);

    record->f142 = 48;
    record->f133 = 0;

    record->flags &= 0xFFFE;
    record->flags &= 0xFFFD;
    record->flags &= 0xFFEF;
    record->flags &= 0xFFFB;
    record->flags &= 0xFFBF;
    record->flags &= 0xFF7F;

    record->f64 = 0;
    record->f4 = 1;
}
