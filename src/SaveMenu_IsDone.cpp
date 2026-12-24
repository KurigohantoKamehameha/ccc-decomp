extern "C" unsigned int g_SaveMenu;

extern "C" int SaveMenu_IsDone(void)
{
    return g_SaveMenu < 1;
}
