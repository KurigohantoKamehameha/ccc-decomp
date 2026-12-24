#ifdef __cplusplus
extern "C" {
#endif
int ScreenBreak_Update();
int EffectLists_GetCount(int, int);
int EffectLists_Update(float);
extern int g_EffectSystem;

void EffectSystem_Update(float arg0)
{
    int temp_a0;
    int temp_a1;

    if (!(g_EffectSystem & 0x40) &&
        ((temp_a1 = g_EffectSystem & 4, temp_a0 = g_EffectSystem & 8, (temp_a1 != 0)) || (temp_a0 != 0)) &&
        (EffectLists_GetCount(temp_a0, temp_a1) != 0)) {
        EffectLists_Update(arg0);
    }
    ScreenBreak_Update();
}

#ifdef __cplusplus
}
#endif
