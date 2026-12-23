struct S1;
struct S1 { char pad0[0x88C]; int f88C; int f890; int f894; };
extern "C" int Battle_ResetCmds();
extern "C" S1* func_0884C694();
extern "C" int func_08857F64(S1*);
extern "C" void func_0884EDE8(void){ Battle_ResetCmds(); S1* r1 = func_0884C694(); if (r1 == 0) { return; } r1->f88C = 0x1; r1->f890 = 0; r1->f894 = 0; func_08857F64(r1); r1->f88C = -1; r1->f890 = 0; r1->f894 = -1; return; }
