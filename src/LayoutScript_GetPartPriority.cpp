extern "C" int Mob_GetPartPriority(int, int, int);

extern "C" int LayoutScript_GetPartPriority(int p0, int p1)
{
    if (!(p1 >= 0)) {
        return -1;
    }
    int result = Mob_GetPartPriority(p0, p1, p1);
    return result;
}
