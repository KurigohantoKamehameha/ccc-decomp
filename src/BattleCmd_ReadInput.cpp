#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
typedef struct State
{
    char pad[0x7CD];
    unsigned char active;
    char gap7CE[0xA];
    float time;
} State;

extern unsigned char BattleCmd_IsPressed(int);
extern void *g_Sound;

int BattleCmd_ReadInput(int *out, State *s)
{
    int done = 0;
    if (BattleCmd_IsPressed(1)) {
        done = 1;
        *out = done;
        s->active = 0;
        s->time = 0.0f;
    } else if (BattleCmd_IsPressed(2)) {
        *out = 2;
        s->active = 0;
        s->time = 0.0f;
        done = 1;
    } else if (BattleCmd_IsPressed(3)) {
        *out = 3;
        s->active = 0;
        s->time = 0.0f;
        done = 1;
    }
    if (done) {
        void *sound = g_Sound;
        int priority = 1;
        Sound_PlaySeIndex(sound, 2, priority, 0, 127, 64);
    }
    return done;
}
}
