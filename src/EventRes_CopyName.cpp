struct S2;
struct S1;
struct S2 { char pad0[0x80]; unsigned char f80; char pad81[0x3]; int f84; };
struct S1 { char pad0[0x80]; unsigned char f80; char pad81[0x3]; int f84; };
extern "C" int memcpy(S2*, S1*, int);
extern "C" int EventRes_CopyName(int p0, S2* p1, S1* p2){ int r0 = memcpy(p1, p2, 0x80); p1->f80 = p2->f80; p1->f84 = p2->f84; return r0; }
