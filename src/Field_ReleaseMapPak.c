#include "game/save.h"
struct Info { char p[0x3804]; int n; char q[4]; };
struct O { char p[0x1C0]; char name[0x40]; };
int sprintf(char *, const char *, ...); void Pak_ReleaseByName(char *); void Pak_Release(char *); void FieldDirectory_Ctor(struct Info *); int FieldDirectory_Find(int, struct Info *); unsigned int strlen(const char *); void *memset(void *, int, unsigned int); void FieldDirectory_Dtor(struct Info *, int);
extern char D_08A1FE04[1], D_08A1FE1C[1];
void Field_ReleaseMapPak(struct O *o){ char buf[0x100]; struct Info info; char buf2[0x80]; sprintf(buf, D_08A1FE04, g_GameState.area); Pak_ReleaseByName(buf); Pak_Release(buf); FieldDirectory_Ctor(&info); if (FieldDirectory_Find(g_GameState.area, &info) && info.n > 0 && strlen(o->name)) { sprintf(buf2, D_08A1FE1C, o->name); Pak_ReleaseByName(buf2); Pak_Release(buf2); memset(o->name, 0, 0x40); } FieldDirectory_Dtor(&info, 2); }
