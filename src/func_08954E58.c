typedef struct E { char p[0xDA]; short grp; char q[0xEA - 0xDC]; unsigned short busy; } E;
typedef struct O { char p[8]; short h[32]; short pad48; unsigned char n; } O;
extern E *func_089439E8(int);
extern void func_089439C0(int);

void func_08954E58(O *o, int idx)
{
    int last = 1;
    int i;
    for (i = 0; i < 32; i++) {
        E *e = func_089439E8(o->h[i]);
        if (e && e->grp == o->h[idx]) {
            if (!e->busy) {
                func_089439C0(o->h[i]);
                o->h[i] = -1;
                o->n--;
            } else last = 0;
        }
    }
    if (last) {
        func_089439C0(o->h[idx]);
        o->h[idx] = -1;
        if (o->n > 0) o->n--;
    }
}
