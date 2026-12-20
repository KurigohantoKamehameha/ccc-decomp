struct O { char p[0x50]; char f50[0xAF0 - 0x50]; int fAF0; };
extern int D_08A28898;
void Layout_SetPartNamed(void *, int, int);
void func_08875DBC(struct O *o){ if (o->fAF0 == 0) Layout_SetPartNamed(o->f50, D_08A28898, 0x1320008); else if (o->fAF0 == 1) Layout_SetPartNamed(o->f50, D_08A28898, 0x1320009); }
