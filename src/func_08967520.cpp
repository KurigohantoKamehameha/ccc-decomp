struct T;
extern "C" struct T *D_08A2B620;
extern "C" void *Mem_New(unsigned);
extern "C" void FieldScene_Ctor(struct T *, unsigned char);
extern "C" void func_08968060(struct T *);
extern "C" void func_089681A0(unsigned char);
extern "C" bool func_08967520(unsigned char a){  if (!D_08A2B620) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x210); if (p) { FieldScene_Ctor(p, a); r = p; } D_08A2B620 = r; func_08968060(D_08A2B620); func_089681A0(a); } return D_08A2B620 != 0; }
