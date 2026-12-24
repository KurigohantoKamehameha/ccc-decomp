extern "C" int PaletteAnim_Dtor(void *, int);
extern "C" int MaterialAnim_Dtor(void *, int);
extern "C" int Motion_Dtor(void *, int);
extern "C" int ColorAnim_Dtor(void *, int);
extern "C" int UvAnimData_Dtor(void *, int);
extern "C" int Model_Dtor(void *, int);
extern "C" int Mem_Free(int);

extern "C" void FieldModelSlot_Dtor(int p0, int p1)
{
    if (!(p0 == 0)) {
        PaletteAnim_Dtor(((char *)p0 + 640), 0x2);
        MaterialAnim_Dtor(((char *)p0 + 628), 0x2);
        Motion_Dtor(((char *)p0 + 620), 0x2);
        ColorAnim_Dtor(((char *)p0 + 612), 0x2);
        UvAnimData_Dtor(((char *)p0 + 576), 0x2);
        Model_Dtor(((char *)p0 + 16), 0x2);
        if (!((p1 & 0x1) == 0)) {
            Mem_Free(p0);
        }
    }
    return;
}
