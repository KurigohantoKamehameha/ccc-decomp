extern "C" int Equip_CountOwned(int, int, int, int);

extern "C" int ItemMenu_CountEquips(int a, int b, int c, int d)
{
    return Equip_CountOwned(a, b, c, d);
}
