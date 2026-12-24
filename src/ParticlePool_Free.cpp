extern "C" int ParticlePool_FreeIndex(int);

extern "C" void ParticlePool_Free(int p0)
{
    ParticlePool_FreeIndex(((p0 << 16) >> 16));
}
