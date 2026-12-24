extern "C" void *BgField_Get(void);
extern "C" void BgField_DrawFrontModels(void *);

extern "C" void BgField_DrawCurrentFrontModels(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_DrawFrontModels(p);
}
