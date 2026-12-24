extern "C" int PropTable_Create(int, int, int, int);

extern "C" int FieldAsset_CreateProps(int a, int b, int c, int d)
{
    return PropTable_Create(a, b, c, d);
}
