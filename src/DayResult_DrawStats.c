struct O { char p[0x48]; int f48; };
extern char D_089BC57C[1], D_089BC58C[1], D_089BC59C[1], D_089BC5AC[1];
int DayResult_GetStatColor(struct O *, int); int Var_Get(int); void func_088C916C(struct O *, int, int, int, char *, int, int);
void DayResult_DrawStats(struct O *o){ int v; v = DayResult_GetStatColor(o, 0x34); func_088C916C(o, o->f48, 0, 0, D_089BC57C, Var_Get(0x34), v); v = DayResult_GetStatColor(o, 0x35); func_088C916C(o, o->f48, 0, 0, D_089BC58C, Var_Get(0x35), v); v = DayResult_GetStatColor(o, 0x32); func_088C916C(o, o->f48, 0, 0, D_089BC59C, Var_Get(0x32), v); v = DayResult_GetStatColor(o, 0x33); func_088C916C(o, o->f48, 0, 0, D_089BC5AC, Var_Get(0x33), v); }
