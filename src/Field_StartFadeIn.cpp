extern "C" void *Field_Get(void);
extern "C" void FieldScene_StartFadeIn(void *);

extern "C" void Field_StartFadeIn(void)
{
    void *p = Field_Get();
    if (p)
        FieldScene_StartFadeIn(p);
}
