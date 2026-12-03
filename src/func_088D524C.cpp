struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Poem;
extern "C" void func_088D524C(void){ if (g_Poem) { g_Poem->v = 1; g_Poem = 0; } }
