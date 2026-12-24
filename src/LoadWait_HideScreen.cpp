extern "C" int LoadScreen_SetMode(int);

extern "C" int LoadWait_HideScreen(void)
{
    int r0 = LoadScreen_SetMode(0);
    return r0;
}
