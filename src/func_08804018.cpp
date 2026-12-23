#include "game/funcs.h"
extern "C" void LayoutScript_ShowPartNamed(int, const char *, int);
extern "C" const char D_089A76A0[];

extern "C" void func_08804018(unsigned char c)
{
    LayoutScript_ShowPartNamed(LayoutRes_Get(0x20, 1), D_089A76A0, c);
}
