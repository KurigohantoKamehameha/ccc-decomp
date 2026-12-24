#include "game/actor.h"

struct X { int f0; int p; int f8; };
struct Q { int a; int f4; };
struct R { int a, b; struct Q *f8; };

struct X *CharaData_Find(int); void CharaId_FreeSoundBank(int); void MotionPak_Release(int);
void Chara_ReleaseMotion(struct Actor *actor)
{
    struct X *x;
    if (!actor) return;
    x = CharaData_Find(actor->id);
    if (x && (x->f8 & 0x200)) CharaId_FreeSoundBank(x->f0);
    {
        int *q = &((struct R *)actor->model)->f8->f4;
        MotionPak_Release(*q);
    }
    {
        int *q = &((struct R *)actor->model)->f8->f4;
        *q = 0;
    }
}
