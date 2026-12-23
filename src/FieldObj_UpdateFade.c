struct X { int f0; char p[0x140]; unsigned char f144; };
struct O { char p[0x4C]; struct X **f4C; char q[0x1AC - 0x50]; float f1AC; float f1B0; float f1B4; char r[0x1D0 - 0x1B8]; int f1D0; int f1D4; };
void FieldObj_UpdateFade(struct O *o){ float lo, step, v; struct X *x; if (o->f1D4 <= 0 || o->f1D0 >= o->f1D4) return; lo = o->f1B0; step = (o->f1B4 - lo) / (float)o->f1D4; o->f1D0++; o->f1AC = lo + step * (float)o->f1D0; if (!o->f4C) return; x = *o->f4C; if (!x) return; v = o->f1AC * 255.0f; x->f0 |= 0x40; x->f144 = (int)v; }
