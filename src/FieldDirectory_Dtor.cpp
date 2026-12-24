#include "game/field_directory.h"
#include "game/funcs.h"

extern "C" void FieldDirectory_Dtor(FieldDirectory *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
