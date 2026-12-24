#include "game/choice_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern int g_Choice;

void Choice_SetItem(int param_1, char *param_2, unsigned char param_3)
{
    if (g_Choice != 0) {
        strcpy((char *)(g_Choice + param_1 * 0x40 + 0xc0), param_2);
        *(unsigned char *)(g_Choice + param_1 + 0x280) = param_3;
    }
    return;
}
}
