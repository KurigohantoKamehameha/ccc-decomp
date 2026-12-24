#include "game/my_room_globals.h"

extern "C" int MyRoom_Unload(int);
extern "C" int MyRoom_CommitParam(int);
extern "C" int MyRoom_Detach();

extern "C" void MyRoom_Close(void)
{
    if (!(g_MyRoom == 0)) {
        MyRoom_Unload((int)g_MyRoom);
        MyRoom_CommitParam((int)g_MyRoom);
    }
    MyRoom_Detach();
}
