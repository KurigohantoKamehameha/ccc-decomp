#include "game/save.h"

struct ActorData {
    short field0;
    short baseId;
    short alternateId;
};

struct ActorWithCharacter;
extern "C" int func_08826A4C(ActorWithCharacter *);
extern "C" int func_088071B8();

struct ActorWithCharacter {
    char pad00[0x14];
    int characterId;
    char pad18[0x1B8C - 0x18];
    ActorData *data;
};

static inline int IsSavedServantKind(int kind)
{
    if (kind == 0x11 || kind == 0x12 || kind == 0x13 || kind == 0x14 || kind == 0x26) {
        return 1;
    }
    return 0;
}

extern "C" int func_08829600(ActorWithCharacter *actor)
{
    int id = 1;
    if (actor->data) {
        switch (func_08826A4C(actor)) {
        case 0:
            id = actor->data->baseId;
            break;
        case 1: {
            if (IsSavedServantKind(actor->characterId)) {
                id = g_Save.servant;
                break;
            }
            id = actor->data->alternateId;
            int setting = func_088071B8();
            if (setting > 0 && setting == 2) {
                id += 3;
            }
            break;
        }
        case 2: {
            id = actor->data->alternateId;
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
