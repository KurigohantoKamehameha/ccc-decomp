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
void EffectContext_UpdateFrustum(void);
void EffectContext_BeginUpdate(Obj *);
Nd *EffectTrackPool_Get(short);
Tg *EmitterPool_Get(short);
Xn *ParticleList_First(void *);
Xn *ParticleList_Next(void *);
void Vfpu_Mat4Copy(Mt *, Mi *);
Yv *ParticlePool_GetMatrix(short);
void EffectModel_SetScale(int *, float, float, float);
void EffectModel_SetRotation(int *, Yv *);
void EffectModel_UpdateMatrix(int *);
void Emitter_BuildQuads(Tg *);

int EffectBone_MoveParticles(void *o)
{
    if ((Obj *)o) {
        Mi m = EffectBone_GetTranslation((Obj *)o);
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate((Obj *)o);
        for (int i = 0; i < 32; i++) {
            Nd *n = EffectTrackPool_Get(((Obj *)o)->trackIds[i]);
            if (!n)
                continue;
            for (int j = 0; j < n->emitterCount; j++) {
                Tg *t = EmitterPool_Get(n->emitterIds[j]);
                if (!t)
                    continue;
                int cnt = 0;
                for (Xn *x = ParticleList_First(&t->particles); x; x = ParticleList_Next(&t->particles)) {
                    if (x->state & 2)
                        continue;
                    if (x->flags & 0x10) {
                        x->flags |= 0x40;
                        x->matrix = m;
                    }
                    if (x->flags & 0x40) {
                        Mt w;
                        Vfpu_Mat4Copy(&w, &x->matrix);
                        Yv *y = ParticlePool_GetMatrix(x->node);
                        if (y) {
                            y->x += w.x;
                            y->y += w.y;
                            y->z += w.z;
                            if (x->model) {
                                EffectModel_SetScale(x->model, y->x, y->y, y->z);
                                EffectModel_SetRotation(x->model, y);
                                EffectModel_UpdateMatrix(x->model);
                            }
                        }
                        cnt++;
                    }
                }
                if (cnt)
                    Emitter_BuildQuads(t);
            }
        }
    }
    return 1;
}
}
