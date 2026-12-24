#include "game/title_advice_funcs.h"

extern "C" int g_TitleAdvice;

int TitleAdvice_IsOpen(void)
{
    return g_TitleAdvice != 0;
}
