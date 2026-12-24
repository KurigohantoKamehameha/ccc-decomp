extern "C" int EmitterPool_FreeIndex(int);

extern "C" int EmitterPool_Free(int p0)
{
    int r0 = EmitterPool_FreeIndex(((p0 << 16) >> 16));
    return r0;
}
