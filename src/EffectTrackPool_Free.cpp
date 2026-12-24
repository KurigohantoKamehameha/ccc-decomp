extern "C" int EffectTrackPool_FreeIndex(int);

extern "C" void EffectTrackPool_Free(int p0)
{
    EffectTrackPool_FreeIndex(((p0 << 16) >> 16));
}
