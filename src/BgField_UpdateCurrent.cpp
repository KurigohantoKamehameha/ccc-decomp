extern "C" void *BgField_Get(void);
extern "C" void BgField_Update(void *);

extern "C" void BgField_UpdateCurrent(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_Update(p);
}
