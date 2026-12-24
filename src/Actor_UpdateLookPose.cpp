#include "game/actor_funcs.h"
#include "game/look_pose.h"
#include "game/motion_set.h"

struct Mat4Words {
    int words[16];
};

extern "C" {
void LookAt_UseBoneMatrix(ActorMotion *);
void LookAt_UseActorMatrix(ActorMotion *);
void LookPose_Update(void *, Mat4Words *, Mat4Words *, Mat4Words *, int, int);
}

inline int IsBlending(const Actor *actor)
{
    if (actor->model.blend != 1.0f)
        return 1;
    return 0;
}

inline Mat4Words GetHeadBone(const Actor *actor)
{
    return *(const Mat4Words *)&actor->motion.headBone;
}

inline Mat4Words GetBone2(const Actor *actor)
{
    return *(const Mat4Words *)&actor->motion.bone2;
}

inline Mat4Words GetBone3(const Actor *actor)
{
    return *(const Mat4Words *)&actor->motion.bone3;
}

void Actor_UpdateLookPose(Actor *actor, unsigned char force)
{
    int motionId = -1;
    if (actor->model.motion)
        motionId = ((int *)actor->model.motion)[1];
    int update = 0;
    if (force)
        update = 1;
    else {
        if (!IsBlending(actor))
            update = 1;
    }
    if (update) {
        if (actor->id >= 0x9E && actor->id < 0xD0) {
            if (motionId >= 0xA1 && motionId < 0xA4)
                LookAt_UseBoneMatrix(&actor->motion);
            else
                LookAt_UseActorMatrix(&actor->motion);
        } else
            LookAt_UseActorMatrix(&actor->motion);
        if (actor->lookPose) {
            Mat4Words head, bone2, bone3;
            head = GetHeadBone(actor);
            bone2 = GetBone2(actor);
            LookPose_Update(actor->lookPose, &head, &bone2, &(bone3 = GetBone3(actor)), motionId, force);
        }
    }
}
