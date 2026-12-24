#include "game/actor.h"

extern "C" {
struct X {
    int id;
    int p;
    int flags;
};

struct Q {
    int a;
    int f4;
};

struct R {
    int a, b;
    struct Q *f8;
};

struct X *CharaData_Find(int);
void CharaId_FreeSoundBank(int);
void MotionPak_Release(int);

void Chara_ReleaseMotion(struct Actor *actor)
{
    struct X *x;
    if (!actor)
        return;
    x = CharaData_Find(actor->id);
    if (x && (x->flags & 0x200))
        CharaId_FreeSoundBank(x->id);
    {
        int *q = &((struct R *)actor->motionSet)->f8->f4;
        MotionPak_Release(*q);
    }
    {
        int *q = &((struct R *)actor->motionSet)->f8->f4;
        *q = 0;
    }
}
}
