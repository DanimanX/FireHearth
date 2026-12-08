/* ROM 0x06056146 */
// @func 0x06056146 NON_MATCHING
#include "sh2.h"

/* Not coherent code: this is a switch-dispatch fragment, not a function. Its
 * `bra 0x06056264` targets the middle of FUN_06056158 (a shared epilogue),
 * not a function entry, and it arrives with r8 = 0x000007FF supplied by the
 * surrounding dispatcher's literal. No C body is invented; the definition
 * below only exists so the symbol is present for the coverage tooling. */
void FUN_06056146(void)
{
}
