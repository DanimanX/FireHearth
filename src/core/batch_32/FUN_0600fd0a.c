/* ROM 0x0600FD0A */
// @func 0x0600FD0A DECOMPILED
#include "sh2.h"

extern void FUN_06007ba2(u32);

/*
 * Processes 16-bit samples from a source buffer, extracting 5-bit fields
 * (R/G/B channels) and clamping each against a signed threshold.
 *
 * r4 = threshold (sign-extended byte)
 * r5 = zero constant
 * r6 = source pointer (u16*)
 * r7 = 0x8000 mask (loaded from pool)
 * r12 = offset A (added to field1)
 * r13 = offset B (added to field3)
 * r11 = offset C (added to field2)
 */
void FUN_0600fd0a(u32 threshold, u32 zero, u16 *src, u32 offsetA, u32 offsetB, u32 offsetC)
{
    u32 mask;
    u32 mask31;
    u32 i;
    u32 field1, field2, field3;
    u32 clamped1, clamped2, clamped3;
    u32 packed;
    u32 raw;

    FUN_06007ba2((u32)(s8)threshold << 4);

    mask = 0x8000;
    mask31 = 31;
    i = 0;

    /* --- Sample 0 --- */
    raw = *src;
    field1 = raw & mask;
    field2 = (raw & 0xFFFF) >> 5;
    field3 = (raw & 0xFFFF) >> 10;

    clamped1 = (field1 > threshold) ? ((field1 > 0) ? field1 : zero) : threshold;
    clamped2 = ((field2 + offsetA) > threshold) ? (((field2 + offsetA) > 0) ? (field2 + offsetA) : zero) : threshold;
    clamped3 = ((field3 + offsetB) > threshold) ? (((field3 + offsetB) > 0) ? (field3 + offsetB) : zero) : threshold;

    packed = (clamped3 << 10) | ((clamped2 + offsetC) << 5) | clamped1;
    *src++ = (u16)packed;

    /* --- Sample 1 --- */
    raw = *src;
    field1 = raw & mask;
    field2 = (raw & 0xFFFF) >> 5;
    field3 = (raw & 0xFFFF) >> 10;

    clamped1 = (field1 > threshold) ? ((field1 > 0) ? field1 : zero) : threshold;
    clamped2 = ((field2 + offsetA) > threshold) ? (((field2 + offsetA) > 0) ? (field2 + offsetA) : zero) : threshold;
    clamped3 = ((field3 + offsetB) > threshold) ? (((field3 + offsetB) > 0) ? (field3 + offsetB) : zero) : threshold;

    packed = (clamped3 << 10) | ((clamped2 + offsetC) << 5) | clamped1;
    *src++ = (u16)packed;

    /* --- Sample 2 --- */
    raw = *src;
    field1 = raw & mask;
    field2 = (raw & 0xFFFF) >> 5;
    field3 = (raw & 0xFFFF) >> 10;

    clamped1 = (field1 > threshold) ? ((field1 > 0) ? field1 : zero) : threshold;
    clamped2 = ((field2 + offsetA) > threshold) ? (((field2 + offsetA) > 0) ? (field2 + offsetA) : zero) : threshold;
    clamped3 = ((field3 + offsetB) > threshold) ? (((field3 + offsetB) > 0) ? (field3 + offsetB) : zero) : threshold;

    packed = (clamped3 << 10) | ((clamped2 + offsetC) << 5) | clamped1;
    *src++ = (u16)packed;

    /* --- Sample 3 --- */
    raw = *src;
    field1 = raw & mask;
    field2 = (raw & 0xFFFF) >> 5;
    field3 = (raw & 0xFFFF) >> 10;

    clamped1 = (field1 > threshold) ? ((field1 > 0) ? field1 : zero) : threshold;
    clamped2 = ((field2 + offsetA) > threshold) ? (((field2 + offsetA) > 0) ? (field2 + offsetA) : zero) : threshold;
    clamped3 = ((field3 + offsetB) > threshold) ? (((field3 + offsetB) > 0) ? (field3 + offsetB) : zero) : threshold;

    packed = (clamped3 << 10) | ((clamped2 + offsetC) << 5) | clamped1;
    *src++ = (u16)packed;
}
