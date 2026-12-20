#include "game/funcs.h"
typedef struct Ev { int busy; char pad4[0x1C0 - 4]; void *res; } Ev;
extern char D_089BD79C[1];
int sprintf(char *buf, const char *fmt, ...);
int func_088D7638(void *res, int id);
void Event_RequestPak(void *res, char *name, int id, int a, int b);
void func_088D8024(Ev *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        sprintf(name, D_089BD79C, kind, Var_Get(0xD));
        if (kind == 6)
            id = Var_Get(0xD) + 0x55;
        else if (kind == 7)
            id = Var_Get(0xD) + 0x59;
        else if (kind == 8)
            id = Var_Get(0xD) + 0x5D;
        if (func_088D7638(e->res, id) == 0) {
            Event_RequestPak(e->res, name, id, 0, 0);
            e->busy = 1;
        }
    }
}
