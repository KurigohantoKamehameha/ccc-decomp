#ifdef __cplusplus
extern "C" {
#endif
int EffectLists_DrawFront(int);
int EffectRender_Begin();
int EffectRender_End();
extern int g_EffectSystem;

void EffectSystem_DrawFront(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawFront(1);
    } else {
        EffectLists_DrawFront(0);
    }
    EffectRender_End();
}

#ifdef __cplusplus
}
#endif
