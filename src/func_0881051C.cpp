#include "game/actor_motion.h"
#include "game/protos.h"

extern "C" char D_08A2C4B0[1];
extern "C" MotionAxis *func_0880F9D8(MotionAxis *);
extern "C" void *func_0881037C(void *);
extern "C" void *MotionKeys_Ctor(void *);

static inline void ClearXYZ(Vec4 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

extern "C" ActorMotion *func_0881051C(ActorMotion *motion)
{

    motion->vtable = D_08A2C4B0;
    motion->f4 = 0;
    motion->f8 = 0;
    func_0880F9D8(&motion->x);
    func_0880F9D8(&motion->y);
    func_0880F9D8(&motion->z);
    Mat4 *a = &motion->fD0;
    ClearXYZ(&motion->fA0);
    ClearXYZ(&motion->fB0);
    ClearXYZ(&motion->fC0);
    ClearXYZ(&motion->offset);
    ClearXYZ(&motion->position);
    ClearXYZ(&motion->rotation);
    ClearXYZ(&motion->f200);
    Mat4 *b = &motion->f110;
    Mat4 *c = &motion->f150;
    Mat4 *d = &motion->f190;
    ClearXYZ(&motion->target);
    motion->state = -1;
    motion->f224 = -1;
    motion->mode = -1;
    motion->f22C = 0;
    motion->f230 = 9.0f;
    motion->f234 = 9.0f;
    motion->f238 = 0;
    motion->f23C = 0;
    motion->f23D = 1;
    motion->f23E = 0;
    motion->f23F = 0;
    motion->f240 = 0;
    motion->active = 0;
    motion->f242 = 0;
    Vfpu_Mat4Identity(a);
    Vfpu_Mat4Identity(b);
    Vfpu_Mat4Identity(c);
    Vfpu_Mat4Identity(d);
    motion->f250 = 0.0f;
    motion->f254 = 0.0f;
    motion->f258 = 0.0f;
    motion->f25C = 0.0f;
    motion->f260 = 0.0f;
    func_0881037C(motion->f264);
    motion->f27C = -1;
    motion->f280 = 0;
    MotionKeys_Ctor(motion->f284);
    return motion;
}
