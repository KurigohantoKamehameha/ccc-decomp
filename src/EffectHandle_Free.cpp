extern "C" int EffectHeap_Free();

extern "C" void EffectHandle_Free(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectHeap_Free();
    return;
}
