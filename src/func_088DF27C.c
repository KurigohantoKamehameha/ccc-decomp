struct V4 { float x, y, z; int w; };
struct O { char p[0x170]; struct V4 f170; char q[0x200 - 0x180]; int f200; int f204; char r[8]; struct V4 f210; struct V4 f220; };
void func_088DF27C(struct O *o, struct V4 *v, int x){ o->f210 = o->f170; o->f220 = *v; o->f200 = 0; o->f204 = x; }
