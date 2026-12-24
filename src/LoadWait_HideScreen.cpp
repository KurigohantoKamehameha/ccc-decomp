extern "C" int LoadScreen_SetMode(int);

extern "C" void LoadWait_HideScreen(void *arg0)
{
    LoadScreen_SetMode(0);
}
