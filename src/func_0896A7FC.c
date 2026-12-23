void *BgField_Get(void); int func_0895F77C(void *); void DungeonHud_Enable(void); void *func_088A2FCC(void); void func_088A2FD8(void *);
void func_0896A7FC(void){ void *bg = BgField_Get(); if (bg) { if (func_0895F77C(bg)) { DungeonHud_Enable(); } else { void *x = func_088A2FCC(); if (x) func_088A2FD8(x); } } }
