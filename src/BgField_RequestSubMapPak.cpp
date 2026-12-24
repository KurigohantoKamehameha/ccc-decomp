#include "game/field_directory.h"
#include "game/bg_field_funcs.h"
#include "game/field_directory_funcs.h"
#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"

extern "C" {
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
