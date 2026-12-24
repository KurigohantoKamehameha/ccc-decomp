extern "C" int Master_SetEquip(int, int, int, int, int);

extern "C" void Master_ClearEquip(int p0, int slot, int p2)
{
    Master_SetEquip(p0, slot, -1, -1, (p2 & 0xFF));
}
