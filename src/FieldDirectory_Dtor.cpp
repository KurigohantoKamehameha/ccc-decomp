#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/mem_funcs.h"

void FieldDirectory_Dtor(FieldDirectory *fieldDirectory, int flag)
{
    if (fieldDirectory && (flag & 1))
        Mem_Free(fieldDirectory);
}
