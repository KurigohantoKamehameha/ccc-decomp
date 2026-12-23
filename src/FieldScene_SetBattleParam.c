struct S { int w[35]; };
struct O { char p[0x160]; struct S s; };
void FieldScene_SetBattleParam(struct O *o, struct S *s){ o->s = *s; }
