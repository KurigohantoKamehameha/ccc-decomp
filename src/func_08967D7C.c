struct O { char p[0x1F4]; int f1F4; int f1F8; int f1FC; };
int func_0895C28C(void);
int func_08967D7C(struct O *o){ if (o->f1F8 <= 0) return 1; if (func_0895C28C()) { o->f1F8 = 0; o->f1F4 = 0; o->f1FC = 0; return 1; } return 0; }
