struct E { char p[0x230]; unsigned char f230; char q[0x240 - 0x231]; };
struct O { struct E *f0; char p[0x494 - 4]; int f494; };
void Model_FreeBoneTweens(struct E *); void Model_FreeMaterialTweens(struct E *);
void FieldModel_ReleaseInstance(struct O *o, struct E *p){ int i; for (i = 0; i < o->f494; i++) { if (&o->f0[i] != p) continue; o->f0[i].f230 = 0; Model_FreeBoneTweens(&o->f0[i]); Model_FreeMaterialTweens(&o->f0[i]); break; } }
