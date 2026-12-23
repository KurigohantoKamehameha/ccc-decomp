extern "C" int D_08B6CA08;
extern "C" int GameFlow_SetState(int (*fn)(void)){ if (fn) D_08B6CA08 = fn(); return 1; }
