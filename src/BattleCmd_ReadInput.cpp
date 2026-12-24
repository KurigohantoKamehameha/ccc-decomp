#include "game/battle_cmd_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
typedef struct BattleCmdView
{
    char pad[0x7CD];
    unsigned char active;
    char gap7CE[0xA];
    float time;
} BattleCmdView;

int BattleCmd_ReadInput(int *out, BattleCmdView *s)
{
    int done = 0;
    if (BattleCmd_IsPressed(1)) {
        done = 1;
        *out = done;
        ((BattleCmdView *)s)->active = 0;
        ((BattleCmdView *)s)->time = 0.0f;
    } else if (BattleCmd_IsPressed(2)) {
        *out = 2;
        ((BattleCmdView *)s)->active = 0;
        ((BattleCmdView *)s)->time = 0.0f;
        done = 1;
    } else if (BattleCmd_IsPressed(3)) {
        *out = 3;
        ((BattleCmdView *)s)->active = 0;
        ((BattleCmdView *)s)->time = 0.0f;
        done = 1;
    }
    if (done) {
        void *sound = g_Sound;
        int priority = 1;
        Sound_PlaySeIndex((Sound *)sound, 2, priority, 0, 127, 64);
    }
    return done;
}
}
