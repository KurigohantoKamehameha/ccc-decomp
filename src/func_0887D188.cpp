/* 0x0887D188 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S2;
struct S3;
struct S1 { char pad0[0x1304]; int f1304; };
struct S2 { int f0[1]; };
struct S3 { int f0[1]; };
extern "C" S2 D_089B69C0;
extern "C" int D_08A28AA0;
extern "C" S3 D_089B69DC;
extern "C" int D_08A28AA4;
extern "C" int func_088B6F70(void*, int, int);
extern "C" void func_0887D188(S1* p0){ if (!(p0->f1304 < 0)) { if (!((p0->f1304 < 4) == 0)) { func_088B6F70(((char*)p0 + 176), D_08A28AA0, D_089B69C0.f0[p0->f1304]); func_088B6F70(((char*)p0 + 176), D_08A28AA4, D_089B69DC.f0[p0->f1304]); } } return; }
