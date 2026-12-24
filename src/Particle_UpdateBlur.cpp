extern "C" void Particle_UpdateBlurStub(int);

extern "C" void Particle_UpdateBlur(void *o, int a)
{
    Particle_UpdateBlurStub(a);
}
