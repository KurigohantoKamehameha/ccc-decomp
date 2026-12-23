struct S1;
struct S1 { char pad0[0x80]; unsigned char f80; char pad81[0x3]; int f84; };
extern "C" S1* EventPakRequest_Ctor(S1* p0){ p0->f80 = 0; p0->f84 = -1; return p0; }
