#ifdef __cplusplus
extern "C" {
#endif
int PaletteAnim_Ctor(void *);
int ColorAnim_Ctor(void *);
int Model_Ctor(void *);
int Motion_Ctor(void *);
int MaterialAnim_Ctor(void *);
int UvAnimData_Ctor(void *);

void *FieldModelSlot_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = 0;
    Model_Ctor(((void *)((signed char *)arg0 + 0x10)));
    UvAnimData_Ctor(((void *)((signed char *)arg0 + 0x240)));
    ColorAnim_Ctor(((void *)((signed char *)arg0 + 0x264)));
    Motion_Ctor(((void *)((signed char *)arg0 + 0x26C)));
    MaterialAnim_Ctor(((void *)((signed char *)arg0 + 0x274)));
    PaletteAnim_Ctor(((void *)((signed char *)arg0 + 0x280)));
    (*(int *)((char *)arg0 + 0x6A0)) = 0;
    (*(int *)((char *)arg0 + 0x6A4)) = 0;
    (*(int *)((char *)arg0 + 0x6A8)) = 0;
    (*(float *)((char *)arg0 + 0x6AC)) = 0.0f;
    (*(float *)((char *)arg0 + 0x6B0)) = 0.0f;
    return arg0;
}

#ifdef __cplusplus
}
#endif
