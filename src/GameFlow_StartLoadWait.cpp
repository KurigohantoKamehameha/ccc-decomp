extern "C" char LoadWaitState_New[];
extern "C" int GameFlow_Get();
extern "C" int GameFlow_SetLoadState(int, void *);

extern "C" int GameFlow_StartLoadWait(void)
{
    int r0 = GameFlow_Get();
    int r1 = GameFlow_SetLoadState(r0, (&LoadWaitState_New));
    return r1;
}
