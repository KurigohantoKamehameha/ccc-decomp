struct S1;
struct S1 { char pad0[0x80]; unsigned char f80; };
extern "C" int ScrollBarState_Init(S1*);
extern "C" void* ScrollBar_Ctor(S1* p0){ ScrollBarState_Init(p0); ScrollBarState_Init((S1*)((char*)p0 + 64)); p0->f80 = 0; return p0; }
