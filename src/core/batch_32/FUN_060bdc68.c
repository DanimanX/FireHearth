/* ROM 0x060BDC68 */
// @func 0x060BDC68 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *record);
extern void FUN_060b7a5e(u32 size);

/* 12-byte descriptor built on the stack and handed to FUN_060b7a48. */
typedef struct {
    u8  tag;         /* +0 : always 82 */
    u8  unused_01;   /* +1 : never written */
    u16 word_02;     /* +2 : second argument */
    u8  byte_04;     /* +4 : first argument */
    u8  unused_05;   /* +5 : never written */
    u16 word_06;     /* +6 : third argument */
} Desc060BDC68;

/* Saves its three arguments, starts a descriptor with FUN_060b7a48,
   fills the descriptor in, then allocates 64 bytes with FUN_060b7a5e. */
void FUN_060bdc68(u8 first_arg, u16 second_arg, u16 third_arg)
{
    u8  saved_first;      /* r15 + 0  */
    u16 saved_third;      /* r15 + 4  */
    u16 saved_second;     /* r15 + 8  */
    Desc060BDC68 desc;    /* r15 + 12 */

    saved_first  = first_arg;
    saved_third  = third_arg;
    saved_second = second_arg;

    FUN_060b7a48(&desc);

    desc.tag      = 82;
    desc.word_02  = saved_second;
    desc.byte_04  = saved_first;
    desc.word_06  = saved_third;

    FUN_060b7a5e(64);
}
