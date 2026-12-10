/* ROM 0x06005B24 */
// @func 0x06005B24 DECOMPILED
#include "sh2.h"

#define G_06083F40 (*(u8 *)0x06083F40)
#define G_060BFBB8 (*(u8 *)0x060BFBB8)
#define G_060BFBB9 (*(u8 *)0x060BFBB9)
#define G_060A13D0 (*(u16 *)0x060A13D0)
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060BFBBA (*(u8 *)0x060BFBBA)
#define G_060A1418 (*(u16 *)0x060A1418)
#define G_060A142C (*(u16 *)0x060A142C)
#define G_060A1424 (*(u32 *)0x060A1424)

extern void FUN_060afb14(void);
extern void FUN_06029516(void);
extern void FUN_06008100(void);
extern void FUN_06039fba(void);
extern void FUN_060306a2(void);
extern void FUN_0603f7a4(void);
extern void FUN_0601e0c2(void);
extern void FUN_0600e220(void);
extern void FUN_0601957e(void);
extern void FUN_060af43c(void);
extern void FUN_06041408(void);
extern void FUN_0601b6fa(void);
extern void FUN_060288f8(void);
extern void FUN_060064ac(void);
extern void FUN_060afbd8(void);
extern void FUN_0602d316(void);
extern void FUN_060aeb48(void);
extern void FUN_06007818(void);
extern void FUN_060043da(void);
extern void FUN_06004490(void);

void FUN_06005b24(void)
{
    u16 mask_a;
    u16 mask_b;
    u16 compare_a;
    u16 compare_b;

    G_06083F40 = 1;

    FUN_060afb14();
    FUN_06029516();
    FUN_06008100();
    FUN_06039fba();
    FUN_060306a2();
    FUN_0603f7a4();
    FUN_0601e0c2();
    FUN_0600e220();
    FUN_0601957e();
    FUN_060af43c();
    FUN_06041408();
    FUN_0601b6fa();
    FUN_060288f8();

    if (G_060BFBB8 == 0) {
        if (G_060BFBB9 == 0) {
            goto skip_sub;
        }
    }
    FUN_060064ac();
skip_sub:

    FUN_060afbd8();

    if (G_060BFBB8 != 0) {
        mask_a = *(u16 *)0x06005C22;
        compare_a = G_060A13D0;
        if ((mask_a & compare_a) != 0) {
            mask_b = *(u16 *)0x06005C24;
            compare_b = G_060A13D2;
            if ((mask_b & compare_b) != 0) {
                G_060BFBB9 = !G_060BFBB9;
            }
        }

        mask_a = *(u16 *)0x06005C22;
        compare_a = G_060A13D0;
        if ((mask_a & compare_a) != 0) {
            mask_b = *(u16 *)0x06005C26;
            compare_b = G_060A13D2;
            if ((mask_b & compare_b) != 0) {
                G_060BFBBA = !G_060BFBBA;
                G_060BFBB9 = 0;
            }
        }
    }

    FUN_0602d316();
    FUN_060aeb48();

    if (G_060BFBB8 != 0) {
        G_060A142C = G_060A1418;
    }

    FUN_06007818();
    FUN_060043da();
    FUN_06004490();

    G_060A1424 = G_060A1424 + 1;
    G_06083F40 = 0;
}
