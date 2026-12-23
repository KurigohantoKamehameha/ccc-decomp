extern "C" char D_08B6CA08[1];
extern "C" char D_08A2B520[1];
extern "C" void GameFlow_Ctor(void *);
extern "C" void __record_needed_destruction(void *);
extern "C" void GameFlow_InitGlobal(void){ GameFlow_Ctor(D_08B6CA08); __record_needed_destruction(D_08A2B520); }
