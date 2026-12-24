extern "C" void *BgField_Get(void);
extern "C" void BgField_DrawAnimatedPass(void *);

extern "C" void BgField_RunAnimatedPass(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_DrawAnimatedPass(p);
}
