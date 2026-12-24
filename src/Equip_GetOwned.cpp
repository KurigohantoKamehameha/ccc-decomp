struct S1 { int f0; };
extern "C" int Equip_GetOwnedAt(int, int);
extern "C" int Equip_GetOwned(int p0, S1 *p1, int count)
{
    int result = Equip_GetOwnedAt(p0, count);
    if (result == 0) {
        return 0;
    }
    p1->f0 = result;
    return 1;
}
