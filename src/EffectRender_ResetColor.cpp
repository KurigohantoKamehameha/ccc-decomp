#ifdef __cplusplus
extern "C" {
#endif
void sceGuColor(int);
extern int g_EffectColor;

void EffectRender_ResetColor(void)
{
    g_EffectColor = -1;
    sceGuColor(0);
}

#ifdef __cplusplus
}
#endif
