#include "game/vec_copy.h"
#include "game/vec.h"
struct Actor;

extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3Copy *, const Vec3Copy *);
extern "C" void Vfpu_Vec3Add(Vec3Copy *, const Vec3Copy *, const Vec3Copy *);
extern "C" void Vfpu_Vec3Scale(Vec3Copy *, const Vec3Copy *, float);

inline void Sub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

inline void Scale(Vec3Copy &o, const Vec3Copy &a, float s)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &a, s);
    o = r;
}

inline void Add(Vec3W &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Add(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

struct O {
    char p[0x1B8];
    void *owner;
};

struct X {
    char p[0xA20];
    Vec3Copy pos;
};

extern "C" char *g_FieldObjLists[4];
extern "C" char D_08A21198[];
extern "C" void *g_Camera;
extern "C" int FieldObj_FindScriptEntry(int, const char *, int *, int *);
extern "C" O *FieldObj_New(char *, int, int, Vec3W *, Vec4 *, Vec4 *, int, int);
extern "C" void GameCamera_StartShakeEx(void *, int, int, float, float, float, float, float, float);
extern "C" void Field_PlayEncounterEffectStub(X *, int);

extern "C" void Field_PlayEncounterEffect(Actor *actor, Actor *actor2)
{
    Vec3W m;
    Vec3Copy h, d;
    Vec3W pos;
    Vec4 scale;
    Vec4 rot;
    int i, j;
    Sub(d, ((X *)actor2)->pos, ((X *)actor)->pos);
    Scale(h, d, 0.5f);
    Add(m, ((X *)actor)->pos, h);
    pos = m;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, D_08A21198, &i, &j))
        FieldObj_New(g_FieldObjLists[2], i, j, &pos, &scale, &rot, 0, 0);
    GameCamera_StartShakeEx(g_Camera, 4, 0x5A, 0.0f, 1.25f, 0.875f, 0.875f, 100.0f, 100.0f);
    Field_PlayEncounterEffectStub((X *)actor2, 0);
}
