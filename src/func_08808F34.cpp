extern "C" {
struct V { float x, y, z; int w; };
struct Vec { float x, y, z; int w; } __attribute__((aligned(16)));
struct Sh { char p[0x13C]; float f13C; };
struct N2 { char p[0x24]; float h; };
struct N1 { int f0; N2 *n; };
struct S { char p[0x3C]; int f3C; char q[0x4F4]; unsigned char alpha; char q1[0xFB]; char sub[0x23C]; unsigned char f86C; char q2[0x1C3]; V fA30; char q3[0x30]; V fA70; int fA80; float fA84, fA88; char q4[0x24]; V fAB0; char q5[0x10]; unsigned char fAD0; char q6[3]; float fAD4; char q7[0x10E8]; Sh *f1BC0; int Fl() const { return f3C; } bool Has(int m) const { return (f3C & m) != 0; } };
void Actor_GetPos(S *, Vec *);
void Vfpu_Vec3Add(Vec *, const void *, const void *);
void Actor_SetPosVec(S *, const void *);
float Actor_GetYaw(S *);
void Actor_SetRotationVec(S *, const void *);
N1 *func_088DB334(S *);
void func_08810EE0(void *);
void func_08810ED4(void *);
void func_08810E9C(void *);
void func_08810DC0(void *);
void func_08810DAC(void *);
void func_0882025C(S *, Vec *);
void func_08811D54(void *, Vec *, V *, float);
struct VC : Vec { VC() {} VC(float a, float b, float c) { x = a; y = b; z = c; } };
inline void AddTo(Vec &p, const V &b) { Vec t; Vec r; Vfpu_Vec3Add(&r, &p, &b); t.x = r.x; t.y = r.y; t.z = r.z; p = t; }
void func_08808F34(S *s)
{
    Vec at;
    void *sub = s->sub;
    if (s->fA80 & 1) {
        Vec p;
        Actor_GetPos(s, &p);
        AddTo(p, s->fA70);
        Actor_SetPosVec(s, &p);
    }
    if (s->fA80 & 2) {
        Vec r;
        r.x = 0;
        r.y = Actor_GetYaw(s) + s->fA84;
        r.z = 0;
        Actor_SetRotationVec(s, &r);
    }
    if (s->fAD0) {
        s->fAD4 += -1.0f;
        if (s->fAD4 <= 0) {
            if (s->fA80 & 2) {
                s->fA80 &= ~2;
                s->fA84 = 0;
                Vec r;
                r.x = 0;
                r.y = s->fA88;
                r.z = 0;
                Actor_SetRotationVec(s, &r);
            }
            if (s->fA80 & 1) {
                s->fA80 &= ~1;
                Actor_SetPosVec(s, &s->fAB0);
            }
            s->fAD0 = 0;
        }
    }
    float h = 3.0f;
    N1 *q = func_088DB334(s);
    if (q && q->n)
        h = q->n->h;
    if (((s->f3C & 1) && (s->f3C & ~1) == 0) || s->f86C == 1)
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
    func_08811D54(sub, &at, &s->fA30, h);
    Sh *sh = s->f1BC0;
    if (sh)
        sh->f13C = s->alpha / 255.0f;
}
}
