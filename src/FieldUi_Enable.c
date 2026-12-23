void *BgField_Get(void); int BgField_IsDungeon(void *); void DungeonHud_Enable(void); void *func_088A2FCC(void); void func_088A2FD8(void *);
void FieldUi_Enable(void){ void *bg = BgField_Get(); if (bg) { if (BgField_IsDungeon(bg)) { DungeonHud_Enable(); } else { void *x = func_088A2FCC(); if (x) func_088A2FD8(x); } } }
