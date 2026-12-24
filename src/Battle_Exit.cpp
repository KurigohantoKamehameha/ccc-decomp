struct T { char p0[0x44]; void *f44; };
extern "C" char Battle_vtable[1];
extern "C" void BattleEffect_Close(void);
extern "C" void Battle_ReleaseMemory(void);
extern "C" void Battle_ClearGlobal(void);
extern "C" void Battle_Cleanup(void *);
extern "C" void List_Release(void *, void *);
extern "C" void Mem_Free(void *);
extern "C" void Battle_Exit(struct T *battle, int f)
{
    if (battle) {
        battle->f44 = (void *)Battle_vtable;
        Battle_Cleanup(battle);
        BattleEffect_Close();
        Battle_ReleaseMemory();
        Battle_ClearGlobal();
        List_Release(battle, 0);
        if (f & 1) Mem_Free(battle);
    }
}
