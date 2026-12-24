extern "C" void *BgField_Get(void);
extern "C" void BgField_DrawFadedPartList(void *, int, float);

extern "C" void BgField_DrawCurrentFaded(int a)
{
    void *t = BgField_Get();
    if (t)
        BgField_DrawFadedPartList(t, a, 4.0f);
}
