typedef struct O { char p[0xA8]; int fA8; char q[0xC4 - 0xAC]; float end; float lim; float t; char r[0xD4 - 0xD0]; signed char fD4; signed char fD5; char s[0xDA - 0xD6]; short fDA; char u[0xEA - 0xDC]; unsigned short fEA; } O;
typedef struct X { char p[8]; int f8; char q[0xD4 - 0xC]; int fD4; } X;
X *func_08944184(void);
void func_08944194(float);
void func_089441C4(int);
void func_089441D0(int);
void func_08941358(O *);
void func_089413C8(O *);
void func_08941A98(O *, int);
void func_08941524(O *);
void func_08941834(O *o, float dt)
{
    X *x;
    if (o) {
        if (!(o->t < o->end) || o->fDA >= 0) {
            x = func_08944184();
            func_08944194(dt);
            func_089441C4(o->fA8);
            func_089441D0(x->fD4);
            if (o->fDA >= 0 || (o->fD4 & 2) || (o->fD4 & 1) || o->t < o->lim || !(o->fD5 & 0x20)) {
                func_08941358(o);
                func_089413C8(o);
                func_08941A98(o, x->f8);
                func_08941524(o);
            } else if (o->fEA == 0) {
                o->fD4 |= 4;
            } else {
                func_089413C8(o);
                func_08941A98(o, x->f8);
                func_08941524(o);
            }
        }
        o->t += dt;
    }
}
