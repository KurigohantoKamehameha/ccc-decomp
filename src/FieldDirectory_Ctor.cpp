#include "game/field_directory.h"
extern "C" void *memset(void *, int, unsigned);

extern "C" FieldDirectory *FieldDirectory_Ctor(FieldDirectory *dir)
{
    dir->fileCount = 0;
    dir->nameCount = 0;
    memset(dir->entries, 0, sizeof(dir->entries));
    memset(dir->names, 0, sizeof(dir->names));
    return dir;
}
