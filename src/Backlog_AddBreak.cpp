struct S1;
struct S1 { char pad0[0xE8]; int fE8; };
extern "C" int Backlog_Push(S1*, int, int);
extern "C" int Backlog_AddBreak(S1* p0, int p1){ int r0 = Backlog_Push(p0, 0, 0); if (p1 == 0) { return r0; } p0->fE8 = 0x2; return r0; }
