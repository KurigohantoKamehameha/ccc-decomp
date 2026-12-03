struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int pad[2]; int f50; int r[9]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *g_DungeonHud;
extern "C" void LayoutRes_Unload(int);
extern "C" void TexBank_Free(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E59CC(int);
extern "C" void DungeonHud_Close(void){ if (g_DungeonHud) { LayoutRes_Unload(0x29); LayoutRes_Unload(0x2A); TexBank_Free(0x19); TexBank_Free(0x1C); TexBank_Free(0x116); func_088E5754(0x14); func_088E59CC(g_DungeonHud->f48); func_088E59CC(g_DungeonHud->f4C); delete g_DungeonHud; g_DungeonHud = 0;  } }
