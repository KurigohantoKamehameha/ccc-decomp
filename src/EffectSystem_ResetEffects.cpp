extern "C" int EffectSystem_IsFieldOpen();
extern "C" int EffectLists_Destroy(int);
extern "C" int EffectLists_Create(int);

extern "C" void EffectSystem_ResetEffects(void)
{
    int r0 = EffectSystem_IsFieldOpen();
    if (r0 == 0) {
        return;
    }
    EffectLists_Destroy(0);
    EffectLists_Create(0);
    return;
}
