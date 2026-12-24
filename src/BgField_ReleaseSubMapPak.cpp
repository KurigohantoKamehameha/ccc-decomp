#include "game/field_directory.h"
#include "game/funcs.h"
#include "game/protos.h"
FieldDirectory *FieldDirectory_Ctor(FieldDirectory *d);
int FieldDirectory_Find(int path, FieldDirectory *d);
void FieldDirectory_Dtor(FieldDirectory *d, int a);

#include "game/save.h"

extern "C" {
extern char D_08A1FE1C[1];
int strlen(const char *s);
int sprintf(char *buf, const char *fmt, ...);
void *memset(void *p, int c, unsigned int n);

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
