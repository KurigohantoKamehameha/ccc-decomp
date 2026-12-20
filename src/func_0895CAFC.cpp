#include "game/field_directory.h"
extern "C" void *memset(void *, int, unsigned);

extern "C" FieldDirectory *func_0895CAFC(FieldDirectory *dir)
{
    dir->f0 = 0;
    dir->count = 0;
    memset(dir->entries, 0, sizeof(dir->entries));
    memset(dir->names, 0, sizeof(dir->names));
    return dir;
}
