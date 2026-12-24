struct Particle;
#ifdef __cplusplus
extern "C" {
#endif
int sceGuDepthFunc(int);
extern unsigned int D_08AF08B8;

void EffectRender_SetDepthTest(Particle *particle, unsigned int arg1)
{
    if (arg1 != D_08AF08B8) {
        if (arg1 != 0) {
            sceGuDepthFunc(1);
        } else {
            sceGuDepthFunc(7);
        }
        D_08AF08B8 = arg1;
    }
}

#ifdef __cplusplus
}
#endif
