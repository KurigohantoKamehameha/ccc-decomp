#include "game/funcs.h"
struct Tutorial;
extern "C" int ObjFile_ReleaseByFlags(int, int);

extern "C" void Tutorial_Unload(Tutorial *tutorial)
{
    TexBank_Free(0x13A);
    ObjFile_ReleaseByFlags(0x400, 0);
}
