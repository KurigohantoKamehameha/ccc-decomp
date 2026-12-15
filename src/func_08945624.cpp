extern "C" {
struct K { char pad[3]; char flags; int pad4; float a; char pad0C[8]; float b; };
struct E { int pad[2]; float v; };
void func_08944400(void *, void *, unsigned char, E **, E **, E **, E **);
float func_08946D84(float, float, float, float, float);
void func_08945624(void *p, float *o, void *q, unsigned char m, K *c, float f)
{
    int k = c->flags & 0x10;
    if (k == 0) {
        float a = c->a;
        *o = (c->b - a) * f + a;
    } else if (k == 0x10) {
        E *e0, *e1, *e2, *e3;
        func_08944400(p, q, m, &e0, &e1, &e2, &e3);
        *o = func_08946D84(e0->v, e1->v, e2->v, e3->v, f);
    }
}

}
