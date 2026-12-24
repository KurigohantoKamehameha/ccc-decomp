extern "C" char D_FFFFFF[];
extern "C" int EffectScreen_CopyToWork(void *);
extern "C" int Emitter_DrawScreenParticles(int, int);

extern "C" int Emitter_DrawBlur(int p0, int p1)
{
    EffectScreen_CopyToWork((&D_FFFFFF));
    int r1 = Emitter_DrawScreenParticles(p0, p1);
    return r1;
}
