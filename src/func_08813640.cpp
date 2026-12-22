struct Pair { int from, to; };
struct Actor { char p00[0x14]; int kind; char p18[0x9CC]; void *f9E4; };
extern "C" {
extern const Pair D_089AB610[1];
extern const Pair D_089A9B10[1];
extern const Pair D_089AA890[1];
extern const Pair D_089AB970[1];
extern const Pair D_089A9E70[1];
extern const Pair D_089AABF0[1];
extern const Pair D_089ABCD0[1];
extern const Pair D_089AC030[1];
extern const Pair D_089AA1D0[1];
extern const Pair D_089AAF50[1];
extern const Pair D_089AC390[1];
extern const Pair D_089AA530[1];
extern const Pair D_089AB2B0[1];
extern const Pair D_089A8D90[1];
extern const Pair D_089A90F0[1];
extern const Pair D_089A9450[1];
extern const Pair D_089A97B0[1];

int func_08813274(int, float *, float *, float *); int func_0880B5AC(Actor *); int func_0880BBC8(Actor *); int func_0880B5A4(Actor *); int func_0880B5BC(Actor *); void func_0880B550(Actor *, int, int);
void Actor_SetLegColor(Actor *, int, int); void Actor_SetPantsColor(Actor *, int, int); void Actor_SetHandColor(Actor *, int, int);
}
extern "C" bool func_08813640(int id, Actor *a)
{
    float r, g, b;
    if (a && a->f9E4) {
        r = 255.0f;
        g = 255.0f;
        b = 255.0f;
        if (func_08813274(id, &r, &g, &b)) {
            if (a->kind == 1) {
                int n = id - 1;
                int c = n;
                int m = n;
                int type = func_0880B5AC(a);
                if (type != 1) {
                    if (n == 0)
                        c = 10;
                    else if (n == 10)
                        c = 0;
                }
                bool leg = true;
                int pose = func_0880BBC8(a);
                if (pose == 2 || pose == 3)
                    leg = 0;
                switch (type) {
                case 0:
                    int from, to;
                    if (leg) {
                        Actor_SetLegColor(a, D_089A9B10[m].from, D_089A9B10[n].to);
                        from = D_089AB610[c].from;
                        to = D_089AB610[n].to;
                    } else {
                        Actor_SetLegColor(a, D_089AA890[m].from, D_089AA890[n].to);
                        from = D_089AB610[c].from;
                        to = D_089AB610[n].to;
                    }
                    Actor_SetPantsColor(a, from, to);
                    break;
                case 1:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(a, D_089A9E70[m].from, D_089A9E70[n].to);
                            from = D_089AB970[c].from;
                            to = D_089AB970[n].to;
                        } else {
                            Actor_SetLegColor(a, D_089AABF0[m].from, D_089AABF0[n].to);
                            from = D_089AB970[c].from;
                            to = D_089AB970[n].to;
                        }
                        Actor_SetPantsColor(a, from, to);
                    }
                    break;
                case 2:
                    Actor_SetPantsColor(a, D_089ABCD0[c].from, D_089ABCD0[n].to);
                    break;
                case 3:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(a, D_089AA1D0[m].from, D_089AA1D0[n].to);
                            from = D_089AC030[c].from;
                            to = D_089AC030[n].to;
                        } else {
                            Actor_SetLegColor(a, D_089AAF50[m].from, D_089AAF50[n].to);
                            from = D_089AC030[c].from;
                            to = D_089AC030[n].to;
                        }
                        Actor_SetPantsColor(a, from, to);
                    }
                    break;
                case 4:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(a, D_089AA530[m].from, D_089AA530[n].to);
                            from = D_089AC390[c].from;
                            to = D_089AC390[n].to;
                        } else {
                            Actor_SetLegColor(a, D_089AB2B0[m].from, D_089AB2B0[n].to);
                            from = D_089AC390[c].from;
                            to = D_089AC390[n].to;
                        }
                        Actor_SetPantsColor(a, from, to);
                    }
                    break;
                }
            } else if (a->kind == 0) {
                int n = id - 1;
                switch (func_0880B5A4(a)) {
                case 0:
                    break;
                case 1:
                    Actor_SetHandColor(a, D_089A8D90[n].from, D_089A8D90[n].to);
                    break;
                case 2:
                    Actor_SetHandColor(a, D_089A90F0[n].from, D_089A90F0[n].to);
                    break;
                case 3:
                    Actor_SetHandColor(a, D_089A9450[n].from, D_089A9450[n].to);
                    break;
                case 4:
                    Actor_SetHandColor(a, D_089A97B0[n].from, D_089A97B0[n].to);
                    break;
                }
            }
            func_0880B550(a, func_0880B5BC(a), id);
            return 1;
        }
    }
    return 0;
}
