#include "game/field_directory.h"

#include "game/save.h"
#include "game/bg_field_funcs.h"
#include "game/field_directory_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/bg_field_globals.h"

extern "C" {

void BgField_ReleaseSubMapPak(FieldMapPack *fieldMapPack)
{
    FieldDirectory d;
    char path[0x80];
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(g_GameState.area, &d) != 0 && d.nameCount > 0 && strlen(fieldMapPack->pak) != 0) {
        sprintf(path, D_08A1FE1C, fieldMapPack->pak);
        Pak_ReleaseByName((int)path);
        Pak_Release((int)path);
        memset(fieldMapPack->pak, 0, 0x40);
    }
    FieldDirectory_Dtor(&d, 2);
}
}
