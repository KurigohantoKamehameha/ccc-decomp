/* 0x0880731C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x48]; S2* f48; };
struct S2 { char pad0[0x48]; int f48; };
extern "C" S1* D_08A29B10;
extern "C" char D_08AF5E18[];
extern "C" char D_67410[];
extern "C" int memcpy(void*, int, void*);
extern "C" int func_088071C8();
extern "C" void func_0880731C(void){ memcpy((&D_08AF5E18), (D_08A29B10->f48->f48 + 8), (&D_67410)); func_088071C8(); return; }
