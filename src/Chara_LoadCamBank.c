struct O { char p[0x18]; int f18; char q[0x12EC - 0x1C]; int f12EC; };
extern char D_089B0A68[1];
int Chara_GetSlot(int); int sprintf(char *, const char *, ...); int func_088F2840(char *);
void Chara_LoadCamBank(struct O *o){ char buf[256]; sprintf(buf, D_089B0A68, Chara_GetSlot(o->f18)); o->f12EC = func_088F2840(buf); }
