extern "C" int g_MyRoom;
extern "C" int MyRoom_Unload(int);
extern "C" int MyRoom_CommitParam(int);
extern "C" int MyRoom_Detach();

extern "C" int MyRoom_Close(void)
{
    if (!(g_MyRoom == 0)) {
        MyRoom_Unload(g_MyRoom);
        MyRoom_CommitParam(g_MyRoom);
    }
    int r2 = MyRoom_Detach();
    return r2;
}
