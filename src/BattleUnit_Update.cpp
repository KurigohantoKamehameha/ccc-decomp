#include "game/battle.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct Model {
    int flags;
    char p4[0x140];
    unsigned char alpha;
    char p145[0x16C7];
};

struct Base {
    char p0[0x3F0];
    int model;
    char p3F4[0x140];
    unsigned char alpha;
    char p535[0x16CF];
    virtual void Tick();
};

struct __attribute__((aligned(16))) V4 {
    float x, y, z, w;

    V4() {}

    V4(float f) : x(f), y(f), z(f), w(f) {}
};

extern char s_e_shi_M[1], s_e_shi_M_IES_CULL_NONE[1];
void BattleUnit_UpdateIdleMotion(BattleUnit *);
void BattleUnit_UpdateTransform(BattleUnit *);
void BattleUnit_UpdateEffects(BattleUnit *);
void Model_SetMaterialAlphaByName(int *, char *, unsigned char);
void Layout_Update(void *);
int Battle_IsSkillClashFor(int, void *);
int Battle_IsExtraAttackFor(int);
void BattleUnit_CreateEffect(BattleUnit *, int, int, int, void *, void *);
void BattleUnit_Show(BattleUnit *, int, void *, void *);
void BattleProp_Update(void);
void Model_GetWorldMatrixById(int *, int, Mat4A *);
void Mat4_Set(Mat4A *, float, float, float, float, float, float, float, float, float, float, float, float, float, float,
    float, float);
void Vfpu_Mat4Identity(Mat4A *);
void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *);
void BattleProp_SetMatrix(int, Mat4A *);

inline float Lerp(const float &a, const float &b, const float &t)
{
    return a + (b - a) * t;
}

inline int Flag(Battle *b, int i)
{
    unsigned char *p = b->undying;
    p += i;
    return *p;
}

void BattleUnit_Update(BattleUnit *unit)
{
    int run = 0;
    if (unit->held > 0) {
        unit->held--;
        run = 1;
    } else if (unit->held < 0)
        run = 1;
    if (((Base *)unit->actor) && !run) {
        BattleUnit_UpdateIdleMotion(unit);
        BattleUnit_UpdateTransform(unit);
        ((Base *)unit->actor)->Tick();
        BattleUnit_UpdateEffects(unit);
        unit->frame++;
    }
    if (unit->fadeFlags) {
        Battle *b = Battle_Get();
        if (!b || !Flag(b, unit->side)) {
            float t = 1.0f;
            if (unit->fadeFrames == 0) {
                if (unit->fadeFlags & 1) {
                    Model *m = (Model *)&((Base *)unit->actor)->model;
                    m->alpha = 0xFF;
                    m->flags |= 0x40;
                } else if (unit->fadeFlags & 2) {
                    Model *m = (Model *)&((Base *)unit->actor)->model;
                    m->alpha = 0;
                    m->flags |= 0x40;
                }
                unit->fadeFlags = 0;
            } else {
                float k = (float)unit->fadeFrame / (float)unit->fadeFrames;
                if (unit->fadeFlags & 1)
                    t = Lerp(0.0f, 1.0f, k);
                else if (unit->fadeFlags & 2)
                    t = Lerp(1.0f, 0.0f, k);
                switch (unit->fadeKind) {
                case 0:
                    Model *m = (Model *)&((Base *)unit->actor)->model;
                    m->alpha = (int)(t * 255.0f);
                    m->flags |= 0x40;
                    break;
                case 1:
                    unsigned char c = (int)(t * 255.0f);
                    switch (unit->kind) {
                    case 0x93:
                    case 0x94:
                    case 0x95:
                    case 0x96:
                    case 0x97:
                        Model_SetMaterialAlphaByName(&((Base *)unit->actor)->model, s_e_shi_M, c);
                        Model_SetMaterialAlphaByName(&((Base *)unit->actor)->model, s_e_shi_M_IES_CULL_NONE, c);
                    }
                    break;
                }
                unit->fadeFrame++;
                if (unit->fadeFrames < unit->fadeFrame)
                    unit->fadeFlags = 0;
            }
        }
    }
    if ((unit->kind == 0x12 || unit->kind == 0x21) && unit->state == 0x1F)
        Layout_Update((int *)unit->layout);
    if (unit->kind == 0x12 && unit->state == 0x1C) {
        if (unit->frame == 0x89 || unit->frame == 0x8B || unit->frame == 0x8D) {
            if (Battle_IsSkillClashFor(unit->side, 0) || Battle_IsExtraAttackFor(unit->side))
                BattleUnit_CreateEffect(unit, 0x1002000, 0x19, -1, 0, 0);
        }
        if (unit->frame == 0x88 && Battle_IsSkillClashFor(unit->side, (void *)1))
            BattleUnit_Show(unit, 1, 0, 0);
    }
    if (unit->prop) {
        BattleProp_Update();
        if (unit->kind == 0x28) {
            Mat4A m;
            Model_GetWorldMatrixById(&((Base *)unit->actor)->model, 0x3E7, &m);
            Mat4A o;
            Mat4_Set(&o, m.m[0], m.m[1], m.m[2], m.m[3], m.m[4], m.m[5], m.m[6], m.m[7], m.m[8], m.m[9], m.m[10],
                m.m[11], m.m[12], m.m[13], m.m[14], m.m[15]);
            V4 v(10.0f);
            Mat4A q;
            Vfpu_Mat4Identity(&q);
            q.m[0] = v.x;
            q.m[5] = v.y;
            q.m[10] = v.z;
            Vfpu_Mat4Mul(&o, &m, &q);
            BattleProp_SetMatrix(unit->prop, &o);
        }
    }
}
}
