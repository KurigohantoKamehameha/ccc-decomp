struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int f50; int r[11]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A29400;
extern "C" void LayoutRes_Unload(int);
extern "C" void func_088E59CC(int);
extern "C" void TexBank_Free(int);
extern "C" void DungeonDamage_Close(void){ if (D_08A29400) { LayoutRes_Unload(0x3F); for (int i = 0; i < 5; i++) func_088E59CC(D_08A29400->e[i].f50); TexBank_Free(0x3F); delete D_08A29400; D_08A29400 = 0;  } }
