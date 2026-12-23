struct P { int a[6]; unsigned char on; };
struct O { char p[0x110]; char f110[0x14]; int f124[6]; };
void MyRoom_SetParam(void *, struct P *);
void MyRoom_CommitParam(struct O *o){ struct P p; p.a[0] = o->f124[0]; p.a[1] = o->f124[1]; p.a[2] = o->f124[2]; p.a[3] = o->f124[3]; p.a[4] = o->f124[4]; p.a[5] = o->f124[5]; p.on = 1; MyRoom_SetParam(o->f110, &p); }
