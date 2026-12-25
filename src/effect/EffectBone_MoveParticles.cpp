#include "game/particle_list_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/emitter_funcs.h"
#include "game/effect_model_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/vfpu_funcs.h"

typedef signed char signed_char;

struct __attribute__((aligned(16))) Mi {
    int m[16];
};

struct __attribute__((aligned(16))) Mt {
    float m[3][4];
    float x, y, z, w;
};

struct Obj {
    char pad0[0x92];
    short trackIds[32];
};

struct Nd {
    char pad0[0x8];
    short emitterIds[33];
    char pad4A[0x1];
    unsigned char emitterCount;
    char pad4C[0x14];
};

struct Lk {
    int a;
};

struct Tg {
    char pad0[0xE0];
    Lk particles;
};

struct Yv {
    char pad0[0x30];
    float x;
    float y;
    float z;
};

struct Xn {
    char pad0[0x40];
    Mi matrix;
    char pad80[0x124];
    int *model;
    char pad1A8[0x94];
    signed_char state;
    signed_char flags;
    short node;
};

extern "C" {
Mi EffectBone_GetTranslation(Obj *);

int EffectBone_MoveParticles(void *o)
{
    if ((Obj *)o) {
        Mi m = EffectBone_GetTranslation((Obj *)o);
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate((Effect *)((Obj *)o));
        for (int i = 0; i < 32; i++) {
            Nd *node = (Nd *)EffectTrackPool_Get(((Obj *)o)->trackIds[i]);
            if (!node)
                continue;
            for (int j = 0; j < node->emitterCount; j++) {
                Tg *t = (Tg *)EmitterPool_Get(node->emitterIds[j]);
                if (!t)
                    continue;
                int cnt = 0;
                for (Xn *x = (Xn *)ParticleList_First((ParticleList *)&t->particles); x;
                    x = (Xn *)ParticleList_Next((ParticleList *)&t->particles)) {
                    if (x->state & 2)
                        continue;
                    if (x->flags & 0x10) {
                        x->flags |= 0x40;
                        x->matrix = m;
                    }
                    if (x->flags & 0x40) {
                        Mt w;
                        Vfpu_Mat4Copy((Mat44A *)&w, (const Mat44A *)&x->matrix);
                        Yv *y = (Yv *)ParticlePool_GetMatrix(x->node);
                        if (y) {
                            y->x += w.x;
                            y->y += w.y;
                            y->z += w.z;
                            if (x->model) {
                                EffectModel_SetScale((EffectModel *)x->model, y->x, y->y, y->z);
                                EffectModel_SetRotation((EffectModel *)x->model, (Mat44A *)y);
                                EffectModel_UpdateMatrix((EffectModel *)x->model);
                            }
                        }
                        cnt++;
                    }
                }
                if (cnt)
                    Emitter_BuildQuads((Emitter *)t);
            }
        }
    }
    return 1;
}
}
