extern "C" int Master_SetEquip(int, int, int, int, int);

extern "C" int Master_ClearEquip(int p0, int slot, int p2)
{
    int result = Master_SetEquip(p0, slot, -1, -1, (p2 & 0xFF));
    return result;
}
