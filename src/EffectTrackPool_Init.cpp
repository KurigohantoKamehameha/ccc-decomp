extern "C" int EffectTrackPool_InitList(int, int, int, int);

extern "C" int EffectTrackPool_Init(int a, int b, int c, int d)
{
    return EffectTrackPool_InitList(a, b, c, d);
}
