struct T;
extern "C" T *D_08A282E0; extern "C" void *Mem_New(unsigned);
extern "C" void ScriptTask_Init(T *); extern "C" void ScriptTask_LoadFile(T *, const char *); extern "C" void Task_SetPriority(T *, int);
extern "C" char D_089AEF20[1], D_089AEF34[1], D_089AEF4C[1], D_08B64980[1], D_08B64BB0[1], D_08B64968[1];
extern "C" void func_088FB358(void *, const char *, int, int); extern "C" void DList_Init(void *);
extern "C" void Chara_InitCommon(void){ if (!D_08A282E0) { T *r = 0; T *p = (T *)Mem_New(0x140); if (p) { ScriptTask_Init(p); r = p; } D_08A282E0 = r; ScriptTask_LoadFile(r, D_089AEF20); Task_SetPriority(D_08A282E0, 5); func_088FB358(D_08B64980, D_089AEF34, 0, 0); func_088FB358(D_08B64BB0, D_089AEF4C, 0, 0); DList_Init(D_08B64968); } }
