extern "C" void *BgField_Get(void);
extern "C" void BgField_ReleaseResources(void *);

extern "C" void Field_ReleaseMapResources(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_ReleaseResources(p);
}
