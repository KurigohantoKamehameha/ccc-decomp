struct DungeonMenu;
extern "C" int MenuIndicator_Release(int);
extern "C" int ScrollBar_Release(int);
extern "C" int Task_SetEnabled(int, int);
extern "C" int GameState_Set(int);

extern "C" void DungeonMenu_Close(DungeonMenu *dungeonMenu)
{
    int p0 = (int)dungeonMenu;
    MenuIndicator_Release((p0 + 80));
    ScrollBar_Release((p0 + 256));
    Task_SetEnabled(p0, 0);
    GameState_Set(0);
}
