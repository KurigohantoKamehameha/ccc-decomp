#include "game/text_funcs.h"

extern "C" int g_TextNumberVars[];

void Text_SetNumberVar(int i, int v)
{
    g_TextNumberVars[i] = v;
}
