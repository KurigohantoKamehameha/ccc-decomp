extern "C" int g_StatusMenu;
extern "C" int StatusMenu_SetParam(void *, void *);

extern "C" void StatusMenu_Start(void)
{
    unsigned char l0;
    if (g_StatusMenu != 0) {
        l0 = 1;
        StatusMenu_SetParam(((char *)g_StatusMenu + 3980), (&l0));
    }
}
