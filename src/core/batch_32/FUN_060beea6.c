/* ROM 0x060BEEA6 */
// @func 0x060BEEA6 DECOMPILED
#include "sh2.h"

/*
 * Processes a compressed vertex strip.
 *
 * vertexBuffer  - destination buffer for expanded vertex data
 * vertexStride  - byte stride between consecutive vertices in vertexBuffer
 * paletteBase   - base of the palette / attribute lookup table
 * commandStream - compressed command stream
 * vertexCount   - number of vertices in the strip
 * paletteCount  - number of palette entries (pre-shifted by 2)
 *
 * The command stream encodes per-vertex commands in 4-byte groups.
 * Each command byte is consumed from the stream; its value selects
 * a 16-byte block from the palette table that is replicated into
 * four output vertex slots.
 */
void FUN_060beea6(u32 *vertexBuffer, s32 vertexStride, u32 *paletteBase,
                  u8 *commandStream, s32 vertexCount, s32 paletteCount)
{
    u8 *cmdPtr;
    u32 *outA;
    u32 *outB;
    u32 *outC;
    u32 *outD;
    s32 remainingVertices;
    s32 paletteShifted;
    s32 loopCount;
    s32 commandByte;
    s32 paletteIndex;
    u32 *paletteEntry;
    u32 replicatedValue;
    u32 savedValue;
    s32 i;

    cmdPtr = commandStream;
    outA = vertexBuffer;
    outB = vertexBuffer + vertexStride;
    outC = outB + vertexStride;
    outD = outC + vertexStride;
    remainingVertices = vertexCount;
    paletteShifted = paletteCount << 2;
    loopCount = 0;

    goto outer_loop_entry;

    for (;;) {
        commandByte = 0;

        if (remainingVertices == 0) {
            goto advance_output;
        }

        if (loopCount == 0) {
            commandByte = *cmdPtr;
            cmdPtr++;
            commandByte = (s32)(u8)commandByte;
            commandByte <<= 8;
            commandByte |= (s32)(u8)*cmdPtr;
            cmdPtr++;
            commandByte <<= 8;
            commandByte |= (s32)(u8)*cmdPtr;
            cmdPtr++;
            commandByte <<= 8;
            commandByte |= (s32)(u8)*cmdPtr;
            cmdPtr++;
            loopCount = 32;
        }

        if (commandByte < 0) {
            commandByte <<= 1;
            loopCount--;
            if (loopCount >= 0) {
                commandByte = *cmdPtr;
                cmdPtr++;
                commandByte = (s32)(u8)commandByte;
                commandByte <<= 8;
                commandByte |= (s32)(u8)*cmdPtr;
                cmdPtr++;
                commandByte <<= 8;
                commandByte |= (s32)(u8)*cmdPtr;
                cmdPtr++;
                commandByte <<= 8;
                commandByte |= (s32)(u8)*cmdPtr;
                cmdPtr++;
                loopCount = 32;
            }
            if (commandByte >= 0) {
                goto process_vertex;
            }
        }

        /* commandByte >= 0: read palette index and replicate 4 words */
        paletteIndex = (s32)(u8)*cmdPtr;
        cmdPtr++;
        paletteIndex <<= 2;
        paletteEntry = (u32 *)((u8 *)paletteBase + paletteIndex);
        paletteEntry = (u32 *)*paletteEntry;

        replicatedValue = paletteEntry[0];
        *outA++ = replicatedValue;
        replicatedValue = paletteEntry[1];
        *outB++ = replicatedValue;
        replicatedValue = paletteEntry[2];
        *outC++ = replicatedValue;
        replicatedValue = paletteEntry[3];
        *outD++ = replicatedValue;

        paletteIndex = (s32)(u8)*cmdPtr;
        cmdPtr++;
        paletteIndex <<= 2;
        paletteEntry = (u32 *)((u8 *)paletteBase + paletteIndex);
        outB += 1;

        replicatedValue = paletteEntry[0];
        *outA++ = replicatedValue;
        replicatedValue = paletteEntry[1];
        *outB++ = replicatedValue;
        replicatedValue = paletteEntry[2];
        *outC++ = replicatedValue;
        replicatedValue = paletteEntry[3];
        *outD++ = replicatedValue;

        paletteIndex = (s32)(u8)*cmdPtr;
        cmdPtr++;
        paletteIndex <<= 2;
        paletteEntry = (u32 *)((u8 *)paletteBase + paletteIndex);
        outC += 1;

        replicatedValue = paletteEntry[0];
        *outA++ = replicatedValue;
        replicatedValue = paletteEntry[1];
        *outB++ = replicatedValue;
        replicatedValue = paletteEntry[2];
        *outC++ = replicatedValue;
        replicatedValue = paletteEntry[3];
        *outD++ = replicatedValue;

        outD += 1;
        goto loop_back;

    process_vertex:
        /* commandByte >= 0: read palette index and replicate with stride */
        paletteIndex = (s32)(u8)*cmdPtr;
        cmdPtr++;
        paletteIndex <<= 2;
        paletteEntry = (u32 *)((u8 *)paletteBase + paletteIndex);

        savedValue = *outB;
        outB += 1;
        *outB = savedValue;

        replicatedValue = paletteEntry[0];
        *outA++ = replicatedValue;
        replicatedValue = replicatedValue;
        outA += 1;
        *outA = replicatedValue;

        savedValue = *outB;
        outB += 1;
        *outB = savedValue;

        replicatedValue = paletteEntry[1];
        *outA++ = replicatedValue;
        replicatedValue = replicatedValue;
        *outA = replicatedValue;

        savedValue = *outB;
        outB += 1;
        *outB = savedValue;

        replicatedValue = paletteEntry[2];
        *outC++ = replicatedValue;
        replicatedValue = replicatedValue;
        outC += 1;
        *outC = replicatedValue;

        savedValue = *outB;
        outB += 1;
        *outB = savedValue;

        replicatedValue = paletteEntry[3];
        *outC++ = replicatedValue;
        replicatedValue = replicatedValue;
        *outC = replicatedValue;

        savedValue = *outB;
        outB += 1;
        *outB = savedValue;

        replicatedValue = paletteEntry[3];
        *outD++ = replicatedValue;
        replicatedValue = replicatedValue;
        *outD = replicatedValue;

        savedValue = *outB;
        outB += 1;
        *outB = savedValue;

        outD += 1;
        goto loop_back;

    advance_output:
        outA += 16;
        outB += 16;
        outC += 16;
        outD += 16;

    loop_back:
        commandByte <<= 1;
        loopCount--;
        i = remainingVertices - 1;
        remainingVertices = i;
        if (i < 0) {
            goto advance_output;
        }
        goto inner_loop;
    }

    goto function_return;

outer_loop_entry:
    for (;;) {
        if (remainingVertices <= 0) {
            goto function_return;
        }

        outA += (s32)loopCount;
        outB += (s32)loopCount;
        outC += (s32)loopCount;
        outD += (s32)loopCount;
        remainingVertices--;

        goto inner_loop;
    }

inner_loop:
    goto inner_loop;

function_return:
    return;
}
