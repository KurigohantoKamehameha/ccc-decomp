#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"

extern "C" {
extern void GameCamera_SetShotSide(GameCamera *, int);
extern void GameCamera_UpdateShot(GameCamera *);

void GameCamera_StartShot(GameCamera *camera, int id)
{
    Battle *b;
    if (id >= 0 && id < 0x642) {
        unsigned int flags = camera->flags;
        BattleCameraShot local;
        camera->shotId = id;
        camera->flags = flags | 0x20;
        camera->shotFrame = 0;
        b = Battle_Get();
        if (b) {
            local = b->camera->shots[id];
            GameCamera_SetShotSide(camera, local.side);
            GameCamera_UpdateShot(camera);
        }
    }
}
}
