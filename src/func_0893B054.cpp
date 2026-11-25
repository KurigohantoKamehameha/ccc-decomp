/* 0x0893B054 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0xEC]; S1* f138; };
extern "C" char D_08B6C748[];
extern "C" int D_08A29A48;
extern "C" int func_0893A7F0(void*);
extern "C" int func_0890E618(void*, void*);
extern "C" int func_0893A660();
extern "C" int func_0890F250(int, S1*);
extern "C" int func_0893B054(S1* p0){ int r0 = func_0893A7F0(((char*)p0 + 80)); if (!(r0 != 0)) { return -1; } func_0890E618((&D_08B6C748), ((char*)p0 + 304)); p0->f138 = p0; int r2 = func_0893A660(); p0->f48 = r2; func_0890F250(D_08A29A48, p0); return p0->f48; }
