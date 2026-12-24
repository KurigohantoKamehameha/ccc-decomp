#include "game/actor.h"

extern "C" {
typedef struct Param
{
    char pad[0x12];
    short smallMax, small;
    char gap[0x36];
    int max;
    int gap50, current;
} Param;

extern int Chara_GetKind(Actor *);

float Chara_GetMpPercent(Actor *actor)
{
    float result = 0;
    if (actor->data)
        switch (Chara_GetKind(actor)) {
        case 0: {
            Param *p = (Param *)actor->data;
            int max = p->smallMax;
            if (max)
                result = ((float)p->small / (float)max) * 100.0f;
            break;
        }
        case 1: {
            Param *p = (Param *)actor->data;
            int max = p->max;
            if (max)
                result = ((float)p->current / (float)max) * 100.0f;
            break;
        }
        case 2: {
            Param *p = (Param *)actor->data;
            int max = p->max;
            if (max)
                result = ((float)p->current / (float)max) * 100.0f;
            break;
        }
        }
    return result;
}
}
