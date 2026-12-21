extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};
struct Info { int flags; };
struct Actor { char p[0x8EC]; int shape, again, mode, step, wait; char q[0x48]; Info *info; };
extern "C" {
int func_0880B17C(Actor *);
int func_0880B1D0(Actor *);
void Actor_UpdateHiShape(Actor *, int);
void func_0880D698(Actor *s)
{
    int shape = 0;
    if (s->info->flags & 0x10000) {
        switch ((unsigned int)s->mode) {
        case 0:
            switch (s->step) {
            case 0:
                shape = 0;
                s->wait = func_0880B17C(s);
                s->step++;
                break;
            case 1:
                shape = 0;
                if (--s->wait <= 0) {
                    s->wait = 2;
                    s->step++;
                }
                break;
            case 2:
                shape = 1;
                if (--s->wait <= 0) {
                    if (func_0880B1D0(s)) {
                        s->step = 3;
                        s->again = 1;
                    } else {
                        s->again = 0;
                        s->step = 0;
                    }
                }
                break;
            case 3:
                shape = 0;
                Random r;
                s->wait = r.Next() % 5 + 5;
                s->step = 1;
                break;
            }
            break;
        case 1:
            shape = 1;
            break;
        case 2:
            shape = 0;
            break;
        case 3:
            shape = 1;
            break;
        case 4:
            shape = 2;
            break;
        }
        if (shape == 1 || shape == 2)
            Actor_UpdateHiShape(s, 0);
        else
            Actor_UpdateHiShape(s, 1);
        s->shape = shape;
    }
}
}
