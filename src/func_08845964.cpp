#include "game/vec.h"

extern "C" {
struct Model { int f0; char p4[0x140]; unsigned char f144; char p145[0x16C7]; };
struct Base { char p0[0x3F0]; int m0; char p3F4[0x140]; unsigned char f534; char p535[0x16CF]; virtual void Tick(); };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; V4() {} V4(float f) : x(f), y(f), z(f), w(f) {} };
struct S { Base* f0; char pad4[0xC]; int f10; int f14; int f18; char pad1C[0x34]; int f50; char pad54[0x44]; int f98; char pad9C[0x74]; int f110; int f114; int f118; int f11C; char pad120[0x18]; int f138; char pad13C[0x11C4]; int f1300; };
struct Battle { char p0[0x3FC]; unsigned char f3FC[4]; };
Battle *Battle_Get(void);
extern char D_089B0AFC[1], D_089B0B04[1];
void func_08844504(S *); void func_088441B0(S *); void func_08842AEC(S *);
void Model_SetShapeAlphaByName(int *, char *, unsigned char);
void Layout_Update(int *);
int func_0884BE5C(int, void *); int func_0884BF5C(int);
void func_08842C6C(S *, int, int, int, void *, void *);
void func_088673F8(S *, int, void *, void *);
void func_0883E014(void);
void Model_GetWorldMatrixById(int *, int, Mat4A *);
void Mat4_Set(Mat4A *, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
void Vfpu_Mat4Identity(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *);
void func_0883DE94(int, Mat4A *);
inline float Lerp(const float &a, const float &b, const float &t) { return a + (b - a) * t; }
inline int Flag(Battle *b, int i) { unsigned char *p = b->f3FC; p += i; return *p; }
void func_08845964(S *s)
{
    int run = 0;
    if (s->f138 > 0) {
        s->f138--;
        run = 1;
    } else if (s->f138 < 0)
        run = 1;
    if (s->f0 && !run) {
        func_08844504(s);
        func_088441B0(s);
        s->f0->Tick();
        func_08842AEC(s);
        s->f98++;
    }
    if (s->f110) {
        Battle *b = Battle_Get();
        if (!b || !Flag(b, s->f14)) {
            float t = 1.0f;
            if (s->f118 == 0) {
                if (s->f110 & 1) {
                    Model *m = (Model *)&s->f0->m0;
                    m->f144 = 0xFF;
                    m->f0 |= 0x40;
                } else if (s->f110 & 2) {
                    Model *m = (Model *)&s->f0->m0;
                    m->f144 = 0;
                    m->f0 |= 0x40;
                }
                s->f110 = 0;
            } else {
                float k = (float)s->f114 / (float)s->f118;
                if (s->f110 & 1)
                    t = Lerp(0.0f, 1.0f, k);
                else if (s->f110 & 2)
                    t = Lerp(1.0f, 0.0f, k);
                switch (s->f11C) {
                case 0:
                    Model *m = (Model *)&s->f0->m0;
                    m->f144 = (int)(t * 255.0f);
                    m->f0 |= 0x40;
                    break;
                case 1:
                    unsigned char c = (int)(t * 255.0f);
                    switch (s->f18) {
                    case 0x93:
                    case 0x94:
                    case 0x95:
                    case 0x96:
                    case 0x97:
                        Model_SetShapeAlphaByName(&s->f0->m0, D_089B0AFC, c);
                        Model_SetShapeAlphaByName(&s->f0->m0, D_089B0B04, c);
                    }
                    break;
                }
                s->f114++;
                if (s->f118 < s->f114)
                    s->f110 = 0;
            }
        }
    }
    if ((s->f18 == 0x12 || s->f18 == 0x21) && s->f50 == 0x1F)
        Layout_Update(&s->f1300);
    if (s->f18 == 0x12 && s->f50 == 0x1C) {
        if (s->f98 == 0x89 || s->f98 == 0x8B || s->f98 == 0x8D) {
            if (func_0884BE5C(s->f14, 0) || func_0884BF5C(s->f14))
                func_08842C6C(s, 0x1002000, 0x19, -1, 0, 0);
        }
        if (s->f98 == 0x88 && func_0884BE5C(s->f14, (void *)1))
            func_088673F8(s, 1, 0, 0);
    }
    if (s->f10) {
        func_0883E014();
        if (s->f18 == 0x28) {
            Mat4A m;
            Model_GetWorldMatrixById(&s->f0->m0, 0x3E7, &m);
            Mat4A o;
            Mat4_Set(&o, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10], m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
            V4 v(10.0f);
            Mat4A q;
            Vfpu_Mat4Identity(&q);
            q.m[0] = v.x;
            q.m[5] = v.y;
            q.m[10] = v.z;
            Vfpu_Mat4Mul(&o, &m, &q);
            func_0883DE94(s->f10, &o);
        }
    }
}
}
