struct T { int w[27]; int f6C; int x[7]; };
void Field_GetBattleParam(struct T *); void Field_SetBattleParam(struct T *);
void BattleStart_SetParam(int a){ struct T t, u; Field_GetBattleParam(&u); t = u; t.f6C = a; Field_SetBattleParam(&t); }
