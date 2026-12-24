extern "C" void *BgField_Get(void);
extern "C" void BgField_DrawOpaquePass(void *);

extern "C" void BgField_RunOpaquePass(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_DrawOpaquePass(p);
}
