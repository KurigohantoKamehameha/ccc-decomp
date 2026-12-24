#include "game/battle.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct Model { int f0; char p4[0x140]; unsigned char f144; char p145[0x16C7]; };
struct Base { char p0[0x3F0]; int m0; char p3F4[0x140]; unsigned char f534; char p535[0x16CF]; virtual void Tick(); };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; V4() {} V4(float f) : x(f), y(f), z(f), w(f) {} };

extern char s_e_shi_M[1], s_e_shi_M_IES_CULL_NONE[1];
void BattleUnit_UpdateIdleMotion(BattleUnit *); void BattleUnit_UpdateTransform(BattleUnit *); void BattleUnit_UpdateEffects(BattleUnit *);
void Model_SetMaterialAlphaByName(int *, char *, unsigned char);
void Layout_Update(void *);
int Battle_IsSkillClashFor(int, void *); int Battle_IsExtraAttackFor(int);
void BattleUnit_CreateEffect(BattleUnit *, int, int, int, void *, void *);
void BattleUnit_Show(BattleUnit *, int, void *, void *);
void BattleProp_Update(void);
void Model_GetWorldMatrixById(int *, int, Mat4A *);
void Mat4_Set(Mat4A *, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
void Vfpu_Mat4Identity(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *);
void BattleProp_SetMatrix(int, Mat4A *);
inline float Lerp(const float &a, const float &b, const float &t) { return a + (b - a) * t; }
inline int Flag(Battle *b, int i) { unsigned char *p = b->f3FC; p += i; return *p; }
void BattleUnit_Update(BattleUnit *s)
{
    int run = 0;
    if (s->held > 0) {
        s->held--;
        run = 1;
    } else if (s->held < 0)
        run = 1;
    if (((Base *)s->actor) && !run) {
        BattleUnit_UpdateIdleMotion(s);
        BattleUnit_UpdateTransform(s);
        ((Base *)s->actor)->Tick();
        BattleUnit_UpdateEffects(s);
        s->frame++;
    }
    if (s->fadeFlags) {
        Battle *b = Battle_Get();
        if (!b || !Flag(b, s->side)) {
            float t = 1.0f;
            if (s->fadeFrames == 0) {
                if (s->fadeFlags & 1) {
                    Model *m = (Model *)&((Base *)s->actor)->m0;
                    m->f144 = 0xFF;
                    m->f0 |= 0x40;
                } else if (s->fadeFlags & 2) {
                    Model *m = (Model *)&((Base *)s->actor)->m0;
                    m->f144 = 0;
                    m->f0 |= 0x40;
                }
                s->fadeFlags = 0;
            } else {
                float k = (float)s->fadeFrame / (float)s->fadeFrames;
                if (s->fadeFlags & 1)
                    t = Lerp(0.0f, 1.0f, k);
                else if (s->fadeFlags & 2)
                    t = Lerp(1.0f, 0.0f, k);
                switch (s->f11C) {
                case 0:
                    Model *m = (Model *)&((Base *)s->actor)->m0;
                    m->f144 = (int)(t * 255.0f);
                    m->f0 |= 0x40;
                    break;
                case 1:
                    unsigned char c = (int)(t * 255.0f);
                    switch (s->kind) {
                    case 0x93:
                    case 0x94:
                    case 0x95:
                    case 0x96:
                    case 0x97:
                        Model_SetMaterialAlphaByName(&((Base *)s->actor)->m0, s_e_shi_M, c);
                        Model_SetMaterialAlphaByName(&((Base *)s->actor)->m0, s_e_shi_M_IES_CULL_NONE, c);
                    }
                    break;
                }
                s->fadeFrame++;
                if (s->fadeFrames < s->fadeFrame)
                    s->fadeFlags = 0;
            }
        }
    }
    if ((s->kind == 0x12 || s->kind == 0x21) && s->state == 0x1F)
        Layout_Update((int *)s->layout);
    if (s->kind == 0x12 && s->state == 0x1C) {
        if (s->frame == 0x89 || s->frame == 0x8B || s->frame == 0x8D) {
            if (Battle_IsSkillClashFor(s->side, 0) || Battle_IsExtraAttackFor(s->side))
                BattleUnit_CreateEffect(s, 0x1002000, 0x19, -1, 0, 0);
        }
        if (s->frame == 0x88 && Battle_IsSkillClashFor(s->side, (void *)1))
            BattleUnit_Show(s, 1, 0, 0);
    }
    if (s->prop) {
        BattleProp_Update();
        if (s->kind == 0x28) {
            Mat4A m;
            Model_GetWorldMatrixById(&((Base *)s->actor)->m0, 0x3E7, &m);
            Mat4A o;
            Mat4_Set(&o, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10], m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
            V4 v(10.0f);
            Mat4A q;
            Vfpu_Mat4Identity(&q);
            q.m[0] = v.x;
            q.m[5] = v.y;
            q.m[10] = v.z;
            Vfpu_Mat4Mul(&o, &m, &q);
            BattleProp_SetMatrix(s->prop, &o);
        }
    }
}
}
