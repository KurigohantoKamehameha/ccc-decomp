struct S1;
struct S1 { char pad0[0x4D0]; unsigned char f4D0; };
extern "C" S1 g_MainMenu;
extern "C" unsigned char MainMenu_IsSaveFinished(void){  return g_MainMenu.f4D0; }
