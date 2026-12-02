struct S1;
struct S1 { unsigned char f0; unsigned char f1; };
extern "C" int sceUtilityMsgDialogUpdate(int, int);
extern "C" void MsgDialog_Update(S1* p0){ if (p0->f0 == 0) { return; } if (p0->f1 == 0) { return; } sceUtilityMsgDialogUpdate(0x2, p0->f0); return; }
