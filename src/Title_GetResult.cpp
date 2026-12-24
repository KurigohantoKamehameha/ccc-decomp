#include "game/title_funcs.h"

extern "C" int g_TitleResult;

int Title_GetResult(void)
{
    return g_TitleResult;
}
