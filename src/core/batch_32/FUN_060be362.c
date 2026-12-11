/* ROM 0x060BE362 */
// @func 0x060BE362 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void);
extern void FUN_060b7a5e(void);

typedef struct {
    u16 w[4];
} CmdBuf_060be362;

#define FN_060B7A48 ((void (*)(CmdBuf_060be362 *))(void *)FUN_060b7a48)
#define FN_060B7A5E ((u32 (*)(u32, CmdBuf_060be362 *))(void *)FUN_060b7a5e)

/* Builds an 8-byte command block on the stack: initializes it via
   FUN_060b7a48, sets tag 68 and the low bytes of second_value and first_value
   at offsets 1 and 4, then submits it to FUN_060b7a5e(64, &buf). */
void FUN_060be362(u32 first_value, u32 second_value)
{
    CmdBuf_060be362 buf;

    FN_060B7A48(&buf);

    ((u8 *)&buf)[0] = 68;
    ((u8 *)&buf)[1] = (u8)second_value;
    ((u8 *)&buf)[4] = (u8)first_value;

    FN_060B7A5E(64, &buf);
}
