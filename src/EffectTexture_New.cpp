extern "C" {

struct Mip { int p[4]; void *data; };
struct Img { unsigned short fmt, swz, w, h, stride, pA; int size; char *data; int f14; struct Mip *f18; int f1C; };
struct Clut { unsigned short mode, count; int size; int f8; char *data; };
struct Tex { unsigned int nimg; unsigned int nclut; struct Img *img; struct Clut *clut; };
struct Out { struct Tex *t; signed char f4; int f8, w, h, hw, hh; char p[0x14]; };
struct Out *EffectHeap_New(int);
struct Out *EffectTexture_New(int a, signed char b, struct Tex *t0){ struct Out *o = EffectHeap_New(0x30); struct Tex *t; char *p; struct Img *img; struct Clut *cl; unsigned int i;
 t = t0; o->f4 = b; p = (char *)(t0 + 1); img = (struct Img *)p; p += t->nimg * sizeof(struct Img);
 for (i = 0; i < t->nimg; i++) { img[i].data = p; p += img[i].size; }
 cl = (struct Clut *)p; p = (char *)(cl + t->nclut);
 for (i = 0; i < t->nclut; i++) { cl[i].data = p; p += cl[i].size; }
 if (img->f14 & 1) { struct Mip *m = (struct Mip *)p; p += 0x14; m->data = p; img->f18 = m; }
 t->img = img; t->clut = cl; o->w = img->w; o->h = t->img->h; o->hw = o->w >> 1; o->hh = o->h >> 1; o->f8 = 8; o->t = t; return o; }

}
