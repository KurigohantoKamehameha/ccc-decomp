#include "game/funcs.h"
struct T;
extern "C" struct T *D_08A2B620;
extern "C" void FieldScene_Ctor(struct T *, unsigned char);
extern "C" void FieldScene_Init(struct T *);
extern "C" void func_089681A0(unsigned char);
extern "C" bool FieldScene_Create(unsigned char a){  if (!D_08A2B620) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x210); if (p) { FieldScene_Ctor(p, a); r = p; } D_08A2B620 = r; FieldScene_Init(D_08A2B620); func_089681A0(a); } return D_08A2B620 != 0; }
