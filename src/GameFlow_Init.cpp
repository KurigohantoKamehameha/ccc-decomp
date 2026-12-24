extern "C" char GameFlow_New[];
extern "C" char GameFlow_InitOnCloseStub[];
extern "C" char GameFlow_InitOnOpenedStub[];
extern "C" int GameFlow_SetState(void *);
extern "C" int GameFlow_Get();
extern "C" int GameFlow_SetOnClose(int, void *);
extern "C" int GameFlow_SetOnOpened(int, void *);

extern "C" int GameFlow_Init(void)
{
    GameFlow_SetState((&GameFlow_New));
    int r1 = GameFlow_Get();
    GameFlow_SetOnClose(r1, (&GameFlow_InitOnCloseStub));
    int r3 = GameFlow_Get();
    int r4 = GameFlow_SetOnOpened(r3, (&GameFlow_InitOnOpenedStub));
    return r4;
}
