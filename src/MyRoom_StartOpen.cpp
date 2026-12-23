struct S1;
struct S1 { char pad0[0x120]; int f120; };
extern "C" char D_089BCDB8[];
extern "C" int MyRoom_SetState(void*, void*, int);
extern "C" void MyRoom_StartOpen(S1* p0){ if (!(p0->f120 != 0)) { MyRoom_SetState(((char*)p0 + 272), (&D_089BCDB8), 0); } return; }
