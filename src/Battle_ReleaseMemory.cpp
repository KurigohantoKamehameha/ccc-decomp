extern "C" int D_08A2847C;
extern "C" char D_08A28478;
extern "C" char D_08A28479;
extern "C" void BattleMem_Unlock(void);
extern "C" void Battle_ReleaseMemory(void){ D_08A2847C = 0; D_08A28478 = 0; D_08A28479 = 0; BattleMem_Unlock(); }
