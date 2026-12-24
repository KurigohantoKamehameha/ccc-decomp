extern "C" void *BgField_Get(void);
extern "C" void BgField_DrawFadedPass(void *);

extern "C" void BgField_RunFadedPass(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_DrawFadedPass(p);
}
