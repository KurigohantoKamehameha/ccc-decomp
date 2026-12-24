#include "game/save.h"

extern "C" {
typedef struct O {
    char pad[0x4C];
    unsigned char done;
} O;

extern char D_08A21108[1];
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void Movie_Play(char *);
int GameFlow_Get(void);
void GameFlow_RequestNext(int);

void Movie_StartDemo(void *o)
{
    if (!((O *)o)->done) {
        char buf[0x80];
        int v = g_GameState.demoId;
        memset(buf, 0, sizeof(buf));
        sprintf(buf, D_08A21108, v);
        Movie_Play(buf);
        GameFlow_RequestNext(GameFlow_Get());
        ((O *)o)->done = 1;
    }
}
}
