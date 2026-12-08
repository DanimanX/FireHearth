/* ROM 0x0602CDEE */
// @func 0x0602CDEE DECOMPILED
#include "sh2.h"

/* Vector slot in High Work RAM holding the service routine that is called
 * with (0x94, 0x060A998C); the two one-byte mailboxes at 0x0606B974 /
 * 0x0606B978 hold pointers to the status bytes. */
#define P_06000310 (*(u32 *)0x06000310)
#define P_0606B974 (*(u32 *)0x0606B974)
#define P_0606B978 (*(u32 *)0x0606B978)
#define B_0609E1C0 (*(u8 *)0x0609E1C0)

/* The last displacement is a mov.w pool word, 0xFE10, and `mov.w`
 * sign-extends it, so the byte touched is at 0xFFFFFE10. */
#define B_FFFFFE10 (*(u8 *)0xFFFFFE10)

/* Signals the CD/mailbox service, posts command 1 and command 2 through the
 * two byte mailboxes, spins until the first mailbox reports bit 0 clear
 * (`mov.b`/`extu.b`/`tst #1`), clears bit 7 of the byte at 0xFFFFFE10 and
 * finally writes 1 to 0x0609E1C0 in the rts delay slot.  The first call goes
 * through the function pointer stored at 0x06000310. */
void FUN_0602cdee(void)
{
    ((void (*)(u32, u32))P_06000310)(0x0094, 0x060A998C);
    *(u8 *)P_0606B974 = 1;
    *(u8 *)P_0606B978 = 2;
    while ((*(u8 *)P_0606B974 & 1) != 0)
        ;
    B_FFFFFE10 = (u8)(B_FFFFFE10 & 0x7F);
    B_0609E1C0 = 1;
}
