#include "game/vec.h"

struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
extern "C" void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
extern "C" void Vfpu_Vec3Add(Vec *, const Vec *, const Vec *);
extern "C" void Vfpu_Vec3Scale(Vec *, const Vec *, float);
inline void Sub(Vec &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); o = r; }
inline void Scale(Vec &o, const Vec &a, float s) { Vec r; Vfpu_Vec3Scale(&r, &a, s); o = r; }
inline void Add(Vec3W &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Add(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
struct O { char p[0x1B8]; void *owner; };
struct X { char p[0xA20]; Vec pos; };
extern "C" char *g_FieldObjLists[4];
extern "C" char D_08A21198[];
extern "C" void *D_08A27468;
extern "C" int FieldObj_FindScriptEntry(int, const char *, int *, int *);
extern "C" O *func_088E0174(char *, int, int, Vec3W *, Vec4 *, Vec4 *, int, int);
extern "C" void func_0882DED4(void *, int, int, float, float, float, float, float, float);
extern "C" void func_08967518(X *, int);
extern "C" void Field_PlayEncounterEffect(X *a, X *b)
{
    Vec3W m;
    Vec h, d;
    Vec3W pos;
    Vec4 scale;
    Vec4 rot;
    int i, j;
    Sub(d, b->pos, a->pos);
    Scale(h, d, 0.5f);
    Add(m, a->pos, h);
    pos = m;
    scale.x = 1.0f; scale.y = 1.0f; scale.z = 1.0f;
    rot.x = 0.0f; rot.y = 0.0f; rot.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, D_08A21198, &i, &j))
        func_088E0174(g_FieldObjLists[2], i, j, &pos, &scale, &rot, 0, 0);
    func_0882DED4(D_08A27468, 4, 0x5A, 0.0f, 1.25f, 0.875f, 0.875f, 100.0f, 100.0f);
    func_08967518(b, 0);
}
