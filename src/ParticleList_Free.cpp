extern "C" int ParticleList_FreeAll(int, int, int, int);

extern "C" int ParticleList_Free(int a, int b, int c, int d)
{
    return ParticleList_FreeAll(a, b, c, d);
}
