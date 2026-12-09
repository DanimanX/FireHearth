/* ROM 0x060BB9F2 */
// @func 0x060BB9F2 DECOMPILED
#include "sh2.h"

extern void FUN_060bcc2a(void);

/* Dispatches on a command type and stores a result code into the output pointer. */
void FUN_060bb9f2(u32 command_type, u32 *result_ptr)
{
    switch (command_type)
    {
        case 0:
            FUN_060bcc2a();
            if (0)
            {
                *result_ptr = 3;
            }
            else
            {
                *result_ptr = 1;
            }
            break;
        case 1:
            *result_ptr = 1;
            break;
        case 2:
            *result_ptr = 0;
            break;
        case 3:
            *result_ptr = 5;
            break;
        case 4:
            *result_ptr = 6;
            break;
        case 6:
            *result_ptr = 9;
            break;
        default:
            *result_ptr = 8;
            break;
    }
}
