struct S1;
struct S1 { char pad0[0xCD6]; short fCD6; short fCD8; };
extern "C" S1 g_Save;
extern "C" void func_08824074(void){ g_Save.fCD8 = g_Save.fCD6; }
