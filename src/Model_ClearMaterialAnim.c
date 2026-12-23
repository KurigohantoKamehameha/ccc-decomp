struct E { char p[0x20]; int f20; char q[0x30 - 0x24]; };
struct T { int a, b; int n; struct E *e; };
struct F { char p[0x18]; };
struct O { int a; struct T *f4; char p[0x140 - 8]; struct F *f140; char q[0x1B0 - 0x144]; int f1B0; };
void TexRef_SetTexture(struct F *);
void Model_ClearMaterialAnim(struct O *o){ int i; if (o->f4) { for (i = 0; i < o->f4->n; i++) { if (o->f4->e[i].f20) TexRef_SetTexture(&o->f140[i]); } } o->f1B0 = 0; }
