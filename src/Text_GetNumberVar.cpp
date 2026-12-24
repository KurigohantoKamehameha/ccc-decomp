#include "game/text_funcs.h"

extern "C" int g_TextNumberVars[];

int Text_GetNumberVar(int i)
{
    return g_TextNumberVars[i];
}
