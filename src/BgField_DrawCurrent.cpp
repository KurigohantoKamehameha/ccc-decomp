extern "C" void *BgField_Get(void);
extern "C" void BgField_Draw(void *);

extern "C" void BgField_DrawCurrent(void)
{
    void *p = BgField_Get();
    if (p)
        BgField_Draw(p);
}
