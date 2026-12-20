struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x13]; int f48; };
extern "C" S1* g_Choice;
extern "C" int Mob_Delete(int);
extern "C" void func_088CC758(void){ if (g_Choice == 0) { return; } Mob_Delete(g_Choice->f48); g_Choice->f34 = 0x1; g_Choice = 0; return; }
