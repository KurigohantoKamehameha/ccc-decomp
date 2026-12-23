struct T; struct P2 { int a, b; };
extern "C" T *D_08A28C30; extern "C" P2 D_08B654E8;
extern "C" void *Mem_New(unsigned); extern "C" void SkillIcon_Ctor(T *);
extern "C" bool SkillIcon_Create(void){ if (!D_08A28C30) { T *r = 0; T *p = (T *)Mem_New(0xD0); if (p) { SkillIcon_Ctor(p); r = p; } D_08A28C30 = r; D_08B654E8.a = 0; D_08B654E8.b = 0; } return D_08A28C30 != 0; }
