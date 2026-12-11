/* Translation unit tu_06005dc0 (0x06005DC0..0x06005F54, 404 bytes)
 *
 * Tile/sprite layer initialization, default parameter setup, and work-RAM
 * parameter backup.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06005dc0 (96B): MATCHING   (96 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06005e20 (70B): DECOMPILED (97%; 100% mnem, r3/r0 vs r2/r3 on fixed
 *                                     address load of 0x060BFBB4)
 *   - FUN_06005e66 (98B): DECOMPILED (78%; SHC folds consecutive fixed-address
 *                                     pointer literals into add #2/#1,r3)
 */
#include "sh2.h"

extern void FUN_060afb14(void);
extern void FUN_060afed8(void);
extern void FUN_060affc4(void);
extern void FUN_060afdce(void);
extern void FUN_060afbd8(void);

typedef struct {
    s16 x;
    s16 y;
} XyInt;

#define CALL_060AFB14 ((void (*)(u32))(void *)FUN_060afb14)
#define CALL_060AFED8 ((void (*)(u32, XyInt *))(void *)FUN_060afed8)
#define CALL_060AFFC4 ((void (*)(u32, XyInt *))(void *)FUN_060affc4)
#define CALL_060AFDCE ((void (*)(u32, XyInt *))(void *)FUN_060afdce)
#define CALL_060AFBD8 ((void (*)(void))(void *)FUN_060afbd8)

#define G_060BFBB4 (*(u32 *)0x060BFBB4)
#define G_060A141A (*(u16 *)0x060A141A)

#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBBE (*(u16 *)0x060BFBBE)
#define G_060BFBC0 (*(u16 *)0x060BFBC0)
#define G_060BFBC2 (*(u16 *)0x060BFBC2)
#define G_060BFBC4 (*(u16 *)0x060BFBC4)
#define G_060BFBC6 (*(u16 *)0x060BFBC6)
#define G_060BFBC8 (*(u16 *)0x060BFBC8)
#define G_060BFBCA (*(u16 *)0x060BFBCA)
#define G_060BFC31 (*(u8 *)0x060BFC31)
#define G_060BFC32 (*(u8 *)0x060BFC32)
#define G_060BFC33 (*(u8 *)0x060BFC33)
#define G_060BFC49 (*(u8 *)0x060BFC49)

#define G_06083F54 (*(u16 *)0x06083F54)
#define G_06083F56 (*(u16 *)0x06083F56)
#define G_06083F58 (*(u16 *)0x06083F58)
#define G_06083F5A (*(u16 *)0x06083F5A)
#define G_06083F5C (*(u16 *)0x06083F5C)
#define G_06083F5E (*(u16 *)0x06083F5E)
#define G_06083F60 (*(u16 *)0x06083F60)
#define G_06083F62 (*(u16 *)0x06083F62)
#define G_06083F64 (*(u8 *)0x06083F64)
#define G_06083F65 (*(u8 *)0x06083F65)
#define G_06083F66 (*(u8 *)0x06083F66)
#define G_06083F67 (*(u8 *)0x06083F67)

/* ROM 0x06005DC0 */
// @func 0x06005DC0 MATCHING
void FUN_06005dc0(void)
{
    XyInt rect[2];

    CALL_060AFB14(1);

    rect[0].x = 0x013F;
    rect[0].y = 0x00DF;
    CALL_060AFED8(0, rect);

    rect[0].x = 0;
    rect[0].y = 0;
    rect[1].x = 0x013F;
    rect[1].y = 0x00DF;
    CALL_060AFFC4(0, rect);

    rect[0].x = 0;
    rect[0].y = 0;
    CALL_060AFDCE(0, rect);

    CALL_060AFBD8();
}

/* ROM 0x06005E20 */
// @func 0x06005E20 DECOMPILED
void FUN_06005e20(void)
{
    if (G_060BFBB4 || G_060A141A == 2)
        return;

    G_060BFBBC = 64;
    G_060BFBC0 = 16;
    G_060BFBBE = 32;
    G_060BFBC2 = 0x0400;
    G_060BFBC4 = 0x0200;
    G_060BFBC6 = 0x0100;
    G_060BFBC8 = 0x1000;
    G_060BFBCA = 0x0800;
}

/* ROM 0x06005E66 */
// @func 0x06005E66 DECOMPILED
void FUN_06005e66(void)
{
    G_06083F54 = G_060BFBBC;
    G_06083F56 = G_060BFBC0;
    G_06083F58 = G_060BFBBE;
    G_06083F5A = G_060BFBC2;
    G_06083F5C = G_060BFBC4;
    G_06083F5E = G_060BFBC6;
    G_06083F60 = G_060BFBC8;
    G_06083F62 = G_060BFBCA;

    G_06083F64 = G_060BFC31;
    G_06083F65 = G_060BFC32;
    G_06083F66 = G_060BFC33;
    G_06083F67 = G_060BFC49;
}
