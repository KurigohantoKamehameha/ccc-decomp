extern "C" int ParticleList_FreeAll(int);

extern "C" void ParticleList_Free(int a)
{
    ParticleList_FreeAll(a);
}
