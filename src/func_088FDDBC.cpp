/* 0x088FDDBC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the byte at +0xC of 16-byte entry i (+0x210) when i is in range. */
struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };
struct O { unsigned int f0; Skel* f4; char pad8[0x30 - 8]; float f30; char pad34[0x134 - 0x34]; E64* f134; O* f138; unsigned char b13C; char p13d[3]; E24* f140; char pad144[0x210 - 0x144]; E16* f210; };
extern "C" void func_088FDDBC(O* o, int i, unsigned char v){ if (o->f4 && o->f210 && i >= 0 && i < o->f4->f10) o->f210[i].bC = v; }
