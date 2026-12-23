struct O { int f0; int a; void *f8; void *fC; };
int Chara_GetKind(int);
void *BattleUnit_GetMasterOrServant(struct O *o, int i){ int k = o->f0; void *r = 0; switch (i) { case 0: if (!Chara_GetKind(k)) r = o; else r = o->f8; break; case 1: if (!Chara_GetKind(k)) r = o->fC; else r = o; break; } return r; }
