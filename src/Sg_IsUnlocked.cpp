extern "C" int Sg_GetUnlockedEntryLayout(int, int, int, int);

extern "C" int Sg_IsUnlocked(int state, int id, int c, int d)
{
    if (Sg_GetUnlockedEntryLayout(state, id, c, d))
        return 1;
    return 0;
}
