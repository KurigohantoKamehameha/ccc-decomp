struct E { char p[0x70]; int f70; char q[0xAF - 0x74]; unsigned char fAF; };
int func_08813C50(struct E *); void func_088144B8(struct E *);
void func_08813BC8(struct E *e){ switch (e->f70) { case 0: break; case 1: break; case 2: if (func_08813C50(e)) { if (!e->fAF) func_088144B8(e); e->f70 = 3; } break; case 3: break; case 4: break; } }
