struct T { int w[27]; int turnLimit; int x[7]; };
void Field_GetBattleParam(struct T *); void Field_SetBattleParam(struct T *);
void BattleStart_SetParam(int a){ struct T t, u; Field_GetBattleParam(&u); t = u; t.turnLimit = a; Field_SetBattleParam(&t); }
