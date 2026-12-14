typedef struct V3 { float x, y, z; } V3;
typedef struct P { unsigned int flags; char p4[0x10]; int f14; char p18[0x1C]; float x, x2; char p3C[0x18]; float y, y2; char p5C[0x18]; float z, z2; char p7C[0x1E0 - 0x7C]; } P;
typedef struct S { char p[0x84]; int count; P *parts; } S;
void func_088E4E24(S *s, V3 *d)
{
    int i;
    if (s == 0 || s->parts == 0) return;
    for (i = 0; i < s->count; i++) {
        P *p = &s->parts[i];
        if ((p->flags & 1) && p->f14 == -1) {
            p->x += d->x;
            p->x2 = p->x;
            p->y += d->y;
            p->y2 = p->y;
            p->z += d->z;
            p->z2 = p->z;
            p->flags |= 2;
        }
    }
}
