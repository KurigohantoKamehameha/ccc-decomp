#include "game/actor.h"

typedef struct D { char p[0xE]; short a; char q[0x68 - 0x10]; short b; } D;

extern int Chara_GetKind(Actor *);
int Chara_GetLuck(Actor *actor)
{
    int r = -1;
    if (actor->data) {
        int k = Chara_GetKind(actor);
        if (k < 2) {
            if (k > 0) r = ((D *)actor->data)->b;
        } else if (k < 3) {
            r = ((D *)actor->data)->a;
        }
    }
    return r;
}
