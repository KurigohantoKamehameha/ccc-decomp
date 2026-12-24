#ifdef __cplusplus
extern "C" {
#endif
float GameCamera_GetFov(int);
extern int g_Camera;

float EffectCamera_GetFov(void)
{
    if (g_Camera != 0) {
        return GameCamera_GetFov(g_Camera);
    }
    return 0.0f;
}

#ifdef __cplusplus
}
#endif
