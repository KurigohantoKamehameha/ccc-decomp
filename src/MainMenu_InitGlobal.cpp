extern "C" char g_MainMenu[];
extern "C" char g_MainMenuDtorNode[];
extern "C" int MainMenu_Ctor(void *);
extern "C" int __record_needed_destruction(void *);

extern "C" int MainMenu_InitGlobal(void)
{
    MainMenu_Ctor((&g_MainMenu));
    int result = __record_needed_destruction((&g_MainMenuDtorNode));
    return result;
}
