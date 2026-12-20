struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *g_DayResult;
extern "C" void func_088A2AB4(void);
extern "C" void LayoutRes_Unload(int);
extern "C" void TexBank_Free(int);
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);
extern "C" void DayResult_Unload(void){ if (g_DayResult) { func_088A2AB4(); LayoutRes_Unload(0x36); TexBank_Free(0x11B); ResTable_Remove(0x17); Mob_Delete(g_DayResult->f48); delete g_DayResult; g_DayResult = 0; } }
