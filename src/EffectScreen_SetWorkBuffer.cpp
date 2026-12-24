extern "C" int g_EffectWorkBuffer;

extern "C" void EffectScreen_SetWorkBuffer(int x)
{
    g_EffectWorkBuffer = x;
}
