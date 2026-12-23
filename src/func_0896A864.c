void *BgField_Get(void); int func_0895F77C(void *); void DungeonHud_Disable(void); void *func_088A2FCC(void); void func_088A30A0(void *); void func_088A3058(void *);
void func_0896A864(unsigned char flag){ void *bg = BgField_Get(); if (bg) { if (func_0895F77C(bg)) { DungeonHud_Disable(); } else { void *x = func_088A2FCC(); if (x) { if (flag) func_088A30A0(x); else func_088A3058(x); } } } }
