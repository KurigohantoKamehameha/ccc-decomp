struct E60 { int w[11]; int f2C; int w2[3]; };
struct Sk { int a[5]; struct E60 *f14; };
struct E24 { int a[6]; };
struct O { int f0; struct Sk *f4; char p8[0x140 - 8]; struct E24 *f140; };
int TexRef_GetClutCmdCount(struct E24 *);
int Model_GetMaterialCmdCount(struct O *o, int i){ int j = o->f4->f14[i].f2C; int n = 9; if (j != -1) { n = TexRef_GetClutCmdCount(&o->f140[j]) + 14; n += 2; return n + 1; } return n; }
