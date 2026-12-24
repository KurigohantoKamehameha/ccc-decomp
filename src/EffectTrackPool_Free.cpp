extern "C" int EffectTrackPool_FreeIndex(int);

extern "C" int EffectTrackPool_Free(int p0)
{
    int r0 = EffectTrackPool_FreeIndex(((p0 << 16) >> 16));
    return r0;
}
