#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/libc_funcs.h"

FieldDirectory *FieldDirectory_Ctor(FieldDirectory *dir)
{
    dir->fileCount = 0;
    dir->nameCount = 0;
    memset(dir->entries, 0, sizeof(dir->entries));
    memset(dir->names, 0, sizeof(dir->names));
    return dir;
}
