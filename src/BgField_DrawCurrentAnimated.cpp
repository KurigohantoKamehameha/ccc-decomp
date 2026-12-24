extern "C" void *BgField_Get(void);
extern "C" void BgField_DrawAnimatedPartList(void *, int, float);

extern "C" void BgField_DrawCurrentAnimated(int a)
{
    void *t = BgField_Get();
    if (t)
        BgField_DrawAnimatedPartList(t, a, 4.0f);
}
