struct In { int f0; unsigned char f4; char p5[3]; int f8; int fC; unsigned char f10; char p11[3]; int f14; unsigned char f18; };
struct Out { int f0, f4, f8, fC, f10, f14, f18; };
void OptionConfig_ToSaveConfig(struct Out *o, struct In *i){ int a = i->f0; int b = i->f4 != 0; int c = i->f8; int d = i->fC; int e = i->f10 != 0; int f = i->f14; int g = i->f18 != 0; o->f0 = a; o->f4 = b; o->f8 = c; o->fC = d; o->f10 = e; o->f14 = f; o->f18 = g; }
