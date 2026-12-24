#include "game/field_directory.h"
#include "game/funcs.h"

extern "C" void FieldDirectory_Dtor(FieldDirectory *fieldDirectory, int flag)
{
    if (fieldDirectory && (flag & 1))
        Mem_Free(fieldDirectory);
}
