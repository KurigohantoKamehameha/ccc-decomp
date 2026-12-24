extern "C" unsigned int g_OptionMenu;

extern "C" int OptionMenu_IsDone(void)
{
    return g_OptionMenu < 1;
}
