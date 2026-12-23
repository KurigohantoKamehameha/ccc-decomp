#include "game/layout_funcs.h"

extern "C" void func_088B6E48(Layout *l, const char *name, unsigned char show)
{
    func_088B6DB4(l, Layout_FindPart(l, name), show);
}
