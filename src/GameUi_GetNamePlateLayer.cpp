extern "C" int NamePlate_GetLayer(int, int, int, int);

extern "C" int GameUi_GetNamePlateLayer(int a, int b, int c, int d)
{
    return NamePlate_GetLayer(a, b, c, d);
}
