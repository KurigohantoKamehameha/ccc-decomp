struct P { int a[7]; unsigned char c; unsigned char on; };
struct O { char p[0x100]; char f100[0x14]; int f114[7]; unsigned char f130; };
void Gallery_SetParam(void *, struct P *);
void Gallery_Finish(struct O *o){ struct P p; p.a[0] = o->f114[0]; p.a[1] = o->f114[1]; p.a[2] = o->f114[2]; p.a[3] = o->f114[3]; p.a[4] = o->f114[4]; p.a[5] = o->f114[5]; p.a[6] = o->f114[6]; p.c = o->f130; p.on = 1; Gallery_SetParam(o->f100, &p); }
