struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int pad[2]; int f50; int r[9]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A289A8;
extern "C" void LayoutRes_Unload(int);
extern "C" void TexBank_Free(int);
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);
extern "C" void func_088076D8(int);
extern "C" void func_088076F4(int);
extern "C" void func_08807710(int);
extern "C" void GameOver_Unload(void){ if (D_08A289A8) { LayoutRes_Unload(0x3D); LayoutRes_Unload(0x3E); TexBank_Free(0x114); ResTable_Remove(0x1A); Mob_Delete(D_08A289A8->f48); Mob_Delete(D_08A289A8->f4C); delete D_08A289A8; D_08A289A8 = 0; func_088076D8(-1); func_088076F4(-1); func_08807710(-1); } }
