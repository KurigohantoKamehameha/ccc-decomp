#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/libc_funcs.h"
extern "C" void Mat4_Inverse(Mat4 *, Mat4 *);

Mat4 *Camera_GetInverseRotation(Camera *c)
{
    Camera_GetView(c);
    if (c->dirty & 4) {
        Mat4 t;
        memcpy(&c->inverseRotation, c->view, sizeof(Mat4));
        c->inverseRotation.m[12] = 0.0f;
        c->inverseRotation.m[13] = 0.0f;
        c->inverseRotation.m[14] = 0.0f;
        Mat4_Inverse(&t, &c->inverseRotation);
        c->inverseRotation = t;
        c->dirty &= ~4;
    }
    return &c->inverseRotation;
}
