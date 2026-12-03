typedef struct D { char p[0xE]; short a; char q[0x68 - 0x10]; short b; } D;
typedef struct O { char p[0x1B8C]; D *d; } O;
extern int func_08826A4C(O *);
int func_08827FF4(O *o)
{
    int r = -1;
    if (o->d) {
        int k = func_08826A4C(o);
        if (k < 2) {
            if (k > 0) r = o->d->b;
        } else if (k < 3) {
            r = o->d->a;
        }
    }
    return r;
}
