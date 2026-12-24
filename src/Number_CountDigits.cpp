#include "game/libc_funcs.h"
#include "game/number_funcs.h"

extern "C" char s_fmt_d_2[1];

void Number_CountDigits(int a)
{
    char buf[32];
    sprintf(buf, s_fmt_d_2, a);
}
