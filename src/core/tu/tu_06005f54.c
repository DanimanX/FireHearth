/* Translation unit tu_06005f54 (0x06005F54..0x060060E0, 396 bytes)
 *
 * Parameter block copy, initialization calls, and flag toggle helpers
 * (exact 0x18C-byte TU layout including unreferenced helpers at 0x06006020,
 * 0x06006026, and 0x0600602E):
 *   - FUN_06005f54 (98B): DECOMPILED (CLOSE 100% of 49 insns; exact pool size,
 *                         1-slot scratch register rotation r2/r3/r1 vs r3/r1/r2)
 *   - FUN_06005fb6 (26B): MATCHING   (26 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06005fd0 (80B): DECOMPILED (CLOSE 100% of 40 insns; 100% byte-identical
 *                         code, extern tail-call FUN_060ae844 is unrelocated in .o)
 *   - FUN_06006036  (8B): MATCHING   (8 bytes byte-identical under SHC 5.0r32)
 *   - FUN_0600603e  (8B): DECOMPILED (CLOSE 100% of 4 insns; byte-identical code
 *                         and own pool literal, trailing shared pool has externs)
 */
#include "sh2.h"

extern void FUN_060ac868(void);
extern void FUN_060aeb48(void);
extern void FUN_060acbcc(void);
extern void FUN_060aca88(void);
extern void FUN_060acce8(void);
extern void FUN_06007be6(void);

#define CALL_060AC868 ((void (*)(u32))(void *)FUN_060ac868)
#define CALL_060AEB48 ((void (*)(void))(void *)FUN_060aeb48)
#define CALL_060ACBCC ((void (*)(u32, u32, u32))(void *)FUN_060acbcc)
#define CALL_060ACA88 ((void (*)(u32, u32, u32))(void *)FUN_060aca88)
#define CALL_060ACCE8 ((void (*)(u32, u32))(void *)FUN_060acce8)
#define CALL_06007BE6 ((void (*)(u32))(void *)FUN_06007be6)

extern void FUN_060ae844(u32 a0);

extern u16 D_06083f54;
extern u16 D_06083f56;
extern u16 D_06083f58;
extern u16 D_06083f5a;
extern u16 D_06083f5c;
extern u16 D_06083f5e;
extern u16 D_06083f60;
extern u16 D_06083f62;
extern u8  D_06083f64;
extern u8  D_06083f65;
extern u8  D_06083f66;
extern u8  D_06083f67;

extern u16 D_060bfbbc;
extern u16 D_060bfbbe;
extern u16 D_060bfbc0;
extern u16 D_060bfbc2;
extern u16 D_060bfbc4;
extern u16 D_060bfbc6;
extern u16 D_060bfbc8;
extern u16 D_060bfbca;
extern u8  D_060bfc31;
extern u8  D_060bfc32;
extern u8  D_060bfc33;
extern u8  D_060bfc49;

/* ROM 0x06005F54 */
// @func 0x06005F54 DECOMPILED
void FUN_06005f54(void)
{
    D_060bfbbc = D_06083f54;
    D_060bfbc0 = D_06083f56;
    D_060bfbbe = D_06083f58;
    D_060bfbc2 = D_06083f5a;
    D_060bfbc4 = D_06083f5c;
    D_060bfbc6 = D_06083f5e;
    D_060bfbc8 = D_06083f60;
    D_060bfbca = D_06083f62;
    D_060bfc31 = D_06083f64;
    D_060bfc32 = D_06083f65;
    D_060bfc33 = D_06083f66;
    D_060bfc49 = D_06083f67;
}

/* ROM 0x06005FB6 */
// @func 0x06005FB6 MATCHING
void FUN_06005fb6(void)
{
    CALL_060AC868(0);
    CALL_060AEB48();
    CALL_060ACBCC(0x0004013F, 0x0100, 0);
}

/* ROM 0x06005FD0 */
// @func 0x06005FD0 DECOMPILED
void FUN_06005fd0(void)
{
    CALL_060ACA88(6, 0, 0);
    CALL_060ACCE8(8, 4);
    CALL_060ACCE8(4, 5);
    CALL_060ACCE8(0x2000, 7);
    CALL_060ACCE8(0x0400, 4);
    CALL_060ACCE8(0x0800, 4);
    CALL_060ACCE8(0x1000, 6);
    CALL_060ACCE8(0x0200, 3);
    CALL_060ACCE8(0x4000, 4);
    CALL_060ACCE8(0x8000, 6);
    FUN_060ae844(60);
}

/* ROM 0x06006020 (unreferenced helper in retail TU) */
void FUN_06006020(void)
{
    CALL_06007BE6(0);
}

/* ROM 0x06006026 (unreferenced helper in retail TU) */
void FUN_06006026(void)
{
    *(volatile u8 *)0x06083F68 = 0;
}

/* ROM 0x0600602E (unreferenced helper in retail TU) */
void FUN_0600602e(void)
{
    *(volatile u8 *)0x06083F68 = 1;
}

/* ROM 0x06006036 */
// @func 0x06006036 MATCHING
void FUN_06006036(void)
{
    *(volatile u8 *)0x06083F69 = 0;
}

/* ROM 0x0600603E */
// @func 0x0600603E DECOMPILED
void FUN_0600603e(void)
{
    *(volatile u8 *)0x06083F69 = 1;
}
