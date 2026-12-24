extern "C" unsigned char g_EffectsBeforeUi;

extern "C" void Frame_SetEffectsBeforeUi(unsigned char x)
{
    g_EffectsBeforeUi = x;
}
