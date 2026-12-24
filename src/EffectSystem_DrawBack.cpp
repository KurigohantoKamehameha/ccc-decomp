#ifdef __cplusplus
extern "C" {
#endif
int EffectLists_DrawBack(int);
int EffectRender_Begin();
int EffectRender_End();
extern int g_EffectSystem;

void EffectSystem_DrawBack(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawBack(1);
    } else {
        EffectLists_DrawBack(0);
    }
    EffectRender_End();
}

#ifdef __cplusplus
}
#endif
