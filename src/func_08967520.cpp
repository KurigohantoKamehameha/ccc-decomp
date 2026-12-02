/* 0x08967520 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" struct T *D_08A2B620;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08967E48(struct T *, unsigned char);
extern "C" void func_08968060(struct T *);
extern "C" void func_089681A0(unsigned char);
extern "C" bool func_08967520(unsigned char a){  if (!D_08A2B620) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x210); if (p) { func_08967E48(p, a); r = p; } D_08A2B620 = r; func_08968060(D_08A2B620); func_089681A0(a); } return D_08A2B620 != 0; }
