union Color { int value; unsigned char c[4]; };
struct Rgba { unsigned char r, g, b, a; };
struct Mat;
struct V4;
struct Sub { char pad00[0x40]; Rgba col; float f44; };
struct Obj { char pad00[0x140]; char f140[0x64]; int f1A4; char pad1A8[0x95]; unsigned char b0 : 3, vis : 1, hide : 1, b5 : 3; short id; };
struct Ctx { char pad00[8]; int mode; char pad0C[0x18]; int f24; V4 *f28; };
extern Ctx D_08AF08BC;
extern "C" {
Sub *func_0894D86C(int);
int func_08945E10(Mat *, V4 *);
float func_0894ADC0(Obj *, Sub *, int);
void func_089482F0(int, int);
void func_08949918(Obj *o) {
    Sub *s = 0;
    s = func_0894D86C(o->id);
    Color c;
    signed char x, y, z;
    c.value = func_08945E10((Mat *)o->f140, D_08AF08BC.f28);
    signed char *d = 0;
    d = (signed char *)&s->col;
    x = c.c[0];
    y = c.c[1];
    z = c.c[2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
    x = c.c[3];
    d[3] = x;
    o->vis = s->col.a != 0;
    if (D_08AF08BC.f24 || o->vis) s->f44 = func_0894ADC0(o, s, 0);
    if (D_08AF08BC.mode == 2 && o->f1A4) {
        if (!o->hide) func_089482F0(o->f1A4, o->vis);
        else func_089482F0(o->f1A4, 0);
    }
}
}
