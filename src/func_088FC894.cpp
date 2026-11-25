/* 0x088FC894 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Model instance: 64-byte entry i of the array at +0x134 (null for negative i). */
struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };
struct O { unsigned int f0; Skel* f4; char pad8[0x30 - 8]; float f30; char pad34[0x134 - 0x34]; E64* f134; O* f138; unsigned char b13C; char p13d[3]; E24* f140; char pad144[0x210 - 0x144]; E16* f210; };
extern "C" E64* func_088FC894(O* o, int i){ if (i < 0) return 0; return &o->f134[i]; }
