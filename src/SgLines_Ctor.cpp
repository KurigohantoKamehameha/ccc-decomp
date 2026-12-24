#include "game/sg_lines_funcs.h"

extern "C" char SgLine_Ctor[];
extern "C" int __vec_new(int, int, int, void *);
extern "C" int SgLines_Clear(int);

int SgLines_Ctor(int p0)
{
    __vec_new(p0, 0x16, 0x40, (&SgLine_Ctor));
    SgLines_Clear(p0);
    return p0;
}
