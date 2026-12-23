extern "C" int Actor_FindByKind(int);
extern "C" int func_08828638(int, int);
extern "C" int Player_GetSkillCount(void){ int r0 = Actor_FindByKind(0); int r1 = func_08828638(r0, 0x1); return r1; }
