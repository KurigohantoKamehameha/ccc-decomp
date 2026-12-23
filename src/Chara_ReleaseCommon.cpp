struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int f50; int r[11]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A282E0;
extern "C" void Model_Unload(void *);
extern "C" void ActorMgr_ClearHiddenRequests(void);
extern "C" void ActorMgr_ReleaseActors(void);
extern "C" void ScriptTask_Release(C *);
extern "C" void CharaData_FreeAll(void);
extern "C" void ScriptContext_SetActor(int);
extern "C" void Chara_ReleaseCommon(void){ if (D_08A282E0) { Model_Unload(D_08B64BB0); Model_Unload(D_08B64980); ActorMgr_ClearHiddenRequests(); ActorMgr_ReleaseActors(); ScriptTask_Release(D_08A282E0); delete D_08A282E0; D_08A282E0 = 0; } CharaData_FreeAll(); ScriptContext_SetActor(0); }
