/* 0x088F924C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Records the current Vec4 (+0x270) into the ring buffer at +0x50 unless D_08B5D228 is set. */
struct Vec4 { float x, y, z; int w; };
struct Ring { Vec4 buf[32]; int idx; int pad[3]; int count; };
struct O { char pad[0x50]; Ring r; char pad2[0x270 - 0x50 - sizeof(Ring)]; Vec4* f270; };
extern "C" int D_08B5D228;
extern "C" void func_088F8DE0(Ring*, const Vec4*);
extern "C" void func_088F924C(O* o){ if (!D_08B5D228) func_088F8DE0(&o->r, o->f270); }
