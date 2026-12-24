#include "game/funcs.h"
extern "C" void LayoutScript_ShowPartNamed(int, const char *, int);
extern "C" const char s_noiz[];

extern "C" void CommonUi_ShowNoise(unsigned char c)
{
    LayoutScript_ShowPartNamed(LayoutRes_Get(0x20, 1), s_noiz, c);
}
