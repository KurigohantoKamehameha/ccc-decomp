#include "game/field_directory.h"
#include "game/funcs.h"
#include "game/protos.h"
FieldDirectory *func_0895CAFC(FieldDirectory *d);
int func_0895D8AC(int path, FieldDirectory *d);
void func_0895CB48(FieldDirectory *d, int a);

#include "game/save.h"
extern char D_08A1FE1C[1];
int strlen(const char *s);
int sprintf(char *buf, const char *fmt, ...);
void *memset(void *p, int c, unsigned int n);
void func_0895E200(FieldMapPack *o)
{
    FieldDirectory d;
    char path[0x80];
    func_0895CAFC(&d);
    if (func_0895D8AC(g_GameState.area, &d) != 0 && d.count > 0 && strlen(o->pak) != 0) {
        sprintf(path, D_08A1FE1C, o->pak);
        Pak_ReleaseByName(path);
        Pak_Release(path);
        memset(o->pak, 0, 0x40);
    }
    func_0895CB48(&d, 2);
}
