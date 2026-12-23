#include "game/vec.h"
#include "game/actor.h"
extern "C" {
struct Sh { char p[0x13C]; float f13C; };
struct N2 { char p[0x24]; float h; };
struct N1 { int f0; N2 *n; };

void Actor_GetPos(Actor *, Vec3WA *);
void Vfpu_Vec3Add(Vec3WA *, const void *, const void *);
void Actor_SetPosVec(Actor *, const void *);
float Actor_GetYaw(Actor *);
void Actor_SetRotationVec(Actor *, const void *);
N1 *AreaShape_FindByActor(Actor *);
void func_08810EE0(void *);
void func_08810ED4(void *);
void func_08810E9C(void *);
void func_08810DC0(void *);
void func_08810DAC(void *);
void func_0882025C(Actor *, Vec3WA *);
void func_08811D54(void *, Vec3WA *, Vec3W *, float);
struct VC : Vec3WA { VC() {} VC(float a, float b, float c) { x = a; y = b; z = c; } };
inline void AddTo(Vec3WA &p, const Vec3W &b) { Vec3WA t; Vec3WA r; Vfpu_Vec3Add(&r, &p, &b); t.x = r.x; t.y = r.y; t.z = r.z; p = t; }
void func_08808F34(Actor *s)
{
    Vec3WA at;
    void *sub = ((char *)&s->motion);
    if (s->fA80 & 1) {
        Vec3WA p;
        Actor_GetPos(s, &p);
        AddTo(p, (*(Vec3W *)&s->velocity));
        Actor_SetPosVec(s, &p);
    }
    if (s->fA80 & 2) {
        Vec3WA r;
        r.x = 0;
        r.y = Actor_GetYaw(s) + s->turnSpeed;
        r.z = 0;
        Actor_SetRotationVec(s, &r);
    }
    if (s->moving) {
        s->moveTime += -1.0f;
        if (s->moveTime <= 0) {
            if (s->fA80 & 2) {
                s->fA80 &= ~2;
                s->turnSpeed = 0;
                Vec3WA r;
                r.x = 0;
                r.y = s->turnYaw;
                r.z = 0;
                Actor_SetRotationVec(s, &r);
            }
            if (s->fA80 & 1) {
                s->fA80 &= ~1;
                Actor_SetPosVec(s, ((Vec3W *)&s->goal));
            }
            s->moving = 0;
        }
    }
    float h = 3.0f;
    N1 *q = AreaShape_FindByActor(s);
    if (q && q->n)
        h = q->n->h;
    if (((s->options & 1) && (s->options & ~1) == 0) || s->motion.f23C == 1)
        func_08810EE0(sub);
    else {
        func_08810ED4(sub);
        func_08810E9C(sub);
    }
    if (s->fA80 & 2)
        func_08810DC0(sub);
    else
        func_08810DAC(sub);
    func_0882025C(s, &at);
    func_08811D54(sub, &at, ((Vec3W *)&s->rot), h);
    Sh *sh = ((Sh *)s->fx);
    if (sh)
        sh->f13C = s->resource.alpha / 255.0f;
}
}
