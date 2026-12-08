/*
 * sh2.h — SH-2 (SH7604) ABI and low-level helpers
 *
 * Calling convention used by the Sega SDK toolchains:
 *   r4-r7   : arguments 1-4 (further arguments on the stack)
 *   r0      : return value; also the implicit index/scratch register
 *   r1-r3   : volatile scratch
 *   r8-r13  : callee-saved
 *   r14     : frame pointer (only when the frame pointer is not omitted)
 *   r15     : stack pointer (sp)
 *   pr      : return address, saved with `sts.l pr,@-r15`
 *   gbr     : global base, used by gbr-relative addressing (r0 is the offset)
 *
 * SH-2 instructions are 16-bit, 2-byte aligned, big-endian, and several
 * branches have a delay slot: the instruction after bra/bsr/bt.s/bf.s/
 * jmp/jsr/rts executes before the branch takes effect.
 */
#ifndef FIREHEARTH_SH2_H
#define FIREHEARTH_SH2_H

#include <stdint.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;

/* Unaligned access is not supported by the SH-2 bus for these widths;
 * keep MMIO and struct access naturally aligned. */
static inline u8  sh2_rd8 (u32 a) { return *(volatile u8  *)a; }
static inline u16 sh2_rd16(u32 a) { return *(volatile u16 *)a; }
static inline u32 sh2_rd32(u32 a) { return *(volatile u32 *)a; }
static inline void sh2_wr8 (u32 a, u8  v) { *(volatile u8  *)a = v; }
static inline void sh2_wr16(u32 a, u16 v) { *(volatile u16 *)a = v; }
static inline void sh2_wr32(u32 a, u32 v) { *(volatile u32 *)a = v; }

#endif /* FIREHEARTH_SH2_H */
