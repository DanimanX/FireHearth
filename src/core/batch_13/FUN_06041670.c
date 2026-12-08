/* ROM 0x06041670 */
// @func 0x06041670 DECOMPILED
#include "sh2.h"

/* Two adjacent High Work RAM structures: a 24-byte parameter block at
 * 0x060A6CB8 and a one-byte "dirty" flag at 0x060A6CD0. The field meanings
 * beyond the store widths are not known. */
typedef struct {
    u16 f00;        /* 0x00 */
    u16 f02;        /* 0x02 */
    u8  f04;        /* 0x04 */
    u8  f05;        /* 0x05 */
    u16 f06;        /* 0x06 */
    u16 f08;        /* 0x08 */
    u16 f0a;        /* 0x0A */
    u16 f0c;        /* 0x0C */
    u16 f0e;        /* 0x0E */
    u32 f10;        /* 0x10 */
    u32 f14;        /* 0x14 */
} T_060A6CB8;

#define G_060A6CB8 ((volatile T_060A6CB8 *)0x060A6CB8)
#define G_060A6CD0 (*(volatile u8 *)0x060A6CD0)

/* Fills the parameter block from the two arguments and constants taken from
 * the inline literal pool (24, 0x90, 0x127, 0x127-0x58), clears the tail
 * words and raises the flag. No return value. */
void FUN_06041670(u16 a, u32 b)
{
    G_060A6CB8->f02 = a;
    G_060A6CB8->f04 = 0;
    G_060A6CB8->f10 = b;
    G_060A6CB8->f06 = 24;
    G_060A6CB8->f08 = 0x90;
    G_060A6CB8->f0a = 0x127;
    G_060A6CB8->f0c = 0xCF;
    G_060A6CB8->f14 = 0;
    G_060A6CD0 = 1;
}
