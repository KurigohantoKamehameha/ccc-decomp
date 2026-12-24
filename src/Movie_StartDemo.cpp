#include "game/save.h"
#include "game/game_flow_funcs.h"
#include "game/libc_funcs.h"
#include "game/movie_funcs.h"

extern "C" {
typedef struct O {
    char pad[0x4C];
    unsigned char done;
} O;

extern char D_08A21108[1];

void Movie_StartDemo(void *o)
{
    if (!((O *)o)->done) {
        char buf[0x80];
        int v = g_GameState.demoId;
        memset(buf, 0, sizeof(buf));
        sprintf(buf, D_08A21108, v);
        Movie_Play((int)buf);
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        ((O *)o)->done = 1;
    }
}
}
