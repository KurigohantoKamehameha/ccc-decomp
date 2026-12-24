extern "C" unsigned int g_StatusMenu;

extern "C" int StatusMenu_IsDone(void)
{
    return g_StatusMenu < 1;
}
