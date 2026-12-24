struct ItemMenu;
extern "C" int Equip_CountOwned(int, int, int, int);

extern "C" int ItemMenu_CountEquips(ItemMenu *itemMenu, int b, int c, int d)
{
    return Equip_CountOwned((int)itemMenu, b, c, d);
}
