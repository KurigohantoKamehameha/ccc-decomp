extern "C" char GameFlow_New[];
extern "C" char func_0896C2B4[];
extern "C" char func_0896C2BC[];
extern "C" int GameFlow_SetState(void*);
extern "C" int GameFlow_Get();
extern "C" int GameFlow_SetOnClose(int, void*);
extern "C" int GameFlow_SetOnOpened(int, void*);
extern "C" int GameFlow_Init(void){ GameFlow_SetState((&GameFlow_New)); int r1 = GameFlow_Get(); GameFlow_SetOnClose(r1, (&func_0896C2B4)); int r3 = GameFlow_Get(); int r4 = GameFlow_SetOnOpened(r3, (&func_0896C2BC)); return r4; }
