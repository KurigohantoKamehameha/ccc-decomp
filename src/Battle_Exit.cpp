struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C528[1];
extern "C" void BattleEffect_Close(void);
extern "C" void func_0883FB18(void);
extern "C" void func_0884C7D8(void);
extern "C" void Battle_Cleanup(void *);
extern "C" void List_Release(void *, void *);
extern "C" void Mem_Free(void *);
extern "C" void Battle_Exit(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C528; Battle_Cleanup(t); BattleEffect_Close(); func_0883FB18(); func_0884C7D8(); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
