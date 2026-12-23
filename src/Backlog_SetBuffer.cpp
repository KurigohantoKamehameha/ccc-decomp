struct S1;
struct S1 { char pad0[0xE0]; int fE0; char padE4[0x4]; int fE8; };
extern "C" int Backlog_ClearLines();
extern "C" void Backlog_SetBuffer(S1* p0, int p1){ p0->fE8 = 0; p0->fE0 = p1; if (p1 == 0) { return; } Backlog_ClearLines(); return; }
