typedef struct O { int a; int h; char p[0xA0]; int mode; char q[0x28]; signed char flags; char r[0xB]; char list[4]; } O;
void Emitter_SetBlend(O *);
void EffectRender_Begin2D(void);
void EffectRender_Begin3D(void);
int func_089560B4(int);
void sceGuDisable(int, int);
void *ParticleList_First(void *);
void *ParticleList_Next(void *);
void Particle_Draw(void *, O *, int);
void Emitter_DrawBatch(O *, int);
void Emitter_DrawByKind(O *, int);
void Emitter_Draw(O *o, int x)
{
    Emitter_SetBlend(o);
    if (o->flags & 0x10) EffectRender_Begin2D(); else EffectRender_Begin3D();
    if (func_089560B4(o->h) == 0x12) sceGuDisable(1, 0);
    if (o->mode) {
        void *e;
        for (e = ParticleList_First(o->list); e; e = ParticleList_Next(o->list)) Particle_Draw(e, o, x);
    } else Emitter_DrawBatch(o, x);
    Emitter_DrawByKind(o, x);
}
