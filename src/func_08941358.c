struct O { char p[0x94]; char f94[0xA0 - 0x94]; unsigned short fA0; char q[0xD4 - 0xA2]; signed char fD4; char r[0xDA - 0xD5]; short fDA; };
int func_08944870(void *); void func_08942D8C(struct O *); void func_089429D4(struct O *);
void func_08941358(struct O *o){ if (func_08944870(o->f94) && o->fA0 == 0) { o->fD4 &= ~2; } else if (o->fDA >= 0) { func_08942D8C(o); } else { func_089429D4(o); } }
