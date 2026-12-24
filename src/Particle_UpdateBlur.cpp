struct Emitter;
extern "C" void Particle_UpdateBlurStub(int);

extern "C" void Particle_UpdateBlur(void *o, Emitter *emitter)
{
    Particle_UpdateBlurStub((int)emitter);
}
