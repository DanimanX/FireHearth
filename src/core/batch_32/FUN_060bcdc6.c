/* ROM 0x060BCDC6 */
// @func 0x060BCDC6 DECOMPILED
#include "sh2.h"

extern void FUN_060bce5c(void);
extern void FUN_060bcff4(void);
extern void FUN_060bd060(void);
extern void FUN_060bd1b0(void);
extern void FUN_060bd240(void);
extern void FUN_060bd368(void);
extern void FUN_060bd676(void);
extern void FUN_060bd498(void);

void FUN_060bcdc6(u32 case_index)
{
    switch (case_index) {
    case 0:
        FUN_060bce5c();
        break;
    case 1:
        FUN_060bcff4();
        break;
    case 2:
        FUN_060bd060();
        break;
    case 3:
        FUN_060bd1b0();
        break;
    case 4:
        FUN_060bd240();
        break;
    case 5:
        FUN_060bd368();
        break;
    case 6:
        FUN_060bd676();
        break;
    case 7:
        FUN_060bd498();
        break;
    default:
        break;
    }
}
