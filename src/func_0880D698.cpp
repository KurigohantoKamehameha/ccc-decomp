#include "game/actor.h"

extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};
struct Info { int flags; };

extern "C" {
int func_0880B17C(Actor *);
int func_0880B1D0(Actor *);
void Actor_UpdateHiShape(Actor *, int);
void func_0880D698(Actor *s)
{
    int shape = 0;
    if (((Info *)s->f948)->flags & 0x10000) {
        switch ((unsigned int)s->hiMode) {
        case 0:
            switch (s->hiStep) {
            case 0:
                shape = 0;
                s->hiWait = func_0880B17C(s);
                s->hiStep++;
                break;
            case 1:
                shape = 0;
                if (--s->hiWait <= 0) {
                    s->hiWait = 2;
                    s->hiStep++;
                }
                break;
            case 2:
                shape = 1;
                if (--s->hiWait <= 0) {
                    if (func_0880B1D0(s)) {
                        s->hiStep = 3;
                        s->hiAgain = 1;
                    } else {
                        s->hiAgain = 0;
                        s->hiStep = 0;
                    }
                }
                break;
            case 3:
                shape = 0;
                Random r;
                s->hiWait = r.Next() % 5 + 5;
                s->hiStep = 1;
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
        s->hiShape = shape;
    }
}
}
