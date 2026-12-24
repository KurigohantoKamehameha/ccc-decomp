extern "C" void *BgField_Get(void);
extern "C" void BgField_ApplyFog(void *);

extern "C" void BgField_ApplyCurrentFog(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_ApplyFog(p);
}
