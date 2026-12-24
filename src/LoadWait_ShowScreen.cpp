extern "C" int LoadScreen_SetMode(int);

extern "C" int LoadWait_ShowScreen(void)
{
    return LoadScreen_SetMode(1);
}
