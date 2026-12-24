#include "game/field_directory.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bust_tex_funcs.h"
#include "game/dungeon_icon_funcs.h"
#include "game/field_directory_funcs.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char D_08A1FE24[1], D_08A1FE34[1], D_08A1FE48[1], D_08A1FE4C[1], D_08A1FE54[1];

void BgField_ReleaseResources(int *path)
{
    FieldDirectory d;
    int i;
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(*path, &d) != 0 && d.nameCount > 0) {
        for (i = 0; i < d.nameCount; i++) {
            char *name = d.names[i];
            char *ext = Path_GetExt(name);
            int id;
            if (strcmp(ext, D_08A1FE48) == 0) {
                Actor_FindByName(D_08A1FE4C);
            } else if (strcmp(ext, D_08A1FE54) == 0 && strstr(name, D_08A1FE24) != 0) {
                id = BustTex_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Free(id);
            } else if (strcmp(ext, D_08A1FE54) == 0 && strstr(name, D_08A1FE34) != 0) {
                id = DungeonIcon_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Free(id);
            }
        }
    }
    FieldDirectory_Dtor(&d, 2);
}
}
