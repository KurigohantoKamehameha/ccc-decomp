#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle.h"
#include "game/battle_camera.h"
typedef struct { char pad[0x48]; unsigned int flags; char gap4C[0x3A8]; int id; char gap3F8[0x18]; int frame; } EventCamera;

extern void GameCamera_SetShotSide(EventCamera *, int);
extern void GameCamera_UpdateShot(EventCamera *);
void GameCamera_StartShot(EventCamera *s, int id)
{
    Battle *b;
    if (id >= 0 && id < 0x642) {
        unsigned int flags = s->flags;
        BattleCameraShot local;
        s->id = id;
        s->flags = flags | 0x20;
        s->frame = 0;
        b = Battle_Get();
        if (b) {
            local = b->camera->shots[id];
            GameCamera_SetShotSide(s, local.side);
            GameCamera_UpdateShot(s);
        }
    }
}
