/* Translation unit tu_0603d6d8 (0x0603D6D8..0x0603D93C, 612 bytes) */
#include "sh2.h"

extern void FUN_0603bdbc(void);

#define CALL_0603BDBC     ((void (*)(s32, s32, s32))(void *)FUN_0603bdbc)
#define CALL_0603BDBC_S16 ((void (*)(s16, s16, s16))(void *)FUN_0603bdbc)

#define G_060A4CF8 (*(s16 *)0x060A4CF8)
#define G_060A4D0A (*(u8 *)0x060A4D0A)
#define G_060A4D0C (*(s8 *)0x060A4D0C)
#define G_06074892 (*(u16 *)0x06074892)
#define G_06074894 (*(s16 *)0x06074894)
#define G_06074896 (*(s16 *)0x06074896)
#define G_06074898 (*(s16 *)0x06074898)
#define G_0607489A (*(s16 *)0x0607489A)

/* ROM 0x0603D6D8 */
// @func 0x0603D6D8 DECOMPILED
void FUN_0603d6d8(s16 x, s16 y, s16 dx)
{
    s16 tbl[5] = { 49, 50, 51, 50, 49 };

    if ((G_060A4D0A & 7) == 0) {
        G_06074892++;
        if (G_06074892 > 4) {
            G_06074892 = 0;
        }
    }
    CALL_0603BDBC_S16((s16)(dx + x), y, tbl[G_06074892]);
}

/* ROM 0x0603D73C */
// @func 0x0603D73C DECOMPILED
void FUN_0603d73c(s32 x, s32 y, u16 idx)
{
    if ((G_060A4D0A & 7) == 0) {
        if (G_06074894 == 0) {
            G_06074894 = 1;
        } else {
            G_06074894 = 0;
        }
    }
    CALL_0603BDBC(x, y, (s32)idx * 2 + G_06074894 + 43);
}

/* ROM 0x0603D772 */
// @func 0x0603D772 DECOMPILED
void FUN_0603d772(s32 x, s32 y)
{
    s32 base = 0;

    if (G_060A4CF8 == 2) {
        base = 6;
    }
    if ((G_060A4D0A & 15) == 0) {
        if (G_06074896 == 0) {
            G_06074896 = 1;
        } else {
            G_06074896 = 0;
        }
    }
    CALL_0603BDBC(x, y, G_06074896 + base + 49);
}

/* ROM 0x0603D7AC */
// @func 0x0603D7AC DECOMPILED
void FUN_0603d7ac(s32 x, s32 y)
{
    if ((G_060A4D0A & 15) == 0) {
        if (G_06074898 == 0) {
            G_06074898 = 1;
        } else {
            G_06074898 = 0;
        }
    }
    CALL_0603BDBC(x, y, G_06074898 + 51);
}

/* ROM 0x0603D7D4 */
// @func 0x0603D7D4 DECOMPILED
void FUN_0603d7d4(s32 x, s32 y)
{
    if ((G_060A4D0A & 15) == 0) {
        if (G_0607489A == 0) {
            G_0607489A = 1;
        } else {
            G_0607489A = 0;
        }
    }
    CALL_0603BDBC(x, y, G_0607489A + 53);
}

/* ROM 0x0603D7FC */
// @func 0x0603D7FC DECOMPILED
void FUN_0603d7fc(s32 x, s32 y, s16 idx)
{
    CALL_0603BDBC(x, y, idx + 52);
    CALL_0603BDBC(x + 16, y, 55);
    CALL_0603BDBC(x + 64, y, 56);
}

/* ROM 0x0603D842 */
// @func 0x0603D842 DECOMPILED
void FUN_0603d842(s16 x, s16 y, s16 idx)
{
    CALL_0603BDBC_S16(x, y, (s16)(idx + 57));
    CALL_0603BDBC_S16((s16)(x + 64), y, 56);
}

/* ROM 0x0603D874 */
// @func 0x0603D874 DECOMPILED
void FUN_0603d874(s16 x, s32 y)
{
    s16 tbl[3][5] = {
        { 68, 68, 67, 69, 70 },
        { 69, 70, 67, 68, 68 },
        { 69, 70, 68, 68, 67 }
    };
    s16 i;

    for (i = 0; i < 5; i++) {
        CALL_0603BDBC(x, y + i * 16, tbl[G_060A4D0C][i]);
    }
}
