extern "C" int LoadScreen_SetMode(int);

extern "C" void LoadWait_ShowScreen(void *arg0)
{
    LoadScreen_SetMode(1);
}
