struct Vec3 { float x, y, z; };
struct __attribute__((aligned(16))) Vec4 { float x, y, z, w; };
struct __attribute__((aligned(16))) Mat4 { float m[4][4]; };
struct Shape { int type; Vec3 pts[8]; };
struct Obj { char pad0[0x170]; Vec3 pos; char pad17C[0x18]; float yaw; char pad198[8]; Shape *shape; };
struct ActorSub { char pad0[0x10]; float radius; };
struct Actor { char pad0[0x948]; ActorSub *sub; };
extern "C" {
void Actor_GetPos(Actor *, Vec4 *);
void Vfpu_Mat4Identity(Mat4 *);
void func_088E3204(Mat4 *);
void sceVfpuMatrix4RotY(Mat4 *, const Mat4 *, float);
void func_08998CAC(Mat4 *, const Mat4 *, const Vec4 *);
int func_088F3CD8(Vec4 *, Vec4 *, Vec4 *, Mat4 *);
int func_088F420C(Vec4 *, Vec3 *, float, float);
}
#define SET_VEC(v, p) v.x = p.x; v.y = p.y; v.z = p.z;
#define DEG2RAD(d) ((d) * 0.017453292f)
#define TEST_EDGES(n) \
    for (int i = 0; i < n; i += 2) { \
        SET_VEC(a, s->pts[i]) \
        SET_VEC(b, s->pts[i + 1]) \
        if (func_088F3CD8(&pos, &a, &b, &m)) \
            return 1; \
    }
extern "C" int func_088E043C(Obj *o, Actor *actor)
{
    Vec4 pos;
    Actor_GetPos(actor, &pos);
    if (o->shape) {
        switch (o->shape->type) {
        case 0: {
            Shape *s = o->shape;
            Vec4 a, b, t;
            Mat4 m;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(o->yaw));
            SET_VEC(t, o->pos)
            t.w = 1.0f;
            func_08998CAC(&m, &m, &t);
            SET_VEC(a, s->pts[0])
            SET_VEC(b, s->pts[1])
            if (func_088F3CD8(&pos, &a, &b, &m))
                return 1;
            break;
        }
        case 1: {
            Shape *s = o->shape;
            Mat4 m;
            Vec4 a, b, t;
            Vfpu_Mat4Identity(&m);
            func_088E3204(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(o->yaw));
            SET_VEC(t, o->pos)
            t.w = 1.0f;
            func_08998CAC(&m, &m, &t);
            TEST_EDGES(4)
            break;
        }
        case 2: {
            Shape *s = o->shape;
            pos.y += 0.75f;
            if (func_088F420C(&pos, &o->pos, actor->sub->radius, s->pts[0].x))
                return 1;
            break;
        }
        case 3: {
            Shape *s = o->shape;
            Mat4 m;
            Vec4 a, b, t;
            Vfpu_Mat4Identity(&m);
            func_088E3204(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(o->yaw));
            SET_VEC(t, o->pos)
            t.w = 1.0f;
            func_08998CAC(&m, &m, &t);
            TEST_EDGES(8)
            break;
        }
        }
    }
    return 0;
}
