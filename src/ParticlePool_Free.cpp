extern "C" int ParticlePool_FreeIndex(int);

extern "C" int ParticlePool_Free(int p0)
{
    int r0 = ParticlePool_FreeIndex(((p0 << 16) >> 16));
    return r0;
}
