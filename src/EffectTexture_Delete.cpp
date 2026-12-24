extern "C" int EffectHeap_Free();

extern "C" void EffectTexture_Delete(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectHeap_Free();
    return;
}
