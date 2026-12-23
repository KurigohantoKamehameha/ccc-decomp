struct S1;
struct S1 { char pad0[0xC0]; int fC0; };
extern "C" char D_089BBBE0[];
extern "C" int DayEnd_SetState(void*, void*, int);
extern "C" void DayEnd_StartOpen(S1* p0){ if (!(p0->fC0 != 0)) { DayEnd_SetState(((char*)p0 + 176), (&D_089BBBE0), 0); } return; }
