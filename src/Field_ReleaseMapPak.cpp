#include "game/save.h"
#include "game/field_directory.h"

extern "C" {
struct O {
    char p[0x1C0];
    char name[0x40];
};

int sprintf(char *, const char *, ...);
void Pak_ReleaseByName(char *);
void Pak_Release(char *);
void FieldDirectory_Ctor(struct FieldDirectory *);
int FieldDirectory_Find(int, struct FieldDirectory *);
unsigned int strlen(const char *);
void *memset(void *, int, unsigned int);
void FieldDirectory_Dtor(struct FieldDirectory *, int);
extern char D_08A1FE04[1], D_08A1FE1C[1];

void Field_ReleaseMapPak(void *oArg)
{
    O *o = (O *)oArg;
    char buf[0x100];
    struct FieldDirectory info;
    char buf2[0x80];
    sprintf(buf, D_08A1FE04, g_GameState.area);
    Pak_ReleaseByName(buf);
    Pak_Release(buf);
    FieldDirectory_Ctor(&info);
    if (FieldDirectory_Find(g_GameState.area, &info) && info.nameCount > 0 && strlen(o->name)) {
        sprintf(buf2, D_08A1FE1C, o->name);
        Pak_ReleaseByName(buf2);
        Pak_Release(buf2);
        memset(o->name, 0, 0x40);
    }
    FieldDirectory_Dtor(&info, 2);
}
}
