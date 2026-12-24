struct S1 {
    int value;
};

extern "C" int Equip_GetOwnedAt(int, int);

extern "C" int Equip_GetOwned(int p0, S1 *p1, int count)
{
    int result = Equip_GetOwnedAt(p0, count);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}
