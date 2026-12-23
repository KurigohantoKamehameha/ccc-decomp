struct S1;
struct S1 { char pad0[0x80]; unsigned char f80; char pad81[0x3]; int f84; };
extern "C" int memset(S1*, int, int);
extern "C" int EventRes_ClearName(int p0, S1* p1){ int r0 = memset(p1, 0, 0x80); p1->f84 = -1; p1->f80 = 0; return r0; }
