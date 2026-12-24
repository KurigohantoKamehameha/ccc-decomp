struct In { int f0; unsigned char f4; char p5[3]; int f8; int fC; unsigned char f10; char p11[3]; int f14; unsigned char f18; };
struct Out { int f0, f4, f8, fC, f10, f14, f18; };
void OptionConfig_ToSaveConfig(struct Out *o, struct In *in)
{
    int a = in->f0;
    int b = in->f4 != 0;
    int c = in->f8;
    int d = in->fC;
    int e = in->f10 != 0;
    int f = in->f14;
    int g = in->f18 != 0;
    o->f0 = a;
    o->f4 = b;
    o->f8 = c;
    o->fC = d;
    o->f10 = e;
    o->f14 = f;
    o->f18 = g;
}
