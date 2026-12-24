extern "C" char LoadWaitState_New[];
extern "C" int GameFlow_Get();
extern "C" int GameFlow_SetLoadState(int, void *);

extern "C" void GameFlow_StartLoadWait(void)
{
    int r0 = GameFlow_Get();
    GameFlow_SetLoadState(r0, (&LoadWaitState_New));
}
