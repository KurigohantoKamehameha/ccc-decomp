extern "C" int Equip_GetSlot0();
extern "C" int Equip_GetSlot1();
extern "C" int Equip_IsSame(int, int);

extern "C" int Equip_IsNotEquipped(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = Equip_GetSlot0();
    int r1 = Equip_GetSlot1();
    int r2 = Equip_IsSame(r0, p0);
    if (r2 != 0) {
        return 0;
    }
    int r3 = Equip_IsSame(r1, p0);
    if (r3 != 0) {
        return 0;
    }
    return 1;
}
