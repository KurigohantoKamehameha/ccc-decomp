#include "game/vec.h"
#include "game/actor_funcs.h"

struct Shape {
    int type;
    Vec3 pts[8];
};

struct Obj {
    char pad0[0x170];
    Vec3 pos;
    char pad17C[0x18];
    float yaw;
    char pad198[8];
    Shape *shape;
};

extern "C" {
void Vfpu_Mat4Identity(Mat44A *);
void Gfx_SetWorldMatrix(Mat44A *);
void sceVfpuMatrix4RotY(Mat44A *, const Mat44A *, float);
void Vfpu_Mat4Translate(Mat44A *, const Mat44A *, const Vec4A *);
int Box_ContainsPoint(Vec4A *, Vec4A *, Vec4A *, Mat44A *);
int Sphere_Overlaps(Vec4A *, Vec3 *, float, float);
}
#define SET_VEC(v, p)                                                                                                  \
    v.x = p.x;                                                                                                         \
    v.y = p.y;                                                                                                         \
    v.z = p.z;
#define DEG2RAD(d) ((d) * 0.017453292f)
#define TEST_EDGES(n)                                                                                                  \
    for (int i = 0; i < n; i += 2) {                                                                                   \
        SET_VEC(a, s->pts[i])                                                                                          \
        SET_VEC(b, s->pts[i + 1])                                                                                      \
        if (Box_ContainsPoint(&pos, &a, &b, &m))                                                                       \
            return 1;                                                                                                  \
    }

extern "C" int FieldObj_IsActorInside(Obj *fieldObj, Actor *actor)
{
    Vec4A pos;
    Actor_GetPos(actor, &pos);
    if (fieldObj->shape) {
        switch (fieldObj->shape->type) {
        case 0: {
            Shape *s = fieldObj->shape;
            Vec4A a, b, t;
            Mat44A m;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(fieldObj->yaw));
            SET_VEC(t, fieldObj->pos)
            t.w = 1.0f;
            Vfpu_Mat4Translate(&m, &m, &t);
            SET_VEC(a, s->pts[0])
            SET_VEC(b, s->pts[1])
            if (Box_ContainsPoint(&pos, &a, &b, &m))
                return 1;
            break;
        }
        case 1: {
            Shape *s = fieldObj->shape;
            Mat44A m;
            Vec4A a, b, t;
            Vfpu_Mat4Identity(&m);
            Gfx_SetWorldMatrix(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(fieldObj->yaw));
            SET_VEC(t, fieldObj->pos)
            t.w = 1.0f;
            Vfpu_Mat4Translate(&m, &m, &t);
            TEST_EDGES(4)
            break;
        }
        case 2: {
            Shape *s = fieldObj->shape;
            pos.y += 0.75f;
            if (Sphere_Overlaps(&pos, &fieldObj->pos, actor->settings->radius, s->pts[0].x))
                return 1;
            break;
        }
        case 3: {
            Shape *s = fieldObj->shape;
            Mat44A m;
            Vec4A a, b, t;
            Vfpu_Mat4Identity(&m);
            Gfx_SetWorldMatrix(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(fieldObj->yaw));
            SET_VEC(t, fieldObj->pos)
            t.w = 1.0f;
            Vfpu_Mat4Translate(&m, &m, &t);
            TEST_EDGES(8)
            break;
        }
        }
    }
    return 0;
}
