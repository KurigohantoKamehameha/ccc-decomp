#include "game/field_directory.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_funcs.h"

extern "C" {
FieldDirectory *FieldDirectory_Ctor(FieldDirectory *d);
int FieldDirectory_Find(int path, FieldDirectory *d);
void FieldDirectory_Dtor(FieldDirectory *d, int a);

extern char D_08A1FE24[1], D_08A1FE34[1], D_08A1FE48[1], D_08A1FE4C[1], D_08A1FE54[1];
char *Path_GetExt(char *name);
char *strstr(const char *s, const char *t);
int strcmp(const char *a, const char *b);
int BustTex_FindIdByPath(char *name);
int DungeonIcon_FindIdByPath(char *name);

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
