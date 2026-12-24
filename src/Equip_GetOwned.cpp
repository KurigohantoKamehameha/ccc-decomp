struct EquipParam;
struct S1 {
    int value;
};

extern "C" int Equip_GetOwnedAt(int, int);

extern "C" int Equip_GetOwned(int p0, const EquipParam **equipParam, int count)
{
    S1 *p1 = (S1 *)equipParam;
    int result = Equip_GetOwnedAt(p0, count);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}
