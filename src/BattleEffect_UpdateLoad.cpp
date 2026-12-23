struct S1;
struct S1 { char pad0[0x3AC]; unsigned char f3AC; };
extern "C" char D_089B0918[];
extern "C" int Pak_PendingCount();
extern "C" int ObjFile_FindDataByName(void*, int, int);
extern "C" int EffectSystem_AddPack(int, int, int);
extern "C" int BattleEffect_RequestHouguFields();
extern "C" int func_08872C54();
extern "C" int func_08872C28();
extern "C" void BattleEffect_UpdateLoad(S1* p0){ int r0 = Pak_PendingCount(); if (!(r0 != 0)) { int r1 = ObjFile_FindDataByName((&D_089B0918), 0, 0); if (!(r1 == 0)) { EffectSystem_AddPack(r1, 0, 0); } BattleEffect_RequestHouguFields(); func_08872C54(); func_08872C28(); p0->f3AC = 0x1; } return; }
