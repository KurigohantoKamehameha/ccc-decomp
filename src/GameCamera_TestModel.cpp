#include "game/vec.h"

extern "C" {
extern void Model_GetBoundSphere(void *, Vec4 *, float *);
extern void Model_GetBoneWorldMatrix(void *, void *, Mat4 *);
extern void Camera_TestSphere(void *, Vec4 *, float);

void GameCamera_TestModel(char *s, void *actor)
{
    Vec4 pos;
    Mat4 mat;
    float scale;
    void *dst = s + 0x50;
    Model_GetBoundSphere(actor, &pos, &scale);
    scale *= 0.1f;
    pos.x *= 0.1f;
    pos.y *= 0.1f;
    pos.z *= 0.1f;
    Model_GetBoneWorldMatrix(actor, 0, &mat);
    pos.x += mat.m[12];
    pos.y += mat.m[13];
    pos.z += mat.m[14];
    Camera_TestSphere(dst, &pos, scale);
}
}
