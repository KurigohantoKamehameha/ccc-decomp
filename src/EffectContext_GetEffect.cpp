struct S1;

struct S1 {
    char pad0[0x100];
    int effect;
};

extern "C" S1 g_EffectContext;

extern "C" int EffectContext_GetEffect(void)
{
    return g_EffectContext.effect;
}
