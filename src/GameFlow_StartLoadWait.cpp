extern "C" char LoadWaitState_New[];
extern "C" int GameFlow_Get();
extern "C" int func_089574B0(int, void*);
extern "C" int GameFlow_StartLoadWait(void)
{
    int r0 = GameFlow_Get();
    int r1 = func_089574B0(r0, (&LoadWaitState_New));
    return r1;
}
