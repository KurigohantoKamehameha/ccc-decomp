extern "C" void *Field_Get(void);
extern "C" void FieldScene_ClearFade(void *);

extern "C" void Field_ClearFade(void)
{
    void *p = Field_Get();
    if (p)
        FieldScene_ClearFade(p);
}
