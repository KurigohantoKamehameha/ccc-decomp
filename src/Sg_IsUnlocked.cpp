extern "C" int Sg_GetUnlockedEntryLayout(int, int, int, int);
extern "C" int Sg_IsUnlocked(int a, int b, int c, int d)
{
    if (Sg_GetUnlockedEntryLayout(a, b, c, d)) return 1;
    return 0;
}
