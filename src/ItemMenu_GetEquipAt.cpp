extern "C" int Equip_GetOwnedAt(int, int);

extern "C" int ItemMenu_GetEquipAt(int p0, int p1, int count)
{
    int result = Equip_GetOwnedAt(p1, count);
    return result;
}
