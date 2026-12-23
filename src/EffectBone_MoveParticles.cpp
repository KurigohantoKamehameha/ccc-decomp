typedef signed char signed_char;
struct __attribute__((aligned(16))) Mi { int m[16]; };
struct __attribute__((aligned(16))) Mt { float m[3][4]; float x, y, z, w; };
struct Obj { char pad0[0x92]; short f92[32]; };
struct Nd { char pad0[0x8]; short f8[33]; char pad4A[0x1]; unsigned char f4B; char pad4C[0x14]; };
struct Lk { int a; };
struct Tg { char pad0[0xE0]; Lk fE0; };
struct Yv { char pad0[0x30]; float f30; float f34; float f38; };
struct Xn { char pad0[0x40]; Mi f40; char pad80[0x124]; int* f1A4; char pad1A8[0x94]; signed_char f23C; signed_char f23D; short f23E; };
extern "C" {
Mi EffectBone_GetTranslation(Obj *); void EffectContext_UpdateFrustum(void); void EffectContext_BeginUpdate(Obj *); Nd *EffectTrackPool_Get(short); Tg *EmitterPool_Get(short); Xn *ParticleList_First(void *); Xn *ParticleList_Next(void *);
void func_08998B90(Mt *, Mi *); Yv *ParticlePool_GetMatrix(short); void EffectModel_SetScale(int *, float, float, float); void EffectModel_SetRotation(int *, Yv *); void EffectModel_UpdateMatrix(int *); void Emitter_BuildQuads(Tg *);
int EffectBone_MoveParticles(Obj *o)
{
    if (o) {
        Mi m = EffectBone_GetTranslation(o);
        EffectContext_UpdateFrustum();
        EffectContext_BeginUpdate(o);
        for (int i = 0; i < 32; i++) {
            Nd *n = EffectTrackPool_Get(o->f92[i]);
            if (!n)
                continue;
            for (int j = 0; j < n->f4B; j++) {
                Tg *t = EmitterPool_Get(n->f8[j]);
                if (!t)
                    continue;
                int cnt = 0;
                for (Xn *x = ParticleList_First(&t->fE0); x; x = ParticleList_Next(&t->fE0)) {
                    if (x->f23C & 2)
                        continue;
                    if (x->f23D & 0x10) {
                        x->f23D |= 0x40;
                        x->f40 = m;
                    }
                    if (x->f23D & 0x40) {
                        Mt w;
                        func_08998B90(&w, &x->f40);
                        Yv *y = ParticlePool_GetMatrix(x->f23E);
                        if (y) {
                            y->f30 += w.x;
                            y->f34 += w.y;
                            y->f38 += w.z;
                            if (x->f1A4) {
                                EffectModel_SetScale(x->f1A4, y->f30, y->f34, y->f38);
                                EffectModel_SetRotation(x->f1A4, y);
                                EffectModel_UpdateMatrix(x->f1A4);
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
