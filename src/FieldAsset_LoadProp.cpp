extern "C" int PropTable_Load(int, int, int, int);

extern "C" int FieldAsset_LoadProp(int a, int b, int c, int d)
{
    return PropTable_Load(a, b, c, d);
}
