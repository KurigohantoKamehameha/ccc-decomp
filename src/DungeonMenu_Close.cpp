extern "C" int MenuIndicator_Release(int);
extern "C" int func_0889CBF8(int);
extern "C" int Task_SetEnabled(int, int);
extern "C" int GameState_Set(int);
extern "C" int DungeonMenu_Close(int p0){ MenuIndicator_Release((p0 + 80)); func_0889CBF8((p0 + 256)); Task_SetEnabled(p0, 0); int r3 = GameState_Set(0); return r3; }
