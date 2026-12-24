#include "game/field_directory.h"
#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
FieldDirectory *FieldDirectory_Ctor(FieldDirectory *d);
int FieldDirectory_Find(int path, FieldDirectory *d);
void FieldDirectory_Dtor(FieldDirectory *d, int a);

void Field_MakeSubMapPakName(FieldMapPack *o, int path, char *out, int a, int b);
void *memset(void *p, int c, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);

void BgField_RequestSubMapPak(FieldMapPack *fieldMapPack, int path, int a, int b)
{
    FieldDirectory d;
    char name[0x80];
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(path, &d) != 0 && d.nameCount > 0) {
        Field_MakeSubMapPakName(fieldMapPack, path, name, a, b);
        Path_StripExt(name, name);
        Pak_Request(name, 0, -1, 0, 0);
        memset(fieldMapPack->pak, 0, 0x40);
        memcpy(fieldMapPack->pak, name, 0x40);
    }
    FieldDirectory_Dtor(&d, 2);
}
}
