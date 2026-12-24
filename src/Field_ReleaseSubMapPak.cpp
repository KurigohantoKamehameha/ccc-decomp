extern "C" void *BgField_Get(void);
extern "C" void BgField_ReleaseSubMapPak(void *);

extern "C" void Field_ReleaseSubMapPak(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_ReleaseSubMapPak(p);
}
