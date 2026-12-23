#include "game/save.h"
typedef struct O { char pad[0x4C]; unsigned char done; } O;

extern char D_08A21108[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void func_089158C4(char *);
int GameFlow_Get(void);
void GameFlow_RequestNext(int);
void Movie_StartDemo(O *o)
{
    if (!o->done) {
        char buf[0x80];
        int v = g_GameState.f30;
        memset(buf, 0, sizeof(buf));
        sprintf(buf, D_08A21108, v);
        func_089158C4(buf);
        GameFlow_RequestNext(GameFlow_Get());
        o->done = 1;
    }
}
