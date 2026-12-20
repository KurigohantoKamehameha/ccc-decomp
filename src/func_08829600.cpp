#include "game/actor_params.h"
#include "game/actor.h"
#include "game/save.h"

extern "C" int Chara_GetKind(Actor *);
extern "C" int func_088071B8();

static inline int IsSavedServantKind(int kind)
{
    if (kind == 0x11 || kind == 0x12 || kind == 0x13 || kind == 0x14 || kind == 0x26) {
        return 1;
    }
    return 0;
}

extern "C" int func_08829600(Actor *actor)
{
    int id = 1;
    if (actor->data) {
        switch (Chara_GetKind(actor)) {
        case 0:
            id = ((ActorParams *)actor->data)->baseId;
            break;
        case 1: {
            if (IsSavedServantKind(actor->f14)) {
                id = g_Save.servant;
                break;
            }
            id = ((ActorParams *)actor->data)->alternateId;
            int setting = func_088071B8();
            if (setting > 0 && setting == 2) {
                id += 3;
            }
            break;
        }
        case 2: {
            id = ((ActorParams *)actor->data)->alternateId;
            int setting = func_088071B8();
            if (setting > 0 && setting == 2) {
                id += 3;
            }
            break;
        }
        }
    }
    return id;
}
