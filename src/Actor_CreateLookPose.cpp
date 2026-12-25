#include "game/actor_funcs.h"
#include "game/look_pose.h"
#include "game/chara_id_funcs.h"
#include "game/heap3_funcs.h"
#include "game/look_pose_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"

struct NewLookPose : LookPose {
    NewLookPose();
};

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

extern "C" {
void *Model_GetBoneMatrix(Model *, int);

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
                LookPose_Set(pose, (int)first, (int)second, (int)third);
        }
    }
}
}
