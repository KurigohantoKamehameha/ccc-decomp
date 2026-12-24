#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
extern void GameCamera_SetShotSide(GameCamera *, int);
extern void GameCamera_UpdateShot(GameCamera *);
void GameCamera_StartShot(GameCamera *s, int id)
{
    Battle *b;
    if (id >= 0 && id < 0x642) {
        unsigned int flags = s->flags;
        BattleCameraShot local;
        s->shotId = id;
        s->flags = flags | 0x20;
        s->shotFrame = 0;
        b = Battle_Get();
        if (b) {
            local = b->camera->shots[id];
            GameCamera_SetShotSide(s, local.side);
            GameCamera_UpdateShot(s);
        }
    }
}
