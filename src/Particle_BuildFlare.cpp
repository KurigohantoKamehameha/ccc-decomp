extern "C" void LensFlare_Build(int);

extern "C" void Particle_BuildFlare(void *o, int a)
{
    LensFlare_Build(a);
}
