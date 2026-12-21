extern "C" {
#include "game/save.h"

struct Entry {
    char pad00[0x14];
    float offset;
};

struct Actor {
    char pad00[0x18];
    int side;
    unsigned int status;
    char pad20[0x214];
    float base;
    char pad238[0x6F8];
    Actor *fallback;
    Actor *partner;

    int Index()
    {
        int index = 0;
        switch (side) {
        case 0:
            index = g_GameState.f10;
            break;
        case 1:
            index = 1;
            break;
        }
        return index;
    }
};

float Actor_GetYaw(Actor *);
void *func_08961778(void);
Entry *func_088F5B60(void *, int);
void func_0880A468(Actor *, float, float);
float func_0882129C(Actor *, int, float);

inline float WithMode(Actor *actor, int mode, float value)
{
    return func_0882129C(actor, mode, value);
}

float func_0882129C(Actor *actor, int mode, float value)
{
    switch (mode) {
    case 0:
        break;
    case 1:
    case 3:
        value += Actor_GetYaw(actor->fallback);
        break;
    case 2:
        value += Actor_GetYaw(actor->partner);
        break;
    case 4:
        if (actor->status & 0x4000) {
            Entry *entry = func_088F5B60(func_08961778(), actor->Index());
            if (entry) value += entry->offset;
        } else {
            float result = WithMode(actor, 3, value);
            return result;
        }
        break;
    case 5:
        func_0880A468(actor, actor->base, value);
        actor->status &= ~0x10u;
        break;
    }
    return value;
}
}
