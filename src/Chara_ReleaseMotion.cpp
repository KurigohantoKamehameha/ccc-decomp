#include "game/actor.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/motion_pak_funcs.h"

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

void Chara_ReleaseMotion(Actor *actor)
{
    struct X *x;
    if (!actor)
        return;
    x = (X *)CharaData_Find(actor->id);
    if (x && (x->flags & 0x200))
        CharaId_FreeSoundBank(x->id);
    {
        int *q = &((struct R *)actor->motionSet)->f8->f4;
        MotionPak_Release((MotionPak *)*q);
    }
    {
        int *q = &((struct R *)actor->motionSet)->f8->f4;
        *q = 0;
    }
}
}
