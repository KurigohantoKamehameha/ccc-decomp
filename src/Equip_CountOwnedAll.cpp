extern "C" int Equip_CountOwned();

extern "C" int Equip_CountOwnedAll(void)
{
    return Equip_CountOwned();
}
