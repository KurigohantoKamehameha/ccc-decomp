extern "C" void MainMenuSavePage_Enter(void *, int, int, int);

extern "C" void *MainMenuSavePage_Ctor(void *p, int b, int c, int d)
{
    MainMenuSavePage_Enter(p, b, c, d);
    return p;
}
