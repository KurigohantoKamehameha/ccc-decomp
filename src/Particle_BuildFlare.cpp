struct Emitter;
extern "C" void LensFlare_Build(int);

extern "C" void Particle_BuildFlare(void *o, Emitter *emitter)
{
    LensFlare_Build((int)emitter);
}
