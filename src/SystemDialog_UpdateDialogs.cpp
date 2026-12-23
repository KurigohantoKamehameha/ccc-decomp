struct S1;
struct S1 { char pad0[0x48]; int f48; int f4C; };
extern "C" int SaveDialogTask_UpdateDialog(int);
extern "C" int MsgDialogTask_UpdateDialog(int);
extern "C" int SystemDialog_UpdateDialogs(S1* p0){ SaveDialogTask_UpdateDialog(p0->f48); int r1 = MsgDialogTask_UpdateDialog(p0->f4C); return r1; }
