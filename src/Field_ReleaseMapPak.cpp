#include "game/save.h"
#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/bg_field_globals.h"

extern "C" {
struct O {
    char p[0x1C0];
    char name[0x40];
};

extern char D_08A1FE04[1];

void Field_ReleaseMapPak(void *oArg)
{
    O *o = (O *)oArg;
    char buf[0x100];
    struct FieldDirectory info;
    char buf2[0x80];
    sprintf(buf, D_08A1FE04, g_GameState.area);
    Pak_ReleaseByName((int)buf);
    Pak_Release((int)buf);
    FieldDirectory_Ctor(&info);
    if (FieldDirectory_Find(g_GameState.area, &info) && info.nameCount > 0 && strlen(o->name)) {
        sprintf(buf2, D_08A1FE1C, o->name);
        Pak_ReleaseByName((int)buf2);
        Pak_Release((int)buf2);
        memset(o->name, 0, 0x40);
    }
    FieldDirectory_Dtor(&info, 2);
}
}
