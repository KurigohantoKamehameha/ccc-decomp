typedef struct S { int a, b, c; int h; int d; int mode; int e[3]; int st; } S;
S *func_0890B188(void);
int func_089717E4(int, int *);
int func_08973B44(int, int *);
int func_08971000(int, int *);
int func_0890B4D8(void)
{
    S *s = func_0890B188();
    int r = 0; int v; int st; int busy;
    s->st = 0;
    func_089717E4(s->h, &st);
    if (st == 6) s->st = 2;
    else if (s->mode == 2) {
        func_08973B44(s->h, &busy);
        if (busy == 0) {
            func_08971000(s->h, &v);
            switch (v) {
            case 0: s->st = 1; break;
            case 1: s->st = 1; break;
            case 2: case 3: s->st = 2; break;
            }
        }
    }
    if (s->st) r = 1;
    return r;
}
