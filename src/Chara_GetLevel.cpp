#include "game/actor_params.h"
#include "game/actor.h"
#include "game/save.h"
#include "game/chara_funcs.h"
#include "game/save_funcs.h"
#include "game/chara_ids.h"

static inline int IsSavedServantKind(int kind)
{
    if (kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH || kind == CHARA_ELIZABETH_PARTNER) {
        return 1;
    }
    return 0;
}

int Chara_GetLevel(Actor *actor)
{
    int id = 1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            id = ((MasterParam *)actor->data)->level;
            break;
        case 1: {
            if (IsSavedServantKind(actor->id)) {
                id = g_Save.servantLevel;
                break;
            }
            id = ((ServantParam *)actor->data)->level;
            int setting = Save_GetDifficulty();
            if (setting > 0 && setting == 2) {
                id += 3;
            }
            break;
        }
        case 2: {
            id = ((EnemyParam *)actor->data)->level;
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
