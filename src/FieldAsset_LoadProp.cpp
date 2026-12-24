extern "C" int PropTable_Load(int, int, int, int);

extern "C" void FieldAsset_LoadProp(int a, int b, int c, int d)
{
    PropTable_Load(a, b, c, d);
}
