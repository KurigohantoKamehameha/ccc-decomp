extern "C" int g_OptionMenu;
extern "C" char OptionMenu_UpdateOpen_method[];
extern "C" int OptionMenu_IsState(int, void *);

extern "C" int OptionMenu_IsReady(void)
{
    if (g_OptionMenu == 0) {
        return 0;
    }
    int result = OptionMenu_IsState((g_OptionMenu + 2140), (&OptionMenu_UpdateOpen_method));
    return result;
}
