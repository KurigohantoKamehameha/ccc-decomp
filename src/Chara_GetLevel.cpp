#include "game/actor_params.h"
#include "game/actor.h"
#include "game/save.h"

extern "C" int Chara_GetKind(Actor *);
extern "C" int Save_GetDifficulty();

static inline int IsSavedServantKind(int kind)
{
    if (kind == 0x11 || kind == 0x12 || kind == 0x13 || kind == 0x14 || kind == 0x26) {
        return 1;
    }
    return 0;
}

extern "C" int Chara_GetLevel(Actor *actor)
{
    int id = 1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            id = ((ActorParams *)actor->data)->baseId;
            break;
        case 1: {
            if (IsSavedServantKind(actor->id)) {
                id = g_Save.servantLevel;
                break;
            }
            id = ((ActorParams *)actor->data)->alternateId;
            int setting = Save_GetDifficulty();
            if (setting > 0 && setting == 2) {
                id += 3;
            }
            break;
        }
        case 2: {
            id = ((ActorParams *)actor->data)->alternateId;
            int setting = Save_GetDifficulty();
            if (setting > 0 && setting == 2) {
                id += 3;
            }
            break;
        }
        }
    }
    return id;
}
