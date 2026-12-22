extern "C" {
int rand(void);
struct Key { char p[24]; };
struct Set { char p[8]; Key *keys; };
struct Actor { char p[0x3F0]; char anim[0x4F0]; Set *f8E0; char q[8]; int f8EC, f8F0, mode, state, timer; char r[0x48]; int *f948; char t[0x5C]; int n; Key *keys; int f9B0, cur; };
extern const char D_089A8260[1];
int func_0880B17C(Actor *);
int func_0880B1D0(Actor *);
void func_088FDB20(void *, const char *, void *);
void func_088FDC44(void *, const char *);
void Actor_UpdateHiShape(Actor *, int);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline Key *Pick(Actor *a, int i) { return &a->f8E0->keys[i]; }
void func_0880D020(Actor *a)
{
    int r = 0;
    if (*a->f948 & 0x10) {
        switch (a->mode) {
        case 0:
            switch (a->state) {
            case 0:
                r = 0;
                a->timer = func_0880B17C(a);
                a->state++;
                break;
            case 3:
                r = 0;
                Rng g;
                int t = g.next() % 5 + 5;
                a->state = 1;
                a->timer = t;
                break;
            case 1:
                r = 0;
                a->timer--;
                if (a->timer <= 0) {
                    a->timer = 2;
                    a->state++;
                }
                break;
            case 2:
                r = 1;
                a->timer--;
                if (a->timer <= 0) {
                    if (func_0880B1D0(a)) {
                        a->state = 3;
                        a->f8F0 = 1;
                    } else {
                        a->f8F0 = 0;
                        a->state = 0;
                    }
                }
                break;
            }
            break;
        case 1:
            r = 1;
            break;
        case 2:
            r = 0;
            break;
        case 3:
            r = 1;
            break;
        case 4:
            r = 2;
            break;
        }
        if (r == 1 || r == 2) {
            func_088FDB20(a->anim, D_089A8260, Pick(a, r != 1));
            Actor_UpdateHiShape(a, 0);
        } else {
            if (a->cur >= 0 && a->cur < a->n)
                func_088FDB20(a->anim, D_089A8260, &a->cur[a->keys]);
            else
                func_088FDC44(a->anim, D_089A8260);
            Actor_UpdateHiShape(a, 1);
        }
        a->f8EC = r;
    }
}
}
