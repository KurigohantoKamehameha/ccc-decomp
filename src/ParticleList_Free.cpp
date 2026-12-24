extern "C" int ParticleList_FreeAll(int);

extern "C" int ParticleList_Free(int a)
{
    return ParticleList_FreeAll(a);
}
