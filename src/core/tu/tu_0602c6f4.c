/* Translation unit tu_0602c6f4 (0x0602C6F4..0x0602C818, 292 bytes)
 *
 * Sound driver command retry wrappers sharing the literal pool at 0x0602C804.
 *
 * Includes the 3 intervening sound-driver wrappers (0x0602C746, 0x0602C7A4,
 * 0x0602C7C8) that sit between scsp_cmd_dispatch and scsp_cmd_flush in this TU so
 * the shared literal pool offsets match the original binary.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - scsp_cmd_dispatch (82B): MATCHING (byte-identical + exact pool literals).
 *   - scsp_cmd_flush (52B): MATCHING (byte-identical + exact pool literals).
 */
#include "sh2.h"

extern void FUN_060b30a0(void);
extern void FUN_060b2ea2(void);

#define CALL_060B30A0 ((u8 (*)(s32, s32, s32))(void *)FUN_060b30a0)
#define CALL_060B2EA2 ((u8 (*)(s32, s32, s32, s32))(void *)FUN_060b2ea2)
#define CALL_060B2FB2 ((u8 (*)(s32))0x060B2FB2)
#define CALL_060B3028 ((void (*)(s32))0x060B3028)

/* ROM 0x0602C6F4 */
// @func 0x0602C6F4 MATCHING
void scsp_cmd_dispatch(s32 a, s8 b)
{
    s32 i;

    i = 0;
    while (i++ < 100 && CALL_060B30A0(0, 127, 0) != 0)
        ;
    i = 0;
    while (i++ < 100 && CALL_060B2EA2(0, a, b, 7) != 0)
        ;

    *(u8 *)0x0609D136 = (u8)a;
}

/* ROM 0x0602C746 (unreferenced in symbols.txt, part of tu_0602c6f4) */
void FUN_0602c746(s32 a, s8 b, s8 c, s8 d)
{
    s32 i;

    i = 0;
    while (i++ < 100 && CALL_060B30A0(0, c, d) != 0)
        ;
    i = 0;
    while (i++ < 100 && CALL_060B2EA2(0, a, b, 7) != 0)
        ;

    *(u8 *)0x0609D136 = (u8)a;
}

/* ROM 0x0602C7A4 (unreferenced in symbols.txt, part of tu_0602c6f4) */
void FUN_0602c7a4(void)
{
    s32 i;

    i = 0;
    while (i++ < 100 && CALL_060B2FB2(0) != 0)
        ;
}

/* ROM 0x0602C7C8 (unreferenced in symbols.txt, part of tu_0602c6f4) */
void FUN_0602c7c8(void)
{
    CALL_060B3028(0);
}

/* ROM 0x0602C7CE */
// @func 0x0602C7CE MATCHING
void scsp_cmd_flush(s8 a, s8 b)
{
    s32 i;

    i = 0;
    while (i++ < 100 && CALL_060B30A0(0, a, b) != 0)
        ;
}
