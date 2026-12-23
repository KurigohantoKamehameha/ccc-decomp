extern "C" int Field_Destroy();
extern "C" int func_089681B0();
extern "C" int GameFlow_Get();
extern "C" int GameFlow_RequestNext(int);
extern "C" int func_089681A0(int);
extern "C" int Field_Exit(void){ Field_Destroy(); int r1 = func_089681B0(); if (!(r1 == 0)) { int r4 = func_089681A0(0); return r4; } int r2 = GameFlow_Get(); int r3 = GameFlow_RequestNext(r2); return r3; }
