struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };
struct O { unsigned int f0; Skel* f4; char pad8[0x30 - 8]; float f30; char pad34[0x134 - 0x34]; E64* f134; O* f138; unsigned char b13C; char p13d[3]; E24* f140; char pad144[0x210 - 0x144]; E16* f210; };
extern "C" Bone* Model_FindBaseBone(O* o, int id){ O* p = o->f138; Skel* s; int i; if (!p) return 0; s = p->f4; if (!s) return 0; for (i = 0; i < s->n; i++) { Bone* q = &s->b[i]; if (q->id == id) return q; } return 0; }
