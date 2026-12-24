extern "C" int NamePlate_SetLayer(int, int, int, int);

extern "C" int GameUi_SetNamePlateLayer(int a, int b, int c, int d)
{
    return NamePlate_SetLayer(a, b, c, d);
}
