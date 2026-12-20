typedef struct Dir { char pad0[0x1804]; char names[64][0x80]; int n; int f3808; } Dir;
typedef struct Obj { char pad0[0x1C0]; char pak[0x40]; } Obj;
void func_0895CAFC(Dir *d);
int func_0895D8AC(int path, Dir *d);
void func_0895CB48(Dir *d, int a);

#include "game/save.h"
extern char D_08A1FE1C[1];
int strlen(const char *s);
int sprintf(char *buf, const char *fmt, ...);
void Pak_ReleaseByName(char *path);
void Pak_Release(char *path);
void *memset(void *p, int c, unsigned int n);
void func_0895E200(Obj *o)
{
    Dir d;
    char path[0x80];
    func_0895CAFC(&d);
    if (func_0895D8AC(g_GameState.area, &d) != 0 && d.n > 0 && strlen(o->pak) != 0) {
        sprintf(path, D_08A1FE1C, o->pak);
        Pak_ReleaseByName(path);
        Pak_Release(path);
        memset(o->pak, 0, 0x40);
    }
    func_0895CB48(&d, 2);
}
