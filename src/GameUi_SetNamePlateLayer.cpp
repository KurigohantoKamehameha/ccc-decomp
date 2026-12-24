extern "C" int NamePlate_SetLayer(int);

extern "C" int GameUi_SetNamePlateLayer(int a)
{
    return NamePlate_SetLayer(a);
}
