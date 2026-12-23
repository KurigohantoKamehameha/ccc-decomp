typedef struct X { char pad[0xC8]; float fC8; float fCC; char pad2[4]; char b0 : 1, b1 : 1, b2 : 1; char pad3[5]; short fDA; } X;
typedef struct O { int a; short f4; short f6; short ids[32]; } O;
X *EmitterPool_Get(int);
void Emitter_Update(X *, float);
void EffectTrack_FreeEmitter(O *, int);
void EffectTrack_UpdateEmitters(O *o, float t)
{
    int i;
    for (i = 0; i < 32; i++) {
        X *x = EmitterPool_Get(o->ids[i]);
        if (x == 0) continue;
        if ((o->f4 & 4) && x->fDA < 0) {
            x->b1 = 0;
            x->fC8 = x->fCC;
            x->b0 = 0;
        }
        Emitter_Update(x, t);
        if (x->b2) EffectTrack_FreeEmitter(o, i);
    }
}
