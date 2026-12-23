#include "game/field_directory.h"
#include "game/funcs.h"
extern char D_08A1FE24[1], D_08A1FE34[1];
FieldDirectory *FieldDirectory_Ctor(FieldDirectory *d);
int FieldDirectory_Find(int path, FieldDirectory *d);
void FieldDirectory_Dtor(FieldDirectory *d, int a);
char *func_088E1BEC(char *name);
char *strstr(const char *s, const char *t);
int func_08872770(char *name);
int func_08872A98(char *name);
void BgField_LoadTextures(int a, int path)
{
    FieldDirectory d;
    int i;
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(path, &d) != 0 && d.count > 0) {
        for (i = 0; i < d.count; i++) {
            char *name = d.names[i];
            char *ext = func_088E1BEC(name);
            int id;
            if (strstr(name, D_08A1FE24) != 0) {
                id = func_08872770(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            } else if (strstr(ext, D_08A1FE34) == 0) {
                id = func_08872A98(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            }
        }
    }
    FieldDirectory_Dtor(&d, 2);
}
