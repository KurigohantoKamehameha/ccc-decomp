struct O { char p[0xD4]; float fD4; float fD8; char q[0xE4 - 0xDC]; float fE4; float fE8; };
float func_08946C70(struct O *); float func_08946D08(void); float func_08946C30(void);
void func_08949504(struct O *o){ o->fD4 = func_08946C70(o) * 360.0f; o->fD8 = func_08946D08() * 3.0f; o->fE4 = func_08946C30(); o->fE8 = func_08946C30(); }
