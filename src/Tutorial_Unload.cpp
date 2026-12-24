#include "game/funcs.h"
extern "C" int ObjFile_ReleaseByFlags(int, int);

extern "C" int Tutorial_Unload(void)
{
    TexBank_Free(0x13A);
    int result = ObjFile_ReleaseByFlags(0x400, 0);
    return result;
}
