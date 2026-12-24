extern "C" int Battle_DecideResult();
extern "C" int Battle_RunSubScript(int, int);
extern "C" int Battle_Finish(int p0){ Battle_DecideResult(); int r1 = Battle_RunSubScript(p0, 0x6); return r1; }
