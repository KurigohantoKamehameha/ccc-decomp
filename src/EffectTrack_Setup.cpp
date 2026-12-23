struct W { int off; unsigned short f0 : 1; unsigned short f1 : 1; unsigned short rest : 14; unsigned short h; };
extern "C" void EffectTrack_Setup(struct W *s, int base, unsigned short *p){ s->h = p[0]; int o = 0; if (p[1]) o = base + p[1]; s->off = o; s->f1 = p[2] & 1; }
