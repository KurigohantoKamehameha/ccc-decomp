struct SaveMenu;
extern "C" int SaveMenu_HasTwoEntries(void *);

extern "C" int SaveMenu_GetDecideMotion(SaveMenu *saveMenu)
{
    int r = 4;
    if (SaveMenu_HasTwoEntries(saveMenu))
        r = 4;
    return r;
}
