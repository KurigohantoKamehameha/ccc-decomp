extern "C" int SaveMenu_HasTwoEntries(void *);

extern "C" int SaveMenu_GetDecideMotion(void *a)
{
    int r = 4;
    if (SaveMenu_HasTwoEntries(a))
        r = 4;
    return r;
}
