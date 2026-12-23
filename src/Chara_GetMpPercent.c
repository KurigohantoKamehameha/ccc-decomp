#include "game/actor.h"
typedef struct {
    char pad[0x12];
    short smallMax, small;
    char gap[0x36];
    int max;
    int gap50, current;
} Param;

extern int Chara_GetKind(Actor *);
float Chara_GetMpPercent(Actor *s)
{
    float result = 0;
    if (s->data)
        switch (Chara_GetKind(s)) {
        case 0: {
            Param *p = s->data;
            int max = p->smallMax;
            if (max)
                result = ((float)p->small / (float)max) * 100.0f;
            break;
        }
        case 1: {
            Param *p = s->data;
            int max = p->max;
            if (max)
                result = ((float)p->current / (float)max) * 100.0f;
            break;
        }
        case 2: {
            Param *p = s->data;
            int max = p->max;
            if (max)
                result = ((float)p->current / (float)max) * 100.0f;
            break;
        }
        }
    return result;
}
