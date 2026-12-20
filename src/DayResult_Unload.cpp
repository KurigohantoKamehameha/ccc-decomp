struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *g_DayResult;
extern "C" void func_088A2AB4(void);
extern "C" void LayoutRes_Unload(int);
extern "C" void TexBank_Free(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E59CC(int);
extern "C" void DayResult_Unload(void){ if (g_DayResult) { func_088A2AB4(); LayoutRes_Unload(0x36); TexBank_Free(0x11B); func_088E5754(0x17); func_088E59CC(g_DayResult->f48); delete g_DayResult; g_DayResult = 0; } }
