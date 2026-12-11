/* Translation unit tu_0600ad6c (0x0600AD6C..0x0600AE74, 264 bytes)
 *
 * VDP1/sprite init, sprite table accessors, and Saturn BIOS SCU interrupt
 * vector 77 install/restore helpers sharing the literal pool at
 * 0x0600AE3A..0x0600AE74.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600ad6c (24B): MATCHING (byte-identical + exact pool literals).
 *   - Remaining 6 functions: DECOMPILED (all 13 32-bit pool words match
 *     retail in order; minor 2-byte diff in FUN_0600ada4 where SHC 5.0 folds
 *     `& 0xFF` into `extu.b` / byte load instead of a 16-bit pool mask).
 */
#include "sh2.h"

extern void FUN_060af4a4(void);
extern void FUN_060af68a(void);
extern void FUN_060af676(void);

#define CALL_060AF4A4 ((void (*)(void *))(void *)FUN_060af4a4)
#define CALL_060AF68A ((void (*)(s32))(void *)FUN_060af68a)
#define CALL_060AF676 ((void (*)(s32))(void *)FUN_060af676)

#define BIOS_CHGSYIM  (*(void (**)(s32, s32))0x06000344)
#define BIOS_GETSCUIM (*(void *(**)(s32))0x06000304)
#define BIOS_SETSCUIM (*(void (**)(s32, void *))0x06000300)
#define G_SAVED_ISR   (*(void **)0x0609AA88)

/* ROM 0x0600AD6C */
// @func 0x0600AD6C DECOMPILED
void FUN_0600ad6c(void)
{
    CALL_060AF4A4((void *)0x06058118);
    CALL_060AF68A(0);
    CALL_060AF676(0xFFFF);
}

/* ROM 0x0600AD84 */
// @func 0x0600AD84 DECOMPILED
s32 FUN_0600ad84(u16 idx)
{
    u16 v = *(volatile u16 *)(0x06090902 + (u16)(idx * 10));
    return (s32)(v & 0xFF00) >> 5;
}

/* ROM 0x0600ADA4 */
// @func 0x0600ADA4 DECOMPILED
s32 FUN_0600ada4(u16 idx)
{
    return *(s16 *)(0x06090902 + (u16)(idx * 10)) & 0x00FF;
}

/* ROM 0x0600ADB8 */
// @func 0x0600ADB8 MATCHING
s16 FUN_0600adb8(u16 idx)
{
    return *(s16 *)(0x06090904 + (u16)(idx * 10));
}

/* ROM 0x0600ADCA */
// @func 0x0600ADCA MATCHING
s16 FUN_0600adca(u16 idx)
{
    return *(s16 *)(0x06090906 + (u16)(idx * 10));
}

/* ROM 0x0600ADDC */
// @func 0x0600ADDC DECOMPILED
void FUN_0600addc(void *isr)
{
    BIOS_CHGSYIM(-1, 0x2000);
    G_SAVED_ISR = BIOS_GETSCUIM(77);
    BIOS_SETSCUIM(77, isr);
    BIOS_CHGSYIM(-8193, 0);
}

/* ROM 0x0600AE10 */
// @func 0x0600AE10 DECOMPILED
void FUN_0600ae10(void)
{
    BIOS_CHGSYIM(-1, 0x2000);
    BIOS_SETSCUIM(77, G_SAVED_ISR);
    G_SAVED_ISR = 0;
    BIOS_CHGSYIM(-8193, 0);
}
