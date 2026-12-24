#include "game/actor.h"
#include "game/funcs.h"
inline void *operator new(unsigned n) { return Mem_New(n); }
inline void *operator new(unsigned, void *p) { return p; }
struct X { char d[400]; X(); };
extern "C" int CharaId_IsMaster(int); extern "C" int CharaId_IsNpc(int); extern "C" int CharaId_IsServantModel(int); extern "C" int Model_FindBone(void *, int); extern "C" void *Model_GetBoneMatrix(void *, int); extern "C" void *Heap3_NewTagged(int, int); extern "C" void LookPose_Set(X *, void *, void *, void *);
extern "C" void Actor_CreateLookPose(Actor *actor)
{
    if (CharaId_IsMaster(actor->id) || CharaId_IsNpc(actor->id) || CharaId_IsServantModel(actor->id)) {
        void *base = &actor->resource;
        void *a = Model_GetBoneMatrix(base, Model_FindBone(base, 4));
        void *b = Model_GetBoneMatrix(base, Model_FindBone(base, 2));
        void *c = Model_GetBoneMatrix(base, Model_FindBone(base, 3));
        if (a && b && c) {
            X *x;
            if (actor->async) {
                x = new (Heap3_NewTagged(400, 1)) X;
                actor->lookPose = x;
            } else {
                x = new X;
                actor->lookPose = x;
            }
            if (x) LookPose_Set(x, a, b, c);
        }
    }
}
