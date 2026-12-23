struct Img { unsigned short fmt; };
struct Clut { unsigned short id; char p[0xA]; int fC; };
struct T { char p[8]; struct Img *img; struct Clut *clut; };
struct O { unsigned int flags; char p[0x10]; struct T *t; };
extern int *D_08B64DE0;
int TexRef_GetClutBlocks(struct O *);
void TexRef_QueueClut(struct O *o){ if (o->flags & 4) { unsigned short f = o->t->img->fmt; if (f == 4 || f == 5 || f == 6 || f == 7) { unsigned short id = o->t->clut->id; int *c = (int *)*D_08B64DE0; int k, v; c[0] = 0xD; c[1] = id; c[2] = 0; c[3] = 0xFF; c[4] = 0; *D_08B64DE0 += 0x14; *(int *)*D_08B64DE0 = 0; k = TexRef_GetClutBlocks(o); c = (int *)*D_08B64DE0; v = o->t->clut->fC; c[0] = 0xC; c[1] = k; c[2] = v; *D_08B64DE0 += 0xC; *(int *)*D_08B64DE0 = 0; } } }
