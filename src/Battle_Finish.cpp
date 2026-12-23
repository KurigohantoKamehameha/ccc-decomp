extern "C" int Battle_DecideResult();
extern "C" int func_08834D7C(int, int);
extern "C" int Battle_Finish(int p0){ Battle_DecideResult(); int r1 = func_08834D7C(p0, 0x6); return r1; }
