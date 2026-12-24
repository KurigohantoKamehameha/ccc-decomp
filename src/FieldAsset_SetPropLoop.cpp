extern "C" int PropTable_SetModelLoop(int, int, int, int);

extern "C" int FieldAsset_SetPropLoop(int a, int b, int c, int d)
{
    return PropTable_SetModelLoop(a, b, c, d);
}
