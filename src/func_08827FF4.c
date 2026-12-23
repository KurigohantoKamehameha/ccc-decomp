#include "game/actor.h"

typedef struct D { char p[0xE]; short a; char q[0x68 - 0x10]; short b; } D;

extern int Chara_GetKind(Actor *);
int func_08827FF4(Actor *o)
{
    int r = -1;
    if (o->data) {
        int k = Chara_GetKind(o);
        if (k < 2) {
            if (k > 0) r = ((D *)o->data)->b;
        } else if (k < 3) {
            r = ((D *)o->data)->a;
        }
    }
    return r;
}
