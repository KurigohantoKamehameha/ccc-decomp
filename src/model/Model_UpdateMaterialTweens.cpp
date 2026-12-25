#include "game/mob.h"
#include "game/vec.h"
#include "game/model.h"
#include "game/model_data.h"
#include "game/model_parts.h"
#include "game/model_funcs.h"

struct __attribute__((aligned(16))) M2 {
    float m[2][2];
};

struct Tween {
    int mode, time, dur, fC;
    Vec2WA cur, from, to, step;
    float afrom, ato, astep, acur;
};

struct ColorTween {
    int mode, time, dur;
    LayoutColor cur, from, to, step;
};

extern "C" {
Vec2WA Vfpu_Vec2Add(const Vec2WA *, const Vec2WA *);
Vec2WA Vfpu_Vec2Sub(const Vec2WA *, const Vec2WA *);
Vec2WA Vfpu_Vec2Scale(const Vec2WA *, float);
void Vfpu_Mat2Identity(M2 *);
void sceVfpuMatrix2RotZ(M2 *, const M2 *, float);
void Vfpu_Mat2TransformVec2(Vec2 *, const M2 *, const Vec2 *);
}

inline Vec2WA Add(const Vec2WA &a, const Vec2WA &b)
{
    Vec2WA r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline Vec2WA Sub(const Vec2WA &a, const Vec2WA &b)
{
    Vec2WA r = Vfpu_Vec2Sub(&a, &b);
    return r;
}

inline Vec2WA Scale(const Vec2WA &a, float k)
{
    Vec2WA r = Vfpu_Vec2Scale(&a, k);
    return r;
}

inline Vec2WA Div(const Vec2WA &a, float k)
{
    Vec2WA r = Scale(a, 1.0f / k);
    return r;
}

inline Vec2WA &operator+=(Vec2WA &a, const Vec2WA &b)
{
    a = Add(a, b);
    return a;
}

#define EACH(M) M(r) M(g) M(b) M(a)
#define LERP(A, B)                                                                                                     \
    c->cur.r = c->A.r + (c->B.r - c->A.r) / (float)c->dur * c->time;                                                   \
    c->cur.g = c->A.g + (c->B.g - c->A.g) / (float)c->dur * c->time;                                                   \
    c->cur.b = c->A.b + (c->B.b - c->A.b) / (float)c->dur * c->time;                                                   \
    c->cur.a = c->A.a + (c->B.a - c->A.a) / (float)c->dur * c->time;
#define EASE(A, B)                                                                                                     \
    c->cur.r = c->A.r + (c->B.r - c->A.r) * (float)t / (float)d;                                                       \
    c->cur.g = c->A.g + (c->B.g - c->A.g) * (float)t / (float)d;                                                       \
    c->cur.b = c->A.b + (c->B.b - c->A.b) * (float)t / (float)d;                                                       \
    c->cur.a = c->A.a + (c->B.a - c->A.a) * (float)t / (float)d;
#define STEP(k) c->cur.k += c->step.k;
#define WRAPC(k)                                                                                                       \
    if (c->cur.k <= c->from.k)                                                                                         \
        c->cur.k += c->to.k - c->from.k;                                                                               \
    if (c->cur.k > c->to.k)                                                                                            \
        c->cur.k += c->from.k - c->to.k;
#define WRAPF(v, lo, hi)                                                                                               \
    if (v <= lo)                                                                                                       \
        v += hi - lo;                                                                                                  \
    if (v > hi)                                                                                                        \
        v += lo - hi;

void Model_UpdateMaterialTweens(Model *model)
{
    if (!(model->flags & 0x400))
        return;
    for (int i = 0; i < ((ModelData *)model->data)->materialCount; i++) {
        MaterialTween *anim = ((ModelMaterialCmds *)model->materials)[i].tween;
        if (!anim)
            continue;
        Tween *tween = ((Tween *)&anim->uv);
        if (tween->mode) {
            int active = 0;
            switch (tween->mode) {
            case 1:
                tween->time++;
                if (tween->time >= tween->dur) {
                    tween->cur = tween->to;
                    tween->acur = tween->ato;
                } else {
                    tween->cur = Add(
                        tween->from, Scale(Div(Sub(tween->to, tween->from), (float)tween->dur), (float)tween->time));
                    tween->acur = tween->afrom + (tween->ato - tween->afrom) / (float)tween->dur * (float)tween->time;
                }
                active = 1;
                break;
            case 2: {
                int t = ++tween->time, d = tween->dur;
                if (t >= d) {
                    tween->cur = tween->to;
                    tween->acur = tween->ato;
                } else {
                    t *= t;
                    d *= d;
                    while (t > 0x40000) {
                        t /= 2;
                        d /= 2;
                    }
                    tween->cur = Add(tween->from, Div(Scale(Sub(tween->to, tween->from), (float)t), (float)d));
                    tween->acur = tween->afrom + (tween->ato - tween->afrom) * (float)t / (float)d;
                }
                active = 1;
                break;
            }
            case 3: {
                int t = ++tween->time, d = tween->dur;
                if (t >= d) {
                    tween->cur = tween->to;
                    tween->acur = tween->ato;
                } else {
                    t = d - t;
                    t *= t;
                    d *= d;
                    while (t > 0x40000) {
                        t /= 2;
                        d /= 2;
                    }
                    tween->cur = Add(tween->to, Div(Scale(Sub(tween->from, tween->to), (float)t), (float)d));
                    tween->acur = tween->ato + (tween->afrom - tween->ato) * (float)t / (float)d;
                }
                active = 1;
                break;
            }
            case 4:
                tween->cur += tween->step;
                WRAPF(tween->cur.x, tween->from.x, tween->to.x)
                WRAPF(tween->cur.y, tween->from.y, tween->to.y)
                tween->acur += tween->astep;
                WRAPF(tween->acur, tween->afrom, tween->ato)
                active = 1;
                break;
            case 5:
                tween->cur += tween->step;
                tween->acur += tween->astep;
                active = 1;
                break;
            }
            if (active) {
                M2 m;
                Vec2 out, v;
                Vfpu_Mat2Identity(&m);
                sceVfpuMatrix2RotZ(&m, &m, tween->acur);
                v.x = tween->cur.x;
                v.y = tween->cur.y;
                Vfpu_Mat2TransformVec2(&out, &m, &v);
                anim->offset.x = out.x;
                anim->offset.y = out.y;
            }
        }
        ColorTween *c = ((ColorTween *)&anim->color);
        if (c->mode)
            switch (c->mode) {
            case 1:
                c->time++;
                if (c->time >= c->dur) {
                    c->cur = c->to;
                    c->mode = 0;
                } else {
                    LERP(from, to)
                }
                break;
            case 2: {
                int t = ++c->time, d = c->dur;
                if (t >= d) {
                    c->cur = c->to;
                    c->mode = 0;
                } else {
                    t *= t;
                    d *= d;
                    while (t > 0x40000) {
                        t /= 2;
                        d /= 2;
                    }
                    EASE(from, to)
                }
                break;
            }
            case 3: {
                int t = ++c->time, d = c->dur;
                if (t >= d) {
                    c->cur = c->to;
                    c->mode = 0;
                } else {
                    t = d - t;
                    t *= t;
                    d *= d;
                    while (t > 0x40000) {
                        t /= 2;
                        d /= 2;
                    }
                    EASE(to, from)
                }
                break;
            }
            case 4:
                EACH(STEP)
                EACH(WRAPC)
                break;
            case 5:
                EACH(STEP)
                break;
            case 6:
                c->time++;
                if (c->time < c->dur) {
                    LERP(from, to)
                } else {
                    c->time = 0;
                    c->cur.word = c->to.word;
                    c->mode = 7;
                }
                break;
            case 7:
                c->time++;
                if (c->time < c->dur) {
                    LERP(to, from)
                } else {
                    c->time = 0;
                    c->cur.word = c->from.word;
                    c->mode = 6;
                }
                break;
            }
    }
}
