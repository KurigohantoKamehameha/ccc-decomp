#include "game/libc_funcs.h"
#include "game/text_funcs.h"

extern "C" {
#define false 0
extern char s_RUBS[1];

unsigned char Text_HasRuby(char *param_1)
{
    char *pcVar1;

    if (param_1 == (char *)0x0) {
        return false;
    }
    pcVar1 = (char *)strstr(param_1, s_RUBS);
    return pcVar1 != (char *)0x0;
}
}
