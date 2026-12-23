#include "game/vec.h"

extern void func_088FC820(void *, Vec4 *, float *);
extern void func_088FCBF0(void *, void *, Mat4 *);
extern void func_088F3584(void *, Vec4 *, float);
void func_0882C85C(char *s, void *actor)
{
    Vec4 pos;
    Mat4 mat;
    float scale;
    void *dst = s + 0x50;
    func_088FC820(actor, &pos, &scale);
    scale *= 0.1f;
    pos.x *= 0.1f;
    pos.y *= 0.1f;
    pos.z *= 0.1f;
    func_088FCBF0(actor, 0, &mat);
    pos.x += mat.m[12];
    pos.y += mat.m[13];
    pos.z += mat.m[14];
    func_088F3584(dst, &pos, scale);
}
