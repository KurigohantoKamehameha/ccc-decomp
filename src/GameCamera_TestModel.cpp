#include "game/vec.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/model_funcs.h"

extern "C" {
int GameCamera_TestModel(char *s, void *actor)
{
    Vec4 pos;
    Mat4 mat;
    float scale;
    void *dst = s + 0x50;
    Model_GetBoundSphere((Model *)actor, (Vec3 *)&pos, &scale);
    scale *= 0.1f;
    pos.x *= 0.1f;
    pos.y *= 0.1f;
    pos.z *= 0.1f;
    Model_GetBoneWorldMatrix((Model *)actor, 0, &mat);
    pos.x += mat.m[12];
    pos.y += mat.m[13];
    pos.z += mat.m[14];
    return Camera_TestSphere((Camera *)dst, &pos, scale);
}
}
