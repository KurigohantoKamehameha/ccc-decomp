#ifdef __cplusplus
extern "C" {
#endif
int EffectLists_DrawOverlay(int);
int EffectRender_Begin();
int EffectRender_End();
extern int g_EffectSystem;

void EffectSystem_DrawOverlay(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawOverlay(1);
    } else {
        EffectLists_DrawOverlay(0);
    }
    EffectRender_End();
}

#ifdef __cplusplus
}
#endif
