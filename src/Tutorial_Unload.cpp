#include "game/obj_file_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tutorial_funcs.h"

void Tutorial_Unload(Tutorial *tutorial)
{
    TexBank_Free(0x13A);
    ObjFile_ReleaseByFlags(0x400, 0);
}
