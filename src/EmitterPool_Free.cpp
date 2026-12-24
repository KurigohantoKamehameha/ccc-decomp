extern "C" int EmitterPool_FreeIndex(int);

extern "C" void EmitterPool_Free(int p0)
{
    EmitterPool_FreeIndex(((p0 << 16) >> 16));
}
