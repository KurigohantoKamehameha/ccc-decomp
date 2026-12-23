#include "game/funcs.h"
#include "game/vec.h"

struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; Mat4 rot; };
extern "C" void Mat4_Inverse(Mat4 *, Mat4 *);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" Mat4 *Camera_GetInverseRotation(Camera *c)
{
    Camera_GetView(c);
    if (c->dirty & 4) {
        Mat4 t;
        memcpy(&c->rot, c->view, sizeof(Mat4));
        c->rot.m[12] = 0.0f;
        c->rot.m[13] = 0.0f;
        c->rot.m[14] = 0.0f;
        Mat4_Inverse(&t, &c->rot);
        c->rot = t;
        c->dirty &= ~4;
    }
    return &c->rot;
}
