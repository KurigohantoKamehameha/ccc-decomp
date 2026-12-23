extern "C" int D_08B65650;
extern "C" int MyRoom_Unload(int);
extern "C" int MyRoom_CommitParam(int);
extern "C" int MyRoom_Detach();
extern "C" int MyRoom_Close(void){ if (!(D_08B65650 == 0)) { MyRoom_Unload(D_08B65650); MyRoom_CommitParam(D_08B65650); } int r2 = MyRoom_Detach(); return r2; }
