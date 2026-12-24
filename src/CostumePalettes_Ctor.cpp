extern "C" char Palette16x32_Ctor[];
extern "C" int __vec_new(int, int, int, void *);

extern "C" int CostumePalettes_Ctor(int p0)
{
    __vec_new(p0, 3, 0x40, (&Palette16x32_Ctor));
    return p0;
}
