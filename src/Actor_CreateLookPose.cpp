#include "game/actor_funcs.h"
#include "game/funcs.h"
#include "game/look_pose.h"

struct NewLookPose : LookPose {
    NewLookPose();
};

inline void *operator new(unsigned size)
{
    return Mem_New(size);
}

inline void *operator new(unsigned, void *place)
{
    return place;
}

extern "C" {
int CharaId_IsMaster(int);
int CharaId_IsNpc(int);
int CharaId_IsServantModel(int);
int Model_FindBone(Model *, int);
void *Model_GetBoneMatrix(Model *, int);
void *Heap3_NewTagged(int, int);
void LookPose_Set(LookPose *, void *, void *, void *);

void Actor_CreateLookPose(Actor *actor)
{
    if (CharaId_IsMaster(actor->id) || CharaId_IsNpc(actor->id) || CharaId_IsServantModel(actor->id)) {
        Model *model = &actor->model;
        void *first = Model_GetBoneMatrix(model, Model_FindBone(model, 4));
        void *second = Model_GetBoneMatrix(model, Model_FindBone(model, 2));
        void *third = Model_GetBoneMatrix(model, Model_FindBone(model, 3));
        if (first && second && third) {
            NewLookPose *pose;
            if (actor->async) {
                pose = new (Heap3_NewTagged(400, 1)) NewLookPose;
                actor->lookPose = pose;
            } else {
                pose = new NewLookPose;
                actor->lookPose = pose;
            }
            if (pose)
                LookPose_Set(pose, first, second, third);
        }
    }
}
}
