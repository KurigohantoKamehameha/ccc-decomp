#include "game/save.h"
typedef struct Ev { int busy; char pad4[0x1C0 - 4]; void *res; } Ev;
extern char D_089BD774[1], D_089BD788[1];
int sprintf(char *buf, const char *fmt, ...);
int func_088D7638(void *res, int id);
void Event_RequestPak(void *res, char *name, int id, int a, int b);
void Event_FormatPakName(Ev *e, int kind)
{
    int id = -1;
    int k = kind;
    if (k >= 6 && k < 9) {
        char name[0x80];
        if (g_Save.f8 == 0) {
            sprintf(name, D_089BD774, kind, g_Save.fC);
            if (kind == 6)
                id = g_Save.fC + 1;
            else if (kind == 7)
                id = g_Save.fC + 5;
            else if (kind == 8)
                id = g_Save.fC + 9;
        } else {
            sprintf(name, D_089BD788, kind, g_Save.fC);
            if (kind == 6)
                id = g_Save.fC + 0xD;
            else if (kind == 7)
                id = g_Save.fC + 0x11;
            else if (kind == 8)
                id = g_Save.fC + 0x15;
        }
        if (func_088D7638(e->res, id) == 0) {
            Event_RequestPak(e->res, name, id, 0, 0);
            e->busy = 1;
        }
    }
}
