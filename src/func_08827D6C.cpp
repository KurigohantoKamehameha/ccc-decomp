struct P { char pad[0x22]; short h22; char p24[4]; short h28; char p2a[8]; short h32; char p34[4]; short h38; };
struct S { char pad[0x1B8C]; P *p; int f1B90; };
extern "C" int Chara_GetKind(S *); extern "C" int Chara_GetMaxHp(S *); extern "C" void func_08826D0C(S *, int);
extern "C" void func_08827D6C(S *s, unsigned char f){ if (s->f1B90 != -1 && s->p && !f) func_08826D0C(s, Chara_GetMaxHp(s)); }
